//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  AppState.swift
//  Central observable state shared between views and the training engine.
//***************************************************************************

import Foundation
import Observation

// ── Simple 2-D point (avoids Charts import in non-chart files) ────────────

struct DataPoint: Identifiable {
    let id   = UUID()
    let x, y : Double
}

// ── Visualisation snapshot produced once per N iterations ─────────────────

struct VisSnapshot {
    var errorHistory:       [DataPoint]             = []   // (iteration, MSE)
    var regressionPoints:   [[DataPoint]]           = []   // [outputIdx][(target,output)]
    var comparisonPoints:   [[[DataPoint]]]         = []   // [inputIdx][outputIdx][(input,target)]
    var comparisonOutputs:  [[[DataPoint]]]         = []   // [inputIdx][outputIdx][(input,output)]
    var weightMatrices:     [[Float]]               = []   // [layerIdx] → flat row-major floats
    var weightDims:         [(rows: Int, cols: Int)] = []  // [layerIdx]
}

// ── Training state ────────────────────────────────────────────────────────

enum TrainingState {
    case idle, running, paused, finished
}

// ── Central application state ─────────────────────────────────────────────

@Observable
final class AppState {
    // Settings (persisted between sessions)
    var settings = NeuralNetworkSettings()

    // Training lifecycle
    var trainingState:  TrainingState = .idle
    var iteration:      UInt64        = 0
    var currentMSE:     Double        = 0.0
    var speedKCpS:      Double        = 0.0   // kilo-connections per second
    var hardwareThreads: UInt32       = 0
    var connections:    UInt64        = 0

    // Loaded CSV data (raw string kept for re-use on re-init)
    var csvData: String = ""
    var csvFilename: String = ""
    var dataColumns: Int = 2

    // Visualisation data (updated every updateInterval iterations)
    var snapshot = VisSnapshot()
    var selectedOutputIdx: Int = 0
    var selectedInputIdx:  Int = 0
    var selectedLayerIdx:  Int = 1

    // Error history (grows over the training session)
    var errorHistory: [DataPoint] = []

    // UI
    var statusMessage: String = "Ready"
    var showErrorChart:    Bool = true
    var showRegression:    Bool = true
    var showComparison:    Bool = true
    var showWeightMatrix:  Bool = true

    // Update frequency
    var updateInterval: Int = 5   // refresh vis every N iterations

    // ── Derived helpers ───────────────────────────────────────────────────

    var isIdle:    Bool { trainingState == .idle    }
    var isRunning: Bool { trainingState == .running  }
    var isPaused:  Bool { trainingState == .paused   }

    var progressText: String {
        if iteration == 0 { return "" }
        let mseStr   = String(format: "%.6f", currentMSE)
        let speedStr = String(format: "%.1f", speedKCpS)
        let iterStr  = String(iteration)
        return "Iter: \(iterStr)  MSE: \(mseStr)  Speed: \(speedStr) kCpS  Threads: \(hardwareThreads)"
    }

    // Append a new error point and keep the list bounded (max 10,000 points)
    func recordError(iteration: UInt64, mse: Double) {
        errorHistory.append(DataPoint(x: Double(iteration), y: mse))
        if errorHistory.count > 10_000 {
            // Downsample: keep every other point
            errorHistory = stride(from: 0, to: errorHistory.count, by: 2).map { errorHistory[$0] }
        }
    }

    // Reset all visualisation state
    func resetVisualisations() {
        iteration = 0
        currentMSE = 0
        speedKCpS = 0
        errorHistory = []
        snapshot = VisSnapshot()
    }
}
