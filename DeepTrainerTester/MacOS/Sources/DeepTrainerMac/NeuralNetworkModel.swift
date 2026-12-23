//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  NeuralNetworkModel.swift
//  XNNS (XML) import / export.  Mirror of WinForms NeuralNetworkModel.cs.
//***************************************************************************

import Foundation
import AppKit
import UniformTypeIdentifiers
import DeepTrainerBridge

enum NeuralNetworkModel {

    // ── XNNS Export ───────────────────────────────────────────────────────

    /// Shows a save panel then serialises the model weights to an .xnns XML file.
    @MainActor static func exportXNNS(xml: String) async {
        let panel = NSSavePanel()
        panel.title           = "Export Neural Network State"
        panel.nameFieldLabel  = "File name:"
        panel.allowedContentTypes = [UTType(filenameExtension: "xnns", conformingTo: .xml) ?? .xml, .xml]
        panel.nameFieldStringValue = "network.xnns"

        let resp = panel.runModal()
        guard resp == .OK, let url = panel.url else { return }

        do {
            try xml.write(to: url, atomically: true, encoding: .utf8)
        } catch {
            showAlert("Export failed", detail: error.localizedDescription)
        }
    }

    /// Shows an open panel then loads weights / settings from an .xnns file.
    /// Returns the updated settings (topology / hyperparams) or nil on cancel/error.
    @MainActor static func importXNNS() async -> Checkpoint? {
        let panel = NSOpenPanel()
        panel.title   = "Import Neural Network State"
        panel.allowedContentTypes = [UTType(filenameExtension: "xnns", conformingTo: .xml) ?? .xml, .xml]
        panel.allowsMultipleSelection = false

        let resp = panel.runModal()
        guard resp == .OK, let url = panel.url else { return nil }

        do {
            let xml = try String(contentsOf: url, encoding: .utf8)
            return try parseXNNS(xml: xml)
        } catch {
            showAlert("Import failed", detail: error.localizedDescription)
            return nil
        }
    }

    // ── XML builder ───────────────────────────────────────────────────────

    static func buildXML(handle: DTHandle,
                                  settings: NeuralNetworkSettings) -> String {
        var sb = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        sb += "<DeepTrainer>\n"
        sb += "  <Settings>\n"
        sb += "    <Algorithm>\(settings.algorithm.rawValue)</Algorithm>\n"
        sb += "    <NormLow>\(settings.normLow)</NormLow>\n"
        sb += "    <NormHigh>\(settings.normHigh)</NormHigh>\n"
        sb += "    <LearnRate>\(settings.learnRate)</LearnRate>\n"
        sb += "    <Momentum>\(settings.momentum)</Momentum>\n"
        sb += "    <L2Lambda>\(settings.l2Lambda)</L2Lambda>\n"
        sb += "    <UpdateIncrement>\(settings.updateIncrement)</UpdateIncrement>\n"
        sb += "    <UpdateDecrement>\(settings.updateDecrement)</UpdateDecrement>\n"
        sb += "    <UpdateMinimum>\(settings.updateMinimum)</UpdateMinimum>\n"
        sb += "    <UpdateMaximum>\(settings.updateMaximum)</UpdateMaximum>\n"
        // Topology
        let neurons = settings.neuronCountArray
        let acts    = settings.activationArray
        sb += "    <Layers count=\"\(neurons.count)\">\n"
        for i in 0..<neurons.count {
            sb += "      <Layer neurons=\"\(neurons[i])\" activation=\"\(acts[i])\"/>\n"
        }
        sb += "    </Layers>\n"
        sb += "  </Settings>\n"

        // Weights
        let layerCount = Int(dt_get_layer_count(handle))
        sb += "  <Weights layers=\"\(layerCount)\">\n"
        for li in 1..<layerCount {
            var rows: UInt32 = 0, cols: UInt32 = 0
            dt_get_weight_matrix(handle, UInt32(li), nil, &rows, &cols)
            var flat = [Float](repeating: 0, count: Int(rows) * Int(cols))
            flat.withUnsafeMutableBufferPointer { fb in
                dt_get_weight_matrix(handle, UInt32(li), fb.baseAddress, &rows, &cols)
            }
            let total = Int(rows) * Int(cols)
            let values = flat.prefix(total).map { String($0) }
                             .joined(separator: " ")
            sb += "    <WeightMatrix layer=\"\(li)\" rows=\"\(rows)\" cols=\"\(cols)\">"
            sb += values
            sb += "</WeightMatrix>\n"

            var count: UInt32 = 0
            dt_get_bias_vector(handle, UInt32(li), nil, &count)
            var bvec = [Float](repeating: 0, count: Int(count))
            bvec.withUnsafeMutableBufferPointer { bb in
                dt_get_bias_vector(handle, UInt32(li), bb.baseAddress, &count)
            }
            let biasValues = bvec.prefix(Int(count)).map { String($0) }
                                 .joined(separator: " ")
            sb += "    <BiasVector layer=\"\(li)\" count=\"\(count)\">"
            sb += biasValues
            sb += "</BiasVector>\n"
        }
        sb += "  </Weights>\n"
        sb += "</DeepTrainer>\n"
        return sb
    }

    // ── XML parser ────────────────────────────────────────────────────────

