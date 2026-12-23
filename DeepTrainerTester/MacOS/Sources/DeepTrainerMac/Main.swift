//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  Main.swift — SwiftUI application entry point
//***************************************************************************

import SwiftUI

@main
struct DeepTrainerMacApp: App {

    @StateObject private var holder = EngineHolder()

    var body: some Scene {
        WindowGroup {
            ContentView()
                .environment(holder.state)
                .environmentObject(holder)
        }
        .windowStyle(.titleBar)
        .windowToolbarStyle(.unified)
        .commands {
            CommandGroup(replacing: .newItem) {}
        }
    }
}

@MainActor
final class EngineHolder: ObservableObject {
    let state: AppState
    let engine: TrainingEngine

    init() {
        let appState = AppState()
        let sample = Utility.sineSample()
        appState.csvData = sample.csv
        appState.csvFilename = "Sine (built-in)"
        appState.settings.inputCount = sample.inputs
        appState.settings.outputCount = sample.outputs
        appState.dataColumns = sample.inputs + sample.outputs
        state = appState
        engine = TrainingEngine(state: appState)
    }
}
