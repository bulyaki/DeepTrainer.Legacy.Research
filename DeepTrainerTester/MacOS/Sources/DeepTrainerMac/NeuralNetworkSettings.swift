//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  NeuralNetworkSettings.swift
//  Mirror of WinForms NeuralNetworkSettings.cs
//***************************************************************************

import Foundation
import DeepTrainerBridge

// ── Activation function ───────────────────────────────────────────────────

enum ActivationType: Int32, CaseIterable, Identifiable, Codable {
    case linear    = -3
    case sigmoid   =  0
    case tanh      =  1
    case arctan    =  2
    case relu      =  3
    case prelu     =  4
    case elu       =  5
    case softplus  =  6

    var id: Int32 { rawValue }

    var displayName: String {
        switch self {
        case .linear:   return "Linear"
        case .sigmoid:  return "Sigmoid"
        case .tanh:     return "TanH"
        case .arctan:   return "ArcTan"
        case .relu:     return "ReLU"
        case .prelu:    return "PReLU"
        case .elu:      return "ELU"
        case .softplus: return "SoftPlus"
        }
    }
}

// ── Training algorithm ────────────────────────────────────────────────────

enum AlgorithmType: Int32, CaseIterable, Identifiable, Codable {
    case backprop            = 0
    case batchBackprop       = 1
    case distBatchBackprop   = 2
    case rprop               = 3
    case distRprop           = 4

    var id: Int32 { rawValue }

    var displayName: String {
        switch self {
        case .backprop:          return "Backpropagation"
        case .batchBackprop:     return "Batch Backpropagation"
        case .distBatchBackprop: return "Distributed Batch Backpropagation"
        case .rprop:             return "Resilient Propagation"
        case .distRprop:         return "Distributed Resilient Propagation"
        }
    }

    var isBackprop: Bool {
        self == .backprop || self == .batchBackprop || self == .distBatchBackprop
    }
    var isRprop: Bool { !isBackprop }
}

// ── Per-layer description ─────────────────────────────────────────────────

struct LayerDef: Identifiable, Codable, Equatable {
    var id   = UUID()
    var neurons: Int = 16
    var activation: ActivationType = .tanh
}

// ── Full settings bundle ──────────────────────────────────────────────────

struct NeuralNetworkSettings: Codable {
    // Network topology
    var inputCount:  Int = 1
    var outputCount: Int = 1
    var hiddenLayers: [LayerDef] = [LayerDef()]

    var inputActivation:  ActivationType = .linear
    var outputActivation: ActivationType = .tanh

    // Training
    var algorithm:       AlgorithmType = .distRprop
    var maxIterations:   Int = 0          // 0 = unlimited

    // Normalisation
    var normLow:  Double = -0.9
    var normHigh: Double =  0.9

    // Backprop params
    var learnRate: Double = 0.3
    var momentum:  Double = 0.8
    var l2Lambda:  Double = 0.0

    // RProp params
    var updateIncrement: Double = 1.2
    var updateDecrement: Double = 0.5
    var updateMinimum:   Double = 1e-6
    var updateMaximum:   Double = 50.0

    // UI state
    var selectedFilename: String = ""

    // ── Helpers ───────────────────────────────────────────────────────────

    /// Full layer list including input and output pseudo-layers.
    var allLayers: [LayerDef] {
        var result: [LayerDef] = []
        result.append(LayerDef(neurons: inputCount,  activation: inputActivation))
        result.append(contentsOf: hiddenLayers)
        result.append(LayerDef(neurons: outputCount, activation: outputActivation))
        return result
    }

    /// Flat neuron count array for the C bridge (all layers in order).
    var neuronCountArray: [UInt32] {
        allLayers.map { UInt32($0.neurons) }
    }

    /// Flat activation array for the C bridge.
    var activationArray: [Int32] {
        allLayers.map { $0.activation.rawValue }
    }
}