    struct Checkpoint {
        let settings: NeuralNetworkSettings
        let weights: [[Float]]
        let biases: [[Float]]

        func restore(into handle: DTHandle) {
            let sizes = settings.neuronCountArray
            for layer in 1..<sizes.count {
                weights[layer - 1].withUnsafeBufferPointer {
                    dt_set_weight_matrix(handle, UInt32(layer), $0.baseAddress, sizes[layer], sizes[layer - 1])
                }
                biases[layer - 1].withUnsafeBufferPointer {
                    dt_set_bias_vector(handle, UInt32(layer), $0.baseAddress, sizes[layer])
                }
            }
        }
    }

    static func parseXNNS(xml: String) throws -> Checkpoint {
        guard let data = xml.data(using: .utf8) else {
            throw ParseError.invalid
        }

        let doc = try XMLDocument(data: data, options: .nodeLoadExternalEntitiesNever)
        var s = NeuralNetworkSettings()

        // Settings
        if let algStr = try doc.nodes(forXPath: "//Algorithm").first?.stringValue,
           let algRaw = Int32(algStr), let alg = AlgorithmType(rawValue: algRaw) {
            s.algorithm = alg
        }
        if let v = try doc.nodes(forXPath: "//NormLow").first?.stringValue,
           let d = Double(v) { s.normLow = d }
        if let v = try doc.nodes(forXPath: "//NormHigh").first?.stringValue,
           let d = Double(v) { s.normHigh = d }
        if let v = try doc.nodes(forXPath: "//LearnRate").first?.stringValue,
           let d = Double(v) { s.learnRate = d }
        if let v = try doc.nodes(forXPath: "//Momentum").first?.stringValue,
           let d = Double(v) { s.momentum = d }
        if let v = try doc.nodes(forXPath: "//L2Lambda").first?.stringValue,
           let d = Double(v) { s.l2Lambda = d }
        if let v = try doc.nodes(forXPath: "//UpdateIncrement").first?.stringValue,
           let d = Double(v) { s.updateIncrement = d }
        if let v = try doc.nodes(forXPath: "//UpdateDecrement").first?.stringValue,
           let d = Double(v) { s.updateDecrement = d }
        if let v = try doc.nodes(forXPath: "//UpdateMinimum").first?.stringValue,
           let d = Double(v) { s.updateMinimum = d }
        if let v = try doc.nodes(forXPath: "//UpdateMaximum").first?.stringValue,
           let d = Double(v) { s.updateMaximum = d }

        // Topology
        let layerNodes = try doc.nodes(forXPath: "//Layer")
        guard layerNodes.count >= 3 else { throw ParseError.invalid }
        do {
            var hidden: [LayerDef] = []
            for (i, node) in layerNodes.enumerated() {
                guard let el = node as? XMLElement,
                      let n = Int(el.attribute(forName: "neurons")?.stringValue ?? ""),
                      n > 0, UInt32(exactly: n) != nil,
                      let raw = Int32(el.attribute(forName: "activation")?.stringValue ?? ""),
                      let a = ActivationType(rawValue: raw) else { throw ParseError.invalid }
                if i == 0 {
                    s.inputCount = n
                    s.inputActivation = a
                } else if i == layerNodes.count - 1 {
                    s.outputCount = n
                    s.outputActivation = a
                } else {
                    hidden.append(LayerDef(neurons: n, activation: a))
                }
            }
            s.hiddenLayers = hidden
        }

        let sizes = s.neuronCountArray
        func readLayers(_ name: String, matrix: Bool) throws -> [[Float]] {
            var layers = [[Float]](repeating: [], count: sizes.count - 1)
            let nodes = try doc.nodes(forXPath: "/DeepTrainer/Weights/" + name)
            guard nodes.count == layers.count else { throw ParseError.invalid }
            for node in nodes {
                guard let element = node as? XMLElement else { throw ParseError.invalid }
                func number(_ key: String) -> UInt32? {
                    UInt32(element.attribute(forName: key)?.stringValue ?? "")
                }
                guard let index = number("layer"), index > 0, index < sizes.count else {
                    throw ParseError.invalid
                }
                let i = Int(index)
                let cols = matrix ? sizes[i - 1] : 1
                guard layers[i - 1].isEmpty, number(matrix ? "rows" : "count") == sizes[i],
                      !matrix || number("cols") == cols else { throw ParseError.invalid }
                let values = try (element.stringValue ?? "").split(whereSeparator: { $0.isWhitespace }).map {
                    guard let value = Float($0), value.isFinite else { throw ParseError.invalid }
                    return value
                }
                guard UInt64(values.count) == UInt64(sizes[i]) * UInt64(cols) else { throw ParseError.invalid }
                layers[i - 1] = values
            }
            return layers
        }
        return try Checkpoint(settings: s, weights: readLayers("WeightMatrix", matrix: true),
                              biases: readLayers("BiasVector", matrix: false))
    }

    // ── Helpers ───────────────────────────────────────────────────────────

    @MainActor private static func showAlert(_ msg: String, detail: String) {
        let a = NSAlert()
        a.messageText     = msg
        a.informativeText = detail
        a.runModal()
    }

    enum ParseError: LocalizedError {
        case invalid
        var errorDescription: String? { "Invalid XNNS file." }
    }
}
