//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  NeuralNetworkModel.swift
//  XNNS (XML) import / export.  Mirror of WinForms NeuralNetworkModel.cs.
//***************************************************************************

import Foundation
import AppKit
import DeepTrainerBridge

enum NeuralNetworkModel {

    // ── XNNS Export ───────────────────────────────────────────────────────

    /// Shows a save panel then serialises the model weights to an .xnns XML file.
    static func exportXNNS(handle: DTHandle, settings: NeuralNetworkSettings) async {
        let panel = NSSavePanel()
        panel.title           = "Export Neural Network State"
        panel.nameFieldLabel  = "File name:"
        panel.allowedContentTypes = [.xml]
        panel.nameFieldStringValue = "network.xnns"

        let resp = await panel.beginSheetModal(for: NSApp.keyWindow ?? NSApp.mainWindow!)
        guard resp == .OK, let url = panel.url else { return }

        let xml = buildXML(handle: handle, settings: settings)
        do {
            try xml.write(to: url, atomically: true, encoding: .utf8)
        } catch {
            showAlert("Export failed", detail: error.localizedDescription)
        }
    }

    /// Shows an open panel then loads weights / settings from an .xnns file.
    /// Returns the updated settings (topology / hyperparams) or nil on cancel/error.
    static func importXNNS(handle: DTHandle?) async
            -> (settings: NeuralNetworkSettings, csv: String)? {
        let panel = NSOpenPanel()
        panel.title   = "Import Neural Network State"
        panel.allowedContentTypes = [.xml]
        panel.allowsMultipleSelection = false

        let resp = await panel.beginSheetModal(for: NSApp.keyWindow ?? NSApp.mainWindow!)
        guard resp == .OK, let url = panel.url else { return nil }

        do {
            let xml = try String(contentsOf: url, encoding: .utf8)
            return try parseXNNS(xml: xml, handle: handle)
        } catch {
            showAlert("Import failed", detail: error.localizedDescription)
            return nil
        }
    }

    // ── XML builder ───────────────────────────────────────────────────────

    private static func buildXML(handle: DTHandle,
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
            var flat = [Float](repeating: 0, count: 512 * 512)
            flat.withUnsafeMutableBufferPointer { fb in
                dt_get_weight_matrix(handle, UInt32(li), fb.baseAddress, &rows, &cols)
            }
            let total = Int(rows * cols)
            let values = flat.prefix(total).map { String(format: "%.8g", $0) }
                             .joined(separator: " ")
            sb += "    <WeightMatrix layer=\"\(li)\" rows=\"\(rows)\" cols=\"\(cols)\">"
            sb += values
            sb += "</WeightMatrix>\n"

            var count: UInt32 = 0
            var bvec = [Float](repeating: 0, count: 512)
            bvec.withUnsafeMutableBufferPointer { bb in
                dt_get_bias_vector(handle, UInt32(li), bb.baseAddress, &count)
            }
            let biasValues = bvec.prefix(Int(count)).map { String(format: "%.8g", $0) }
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

    private static func parseXNNS(xml: String,
                                   handle: DTHandle?) throws
            -> (settings: NeuralNetworkSettings, csv: String) {
        guard let data = xml.data(using: .utf8) else {
            throw ParseError.invalid
        }

        let doc = try XMLDocument(data: data)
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
        if !layerNodes.isEmpty {
            var hidden: [LayerDef] = []
            for (i, node) in layerNodes.enumerated() {
                guard let el = node as? XMLElement else { continue }
                let n = Int(el.attribute(forName: "neurons")?.stringValue ?? "1") ?? 1
                let aRaw = Int32(el.attribute(forName: "activation")?.stringValue ?? "1") ?? 1
                let a = ActivationType(rawValue: aRaw) ?? .tanh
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

        // Weights (applied to the handle if provided)
        if let h = handle {
            let weightNodes = try doc.nodes(forXPath: "//WeightMatrix")
            for node in weightNodes {
                guard let el = node as? XMLElement,
                      let layerStr = el.attribute(forName: "layer")?.stringValue,
                      let rowsStr  = el.attribute(forName: "rows")?.stringValue,
                      let colsStr  = el.attribute(forName: "cols")?.stringValue,
                      let li = UInt32(layerStr), let r = UInt32(rowsStr), let c = UInt32(colsStr)
                else { continue }
                let values = (el.stringValue ?? "").split(separator: " ").compactMap { Float($0) }
                values.withUnsafeBufferPointer { vb in
                    dt_set_weight_matrix(h, li, vb.baseAddress, r, c)
                }
            }
            let biasNodes = try doc.nodes(forXPath: "//BiasVector")
            for node in biasNodes {
                guard let el = node as? XMLElement,
                      let layerStr = el.attribute(forName: "layer")?.stringValue,
                      let cntStr   = el.attribute(forName: "count")?.stringValue,
                      let li = UInt32(layerStr), let cnt = UInt32(cntStr)
                else { continue }
                let values = (el.stringValue ?? "").split(separator: " ").compactMap { Float($0) }
                values.withUnsafeBufferPointer { vb in
                    dt_set_bias_vector(h, li, vb.baseAddress, cnt)
                }
            }
        }

        // XNNS doesn't embed the training CSV; caller must re-load it.
        return (s, "")
    }

    // ── Helpers ───────────────────────────────────────────────────────────

    private static func showAlert(_ msg: String, detail: String) {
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
