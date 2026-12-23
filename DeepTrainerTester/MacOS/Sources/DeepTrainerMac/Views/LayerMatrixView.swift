//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  LayerMatrixView.swift — Weight matrix colour heatmap
//  Replaces the SharpGL 3-D bar chart from WinForms with a 2-D colour-coded
//  grid rendered on a SwiftUI Canvas.
//***************************************************************************

import SwiftUI

struct LayerMatrixView: View {
    @Environment(AppState.self) private var state

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            // ── Header ─────────────────────────────────────────────────────
            HStack {
                Image(systemName: "square.grid.3x3.fill")
                    .foregroundStyle(.purple)
                let li = state.selectedLayerIdx
                Text("Layer \(li) weight matrix")
                    .font(.headline)
                Spacer()
                let dims = dims(for: li)
                if dims.rows > 0 {
                    Text("\(dims.rows) × \(dims.cols)")
                        .font(.system(size: 11, design: .monospaced))
                        .foregroundStyle(.secondary)
                }
            }
            .padding(.horizontal, 16)
            .padding(.top, 12)

            // ── Heatmap ────────────────────────────────────────────────────
            let li = state.selectedLayerIdx
            let flat = flatWeights(for: li)
            let d    = dims(for: li)

            if flat.isEmpty || d.rows == 0 {
                emptyState("Run at least one training iteration to see weights.")
            } else {
                GeometryReader { geo in
                    HeatmapCanvas(flat: flat, rows: d.rows, cols: d.cols,
                                  size: geo.size)
                }
                .frame(maxWidth: .infinity, maxHeight: .infinity)
                .padding(12)

                // ── Colour scale legend ────────────────────────────────────
                colourScaleLegend(flat: flat)
                    .padding(.horizontal, 12)
                    .padding(.bottom, 12)
            }
        }
        .background(.background)
        .clipShape(RoundedRectangle(cornerRadius: 8))
        .padding(8)
    }

    // ── Data helpers ──────────────────────────────────────────────────────

    private func flatWeights(for layerIdx: Int) -> [Float] {
        let snap = state.snapshot
        // layerIdx is 1-based; snap.weightMatrices is 0-indexed from layer 1
        let idx = layerIdx - 1
        guard idx >= 0, idx < snap.weightMatrices.count else { return [] }
        return snap.weightMatrices[idx]   // [Float]
    }

    private func dims(for layerIdx: Int) -> (rows: Int, cols: Int) {
        let snap = state.snapshot
        let idx  = layerIdx - 1
        guard idx >= 0, idx < snap.weightDims.count else { return (0, 0) }
        return snap.weightDims[idx]
    }

    // ── Colour scale legend ───────────────────────────────────────────────

    private func colourScaleLegend(flat: [Float]) -> some View {
        let mn = flat.min() ?? -1
        let mx = flat.max() ?? 1
        return HStack(spacing: 0) {
            Text(String(format: "%.3g", mn))
                .font(.system(size: 9, design: .monospaced))
                .foregroundStyle(.secondary)
            LinearGradient(
                gradient: Gradient(colors: [
                    heatColour(-1.0), heatColour(-0.5),
                    heatColour(0.0),
                    heatColour(0.5),  heatColour(1.0)
                ]),
                startPoint: .leading, endPoint: .trailing
            )
            .frame(height: 10)
            .clipShape(Capsule())
            .padding(.horizontal, 6)
            Text(String(format: "%.3g", mx))
                .font(.system(size: 9, design: .monospaced))
                .foregroundStyle(.secondary)
        }
    }
}

// ── Canvas heatmap renderer ───────────────────────────────────────────────

private struct HeatmapCanvas: View {
    let flat:  [Float]
    let rows, cols: Int
    let size: CGSize

    var body: some View {
        Canvas { ctx, size in
            guard rows > 0, cols > 0 else { return }

            let cellW = size.width  / CGFloat(cols)
            let cellH = size.height / CGFloat(rows)

            // Compute min/max for normalisation
            let mn = flat.min() ?? -1
            let mx = flat.max() ?? 1
            let range = mx - mn
            let safeDen: Float = range == 0 ? 1 : range

            for r in 0..<rows {
                for c in 0..<cols {
                    let idx = r * cols + c
                    guard idx < flat.count else { break }
                    let raw  = flat[idx]
                    // Normalise to [-1, +1]
                    let norm = Double((raw - mn) / safeDen) * 2.0 - 1.0
                    let colour = heatColour(norm)

                    let rect = CGRect(x: CGFloat(c) * cellW,
                                      y: CGFloat(r) * cellH,
                                      width:  cellW,
                                      height: cellH)
                    ctx.fill(Path(rect), with: .color(colour))
                }
            }
        }
        .border(.quaternary, width: 0.5)
    }
}

// ── Heat colour mapping: blue → cyan → green → yellow → red ──────────────

private func heatColour(_ t: Double) -> Color {
    // t ∈ [-1, +1]
    let v = (t + 1.0) / 2.0   // → [0, 1]
    switch v {
    case ..<0.25:
        let f = v / 0.25
        return Color(red: 0,   green: f,   blue: 1)
    case 0.25..<0.5:
        let f = (v - 0.25) / 0.25
        return Color(red: 0,   green: 1,   blue: 1 - f)
    case 0.5..<0.75:
        let f = (v - 0.5) / 0.25
        return Color(red: f,   green: 1,   blue: 0)
    default:
        let f = (v - 0.75) / 0.25
        return Color(red: 1,   green: 1-f, blue: 0)
    }
}
