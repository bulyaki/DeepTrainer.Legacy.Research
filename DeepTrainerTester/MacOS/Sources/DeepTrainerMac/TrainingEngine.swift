//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  TrainingEngine.swift
//  Runs the training loop on a background thread and periodically
//  publishes updates to the main actor.
//  Mirror of the background-worker logic in DeepTrainerGuiMainForm.cs.
//***************************************************************************

import Foundation
import DeepTrainerBridge

@MainActor
final class TrainingEngine {

    private var session: TrainingSession?
    private var trainingTask: Task<Void, Never>?
    private let state: AppState

    init(state: AppState) {
        self.state = state
    }

    // ── Session control ───────────────────────────────────────────────────

    /// Initialise or re-initialise from the current settings + loaded CSV.
    /// Must be called on the main actor.
    func prepare(checkpoint: NeuralNetworkModel.Checkpoint? = nil) {
        let s = checkpoint?.settings ?? state.settings
        guard s.allLayers.allSatisfy({ $0.neurons > 0 && UInt32(exactly: $0.neurons) != nil }) else {
            state.statusMessage = "Each layer needs a positive neuron count."
            return
        }
        let csv = state.csvData
        guard !csv.isEmpty else {
            state.statusMessage = "No data loaded."
            return
        }

        let neurons = s.neuronCountArray
        let acts    = s.activationArray

        // Create the C++ session
        let h = neurons.withUnsafeBufferPointer { nBuf in
            acts.withUnsafeBufferPointer { aBuf in
                csv.withCString { cStr in
                    dt_create(cStr, nBuf.baseAddress, Int32(neurons.count),
                              aBuf.baseAddress, Float(s.normLow), Float(s.normHigh),
                              s.algorithm.rawValue)
                }
            }
        }

        guard let h else {
            state.statusMessage = "Failed to create training session."
            return
        }

        tearDown()
        checkpoint?.restore(into: h)
        state.settings = s
        applyHyperparameters(h)
        session = TrainingSession(h, settings: s)
        state.hardwareThreads = dt_get_hardware_threads(h)
        state.connections     = dt_get_connections(h)
        state.statusMessage   = "Session ready. \(dt_get_sample_count(h)) samples, " +
                                "\(dt_get_input_count(h)) inputs, " +
                                "\(dt_get_output_count(h)) outputs."
    }

    func start() {
        if session == nil || state.trainingState == .finished { prepare() }
        guard let session, trainingTask == nil else { return }
        let interval = UInt64(max(1, state.updateInterval))
        let limit = UInt64(max(0, state.settings.maxIterations))
        state.trainingState = .running
        trainingTask = Task {
            var iteration = state.iteration
            var start = Date()
            var previous = state.connections
            while !Task.isCancelled && (limit == 0 || iteration < limit) {
                if state.isPaused {
                    try? await Task.sleep(nanoseconds: 50_000_000)
                    continue
                }
                let (mse, connections) = await session.learn()
                guard !Task.isCancelled else { return }
                guard mse.isFinite else {
                    stop()
                    state.statusMessage = "Training stopped because the error is not finite."
                    return
                }
                iteration += 1
                state.iteration = iteration
                if iteration % interval == 0 || iteration == limit {
                    let snapshot = await session.snapshot()
                    guard !Task.isCancelled else { return }
                    let now = Date()
                    let elapsed = now.timeIntervalSince(start)
                    state.speedKCpS = elapsed > 0 ? Double(connections - previous) / elapsed / 1000 : 0
                    previous = connections
                    start = now
                    state.connections = connections
                    state.currentMSE = mse
                    state.snapshot = snapshot
                    state.recordError(iteration: iteration, mse: mse)
                }
            }
            guard !Task.isCancelled else { return }
            state.trainingState = .finished
            state.statusMessage = "Training finished at iteration \(iteration)."
            trainingTask = nil
        }
    }

    func pause() {
        state.trainingState = .paused
        state.statusMessage = "Paused."
    }

    func resume() {
        state.trainingState = .running
        state.statusMessage = "Running…"
    }

    func stop() {
        trainingTask?.cancel()
        trainingTask = nil
        state.trainingState = .idle
        state.statusMessage = "Stopped at iteration \(state.iteration)."
    }

    func tearDown() {
        stop()
        session = nil
        state.resetVisualisations()
    }

    func exportXNNS() async {
        guard let session else { return }
        await NeuralNetworkModel.exportXNNS(xml: session.exportXML())
    }

    func importXNNS() async {
        guard let checkpoint = await NeuralNetworkModel.importXNNS() else { return }
        prepare(checkpoint: checkpoint)
    }

