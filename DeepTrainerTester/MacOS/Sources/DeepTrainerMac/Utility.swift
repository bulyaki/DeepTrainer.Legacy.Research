//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  Utility.swift
//  CSV parsing, sample-data generation, and file helpers.
//  Mirror of WinForms Utility.cs.
//***************************************************************************

import Foundation

enum Utility {

    // ── CSV loading ───────────────────────────────────────────────────────

    /// Returns the raw CSV string loaded from a file URL.
    static func loadCSV(from url: URL) throws -> (csv: String, columns: Int) {
        let raw = try String(contentsOf: url, encoding: .utf8)
        let trimmed = raw.trimmingCharacters(in: .whitespacesAndNewlines)
        guard !trimmed.isEmpty else { throw Err.emptyFile }

        let firstLine = trimmed.components(separatedBy: .newlines).first ?? ""
        let delim: Character = firstLine.contains(";") ? ";" : ","
        let cols = firstLine.split(separator: delim, omittingEmptySubsequences: false).count

        return (trimmed, cols)
    }

    // ── Activation string conversion ──────────────────────────────────────

    static func toActivationType(_ name: String) -> ActivationType {
        switch name.lowercased() {
        case "linear":   return .linear
        case "sigmoid":  return .sigmoid
        case "tanh":     return .tanh
        case "arctan":   return .arctan
        case "relu":     return .relu
        case "prelu":    return .prelu
        case "elu":      return .elu
        case "softplus": return .softplus
        default:         return .tanh
        }
    }

    // ── Built-in sample dataset generation ───────────────────────────────
    // Matching the embedded resources from the WinForms version.

    /// x  ;  sin(x)
    static func sineSample(rows: Int = 1500) -> (csv: String, inputs: Int, outputs: Int) {
        var lines: [String] = []
        for i in 0..<rows {
            let x = -3.14159 + Double(i) * (6.28318 / Double(rows))
            let y = sin(x)
            lines.append("\(format6(x));\(format6(y))")
        }
        return (lines.joined(separator: "\n"), 1, 1)
    }

    /// x  ;  sin(x)/x
    static func sinXoverXSample(rows: Int = 1500) -> (csv: String, inputs: Int, outputs: Int) {
        var lines: [String] = []
        for i in 0..<rows {
            let x = -3.0 * .pi + Double(i) * (6.0 * .pi / Double(rows - 1))
            let y = x == 0 ? 1.0 : sin(x) / x
            lines.append("\(format6(x));\(format6(y))")
        }
        return (lines.joined(separator: "\n"), 1, 1)
    }

    /// x  ;  x^2  ;  √x
    static func sqrSqrtSample(rows: Int = 1500) -> (csv: String, inputs: Int, outputs: Int) {
        var lines: [String] = []
        for i in 0..<rows {
            let x = Double(i) * (4.0 / Double(rows - 1))
            let y1 = x * x
            let y2 = sqrt(x)
            lines.append("\(format6(x));\(format6(y1));\(format6(y2))")
        }
        return (lines.joined(separator: "\n"), 1, 2)
    }

    /// x  ;  x^3
    static func cubicSample(rows: Int = 1500) -> (csv: String, inputs: Int, outputs: Int) {
        var lines: [String] = []
        for i in 0..<rows {
            let x = -2.0 + Double(i) * (4.0 / Double(rows - 1))
            let y = x * x * x
            lines.append("\(format6(x));\(format6(y))")
        }
        return (lines.joined(separator: "\n"), 1, 1)
    }

    /// Archimedean spiral: t  ;  x=t·cos(t)  ;  y=t·sin(t)
    static func spiralSample(rows: Int = 1500) -> (csv: String, inputs: Int, outputs: Int) {
        var lines: [String] = []
        for i in 0..<rows {
            let t  = Double(i) * (4.0 * .pi / Double(rows - 1))
            let x  = t * cos(t)
            let y  = t * sin(t)
            lines.append("\(format6(t));\(format6(x));\(format6(y))")
        }
        return (lines.joined(separator: "\n"), 1, 2)
    }

    // ── Error helpers ─────────────────────────────────────────────────────

    enum Err: LocalizedError {
        case emptyFile
        var errorDescription: String? { "The file is empty." }
    }

    // ── Private ───────────────────────────────────────────────────────────

    private static func format6(_ v: Double) -> String {
        String(format: "%.6f", v)
    }
}
