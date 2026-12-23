//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  Main.swift — SwiftUI application entry point
//***************************************************************************

import SwiftUI

@main
struct DeepTrainerMacApp: App {

    @State private var appState  = AppState()
    @State private var engine: TrainingEngine?

    var body: some Scene {
        WindowGroup {
            ContentView()
                .environment(appState)
                .onAppear {
                    let e = TrainingEngine(state: appState)
                    engine = e
                    // Load sine sample so the UI is immediately usable
                    let sample = Utility.sineSample()
                    appState.csvData     = sample.csv
                    appState.csvFilename = "Sine (built-in)"
                    appState.settings.inputCount  = sample.inputs
                    appState.settings.outputCount = sample.outputs
                    appState.dataColumns = sample.inputs + sample.outputs
                }
                .environmentObject(EngineHolder(engine: engine))
        }
        .windowStyle(.titleBar)
        .windowToolbarStyle(.unified)
        .commands {
            CommandGroup(replacing: .newItem) {}
        }
    }
}

// ── Thin wrapper so ContentView can reach the engine via @EnvironmentObject ─

final class EngineHolder: ObservableObject {
    var engine: TrainingEngine?
    init(engine: TrainingEngine?) { self.engine = engine }
}
