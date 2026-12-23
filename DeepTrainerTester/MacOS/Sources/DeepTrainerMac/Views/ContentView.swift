//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  ContentView.swift — Root split-view layout
//***************************************************************************

import SwiftUI

struct ContentView: View {
    @Environment(AppState.self) private var state
    @EnvironmentObject private var holder: EngineHolder

    var body: some View {
        HSplitView {
            // ── Left: Settings ─────────────────────────────────────────────
            SettingsPanel()
                .frame(minWidth: 270, idealWidth: 300, maxWidth: 360)
                .background(.background)

            // ── Right: Chart tabs ──────────────────────────────────────────
            VStack(spacing: 0) {
                TabView {
                    ErrorChartView()
                        .tabItem { Label("Error", systemImage: "chart.line.downtrend.xyaxis") }

                    RegressionView()
                        .tabItem { Label("Regression", systemImage: "chart.dots.scatter") }

                    ComparisonView()
                        .tabItem { Label("Comparison", systemImage: "waveform.path.ecg") }

                    LayerMatrixView()
                        .tabItem { Label("Weights", systemImage: "square.grid.3x3.fill") }
                }
                .frame(minWidth: 400, minHeight: 300)

                // ── Status bar ─────────────────────────────────────────────
                Divider()
                HStack(spacing: 16) {
                    StatusIndicator(state: state.trainingState)
                    Text(state.progressText)
                        .font(.system(size: 11, design: .monospaced))
                        .foregroundStyle(.secondary)
                    Spacer()
                    Text(state.statusMessage)
                        .font(.system(size: 11))
                        .foregroundStyle(.secondary)
                        .lineLimit(1)
                        .truncationMode(.tail)
                }
                .padding(.horizontal, 12)
                .padding(.vertical, 5)
                .background(.bar)
            }
        }
        .toolbar { toolbarContent }
        .frame(minWidth: 820, minHeight: 540)
    }

    // ── Toolbar ───────────────────────────────────────────────────────────

    @ToolbarContentBuilder
    private var toolbarContent: some ToolbarContent {
        // Start / Pause / Stop
        ToolbarItemGroup(placement: .primaryAction) {
            Button(action: startOrResume) {
                Label(state.isRunning ? "Pause" : "Start",
                      systemImage: state.isRunning ? "pause.fill" : "play.fill")
            }
            .help(state.isRunning ? "Pause training" : "Start / resume training")
            .disabled(state.csvData.isEmpty)
            .keyboardShortcut("r", modifiers: .command)

            Button(action: stopTraining) {
                Label("Stop", systemImage: "stop.fill")
            }
            .help("Stop training")
            .disabled(state.isIdle)

            Divider()
        }

        // Data / file actions
        ToolbarItemGroup(placement: .navigation) {
            // Samples menu
            Menu {
                Button("Sine")         { loadBuiltIn(.sine) }
                Button("sin(x)/x")     { loadBuiltIn(.sinXoverX) }
                Button("x²  + √x")    { loadBuiltIn(.sqrSqrt) }
                Button("x³")           { loadBuiltIn(.cubic) }
                Button("Spiral")       { loadBuiltIn(.spiral) }
            } label: {
                Label("Samples", systemImage: "waveform")
            }

            Button(action: loadCSV) {
                Label("Load CSV…", systemImage: "folder")
            }
            .help("Load a CSV training data file")

            Divider()

            Button(action: exportXNNS) {
                Label("Export XNNS", systemImage: "square.and.arrow.up")
            }
            .help("Export network state to XNNS file")
            .disabled(state.isIdle && state.iteration == 0)

            Button(action: importXNNS) {
                Label("Import XNNS", systemImage: "square.and.arrow.down")
            }
            .help("Import network state from XNNS file")
        }
    }

    // ── Actions ───────────────────────────────────────────────────────────

    private var engine: TrainingEngine? { holder.engine }

    private func startOrResume() {
        guard let e = engine else { return }
        if state.isRunning {
            e.pause()
        } else if state.isPaused {
            e.resume()
        } else {
            // Idle or finished — (re-)initialise then start
            e.prepare()
            e.start()
        }
    }

    private func stopTraining() {
        engine?.stop()
    }

    private func loadCSV() {
        let panel = NSOpenPanel()
        panel.title               = "Load Training Data"
        panel.allowedContentTypes = [.commaSeparatedText, .plainText]
        panel.allowsMultipleSelection = false
        guard panel.runModal() == .OK, let url = panel.url else { return }
        do {
            let (csv, cols) = try Utility.loadCSV(from: url)
            applyNewData(csv: csv, filename: url.lastPathComponent, cols: cols,
                         inputs: cols - 1, outputs: 1)
        } catch {
            alertError(error)
        }
    }

    private enum BuiltInSample { case sine, sinXoverX, sqrSqrt, cubic, spiral }

    private func loadBuiltIn(_ sample: BuiltInSample) {
        let result: (csv: String, inputs: Int, outputs: Int)
        let name: String
        switch sample {
        case .sine:      result = Utility.sineSample();       name = "Sine"
        case .sinXoverX: result = Utility.sinXoverXSample();  name = "sin(x)/x"
        case .sqrSqrt:   result = Utility.sqrSqrtSample();    name = "x²+√x"
        case .cubic:     result = Utility.cubicSample();       name = "x³"
        case .spiral:    result = Utility.spiralSample();      name = "Spiral"
        }
        applyNewData(csv: result.csv, filename: "\(name) (built-in)",
                     cols: result.inputs + result.outputs,
                     inputs: result.inputs, outputs: result.outputs)
    }

    private func applyNewData(csv: String, filename: String, cols: Int,
                              inputs: Int, outputs: Int) {
        engine?.tearDown()
        state.csvData     = csv
        state.csvFilename = filename
        state.dataColumns = cols
        state.settings.inputCount  = inputs
        state.settings.outputCount = outputs
        state.statusMessage = "Loaded \(filename)"
    }

    private func exportXNNS() {
        guard let e = engine else { return }
        Task { await e.exportXNNS() }
    }

    private func importXNNS() {
        guard let e = engine else { return }
        Task { await e.importXNNS() }
    }

    private func alertError(_ error: Error) {
        let a = NSAlert(error: error); a.runModal()
    }
}

// ── Tiny status dot ───────────────────────────────────────────────────────

private struct StatusIndicator: View {
    let state: TrainingState
    var body: some View {
        Circle()
            .fill(colour)
            .frame(width: 8, height: 8)
            .shadow(color: colour.opacity(0.6), radius: state == .running ? 4 : 0)
            .animation(.easeInOut(duration: 0.6).repeatForever(autoreverses: true),
                       value: state == .running)
    }
    private var colour: Color {
        switch state {
        case .idle:     return .gray
        case .running:  return .green
        case .paused:   return .yellow
        case .finished: return .blue
        }
    }
}


