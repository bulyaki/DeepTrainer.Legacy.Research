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

    // ── Singleton-style owner handle ──────────────────────────────────────
    // Internal (not private) so NeuralNetworkModel helpers and this engine
    // can both access the raw handle without exposing it to unrelated code.
    var handle: DTHandle?
    private var trainingTask: Task<Void, Never>?
    private let state: AppState

    init(state: AppState) {
        self.state = state
    }

    // ── Session control ───────────────────────────────────────────────────

    /// Initialise or re-initialise from the current settings + loaded CSV.
    /// Must be called on the main actor.
    func prepare() {
        tearDown()

        let s   = state.settings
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

        handle = h
        applyHyperparameters()
        state.hardwareThreads = dt_get_hardware_threads(h)
        state.connections     = dt_get_connections(h)
        state.statusMessage   = "Session ready. \(dt_get_sample_count(h)) samples, " +
                                "\(dt_get_input_count(h)) inputs, " +
                                "\(dt_get_output_count(h)) outputs."
    }

    func start() {
        guard let h = handle else { prepare(); return }
        guard trainingTask == nil else { return }

        state.trainingState = .running
        let updateInterval  = state.updateInterval
        let maxIterations   = state.settings.maxIterations

        trainingTask = Task {
            var iteration: UInt64 = state.iteration
            var t0 = Date()
            var connCount: UInt64 = 0

            while !Task.isCancelled {
                // Check pause
                guard await !isActorPaused() else {
                    try? await Task.sleep(nanoseconds: 50_000_000)
                    continue
                }
                // Check iteration limit
                if maxIterations > 0 && iteration >= UInt64(maxIterations) { break }

                let mse = dt_learn(h)
                iteration += 1
                connCount += dt_get_connections(h)

                // Periodic UI update
                if iteration % UInt64(updateInterval) == 0 {
                    let now  = Date()
                    let dt   = now.timeIntervalSince(t0)
                    let kcps = dt > 0 ? (Double(connCount) / dt / 1000.0) : 0
                    connCount = 0
                    t0 = now

                    let snap = await buildSnapshot(h: h)
                    let it   = iteration
                    let m    = mse
                    let k    = kcps

                    await MainActor.run {
                        state.iteration   = it
                        state.currentMSE  = m
                        state.speedKCpS   = k
                        state.snapshot    = snap
                        state.recordError(iteration: it, mse: m)
                    }
                }
            }

            await MainActor.run {
                state.iteration       = iteration
                state.trainingState   = .finished
                state.statusMessage   = "Training finished at iteration \(iteration)."
                self.trainingTask     = nil
            }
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
        if let h = handle { dt_destroy(h); handle = nil }
        state.resetVisualisations()
    }

    deinit {
        if let h = handle { dt_destroy(h) }
    }

    // ── XNNS pass-through ─────────────────────────────────────────────────

    func exportXNNS() async {
        guard let h = handle else { return }
        await NeuralNetworkModel.exportXNNS(handle: h, settings: state.settings)
    }

    func importXNNS() async {
        guard let result = await NeuralNetworkModel.importXNNS(handle: handle)
        else { return }
        state.settings = result.settings
        if !result.csv.isEmpty { state.csvData = result.csv }
        prepare()
        state.statusMessage = "Network state imported."
    }

    // ── Hyperparameters ───────────────────────────────────────────────────

    func applyHyperparameters() {
        guard let h = handle else { return }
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

    // ── Private helpers ───────────────────────────────────────────────────

    private func isActorPaused() async -> Bool {
        await MainActor.run { state.isPaused }
    }

    // Builds the full visualisation snapshot from the C++ data, off-main-thread.
    private func buildSnapshot(h: DTHandle) async -> VisSnapshot {
        await Task.detached(priority: .userInitiated) {
            var snap = VisSnapshot()

            let inputCount  = Int(dt_get_input_count(h))
            let outputCount = Int(dt_get_output_count(h))
            let sampleCount = Int(dt_get_sample_count(h))
            let layerCount  = Int(dt_get_layer_count(h))

            guard sampleCount > 0 else { return snap }

            var buf = [Float](repeating: 0, count: sampleCount)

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
                // Allocate generous upper bound
                var flat = [Float](repeating: 0, count: 512 * 512)
                flat.withUnsafeMutableBufferPointer { fb in
                    dt_get_weight_matrix(h, UInt32(li), fb.baseAddress, &rows, &cols)
                }
                let total = Int(rows * cols)
                snap.weightMatrices.append(Array(flat.prefix(total)))
                snap.weightDims.append((Int(rows), Int(cols)))
            }

            _ = buf   // suppress unused warning
            return snap
        }.value
    }
}