    private func applyHyperparameters(_ h: DTHandle) {
        let s = state.settings
        if s.algorithm.isBackprop {
            dt_set_learn_rate(h, Float(s.learnRate))
            dt_set_momentum  (h, Float(s.momentum))
            dt_set_l2_lambda (h, Float(s.l2Lambda))
        } else {
            dt_set_update_increment(h, Float(s.updateIncrement))
            dt_set_update_decrement(h, Float(s.updateDecrement))
            dt_set_update_min      (h, Float(s.updateMinimum))
            dt_set_update_max      (h, Float(s.updateMaximum))
        }
    }

}

// Own the native handle for the full lifetime of any in-flight epoch.
private actor TrainingSession {
    private let h: DTHandle
    private let settings: NeuralNetworkSettings

    init(_ handle: DTHandle, settings: NeuralNetworkSettings) {
        h = handle
        self.settings = settings
    }

    deinit { dt_destroy(h) }

    func learn() -> (Double, UInt64) {
        let error = dt_learn(h)
        return (error, dt_get_connections(h))
    }

    func exportXML() -> String {
        NeuralNetworkModel.buildXML(handle: h, settings: settings)
    }

    func snapshot() -> VisSnapshot {
        var snap = VisSnapshot()

        let inputCount  = Int(dt_get_input_count(h))
        let outputCount = Int(dt_get_output_count(h))
        let sampleCount = Int(dt_get_sample_count(h))
        let layerCount  = Int(dt_get_layer_count(h))

        guard sampleCount > 0 else { return snap }


        // ── Regression points: (target, output) per output ────────────
        snap.regressionPoints = (0..<outputCount).map { oi in
            var count = UInt32(sampleCount)
            var targets = [Float](repeating: 0, count: sampleCount)
            var outputs = [Float](repeating: 0, count: sampleCount)
            targets.withUnsafeMutableBufferPointer { tb in
                dt_get_targets(h, UInt32(oi), tb.baseAddress, &count)
            }
            count = UInt32(sampleCount)
            outputs.withUnsafeMutableBufferPointer { ob in
                dt_get_outputs(h, UInt32(oi), ob.baseAddress, &count)
            }
            return (0..<Int(count)).map { k in
                DataPoint(x: Double(targets[k]), y: Double(outputs[k]))
            }
        }

        // ── Comparison points: input vs target / output ────────────────
        snap.comparisonPoints  = (0..<inputCount).map { ii in
            var iCount = UInt32(sampleCount)
            var inputs = [Float](repeating: 0, count: sampleCount)
            inputs.withUnsafeMutableBufferPointer { ib in
                dt_get_inputs(h, UInt32(ii), ib.baseAddress, &iCount)
            }
            return (0..<outputCount).map { oi in
                var tCount = UInt32(sampleCount)
                var targets = [Float](repeating: 0, count: sampleCount)
                targets.withUnsafeMutableBufferPointer { tb in
                    dt_get_targets(h, UInt32(oi), tb.baseAddress, &tCount)
                }
                return (0..<Int(min(iCount, tCount))).map { k in
                    DataPoint(x: Double(inputs[k]), y: Double(targets[k]))
                }
            }
        }
        snap.comparisonOutputs = (0..<inputCount).map { ii in
            var iCount = UInt32(sampleCount)
            var inputs = [Float](repeating: 0, count: sampleCount)
            inputs.withUnsafeMutableBufferPointer { ib in
                dt_get_inputs(h, UInt32(ii), ib.baseAddress, &iCount)
            }
            return (0..<outputCount).map { oi in
                var oCount = UInt32(sampleCount)
                var outputs = [Float](repeating: 0, count: sampleCount)
                outputs.withUnsafeMutableBufferPointer { ob in
                    dt_get_outputs(h, UInt32(oi), ob.baseAddress, &oCount)
                }
                return (0..<Int(min(iCount, oCount))).map { k in
                    DataPoint(x: Double(inputs[k]), y: Double(outputs[k]))
                }
            }
        }

        // ── Weight matrices ────────────────────────────────────────────
        for li in 1..<layerCount {
            var rows: UInt32 = 0, cols: UInt32 = 0
            dt_get_weight_matrix(h, UInt32(li), nil, &rows, &cols)
            var flat = [Float](repeating: 0, count: Int(rows) * Int(cols))
            flat.withUnsafeMutableBufferPointer { fb in
                dt_get_weight_matrix(h, UInt32(li), fb.baseAddress, &rows, &cols)
            }
            let total = Int(rows) * Int(cols)
            snap.weightMatrices.append(Array(flat.prefix(total)))
            snap.weightDims.append((Int(rows), Int(cols)))
        }

        return snap
    }
}
