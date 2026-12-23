//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  ComparisonView.swift — Input vs Target/Output overlay scatter
//  Mirror of WinForms ComparisonForm.cs
//***************************************************************************

import SwiftUI
import Charts

struct ComparisonView: View {
    @Environment(AppState.self) private var state

    private var targets: [DataPoint] {
        let ii = state.selectedInputIdx
        let oi = state.selectedOutputIdx
        let snap = state.snapshot
        guard ii < snap.comparisonPoints.count,
              oi < snap.comparisonPoints[ii].count else { return [] }
        return snap.comparisonPoints[ii][oi]
    }

    private var outputs: [DataPoint] {
        let ii = state.selectedInputIdx
        let oi = state.selectedOutputIdx
        let snap = state.snapshot
        guard ii < snap.comparisonOutputs.count,
              oi < snap.comparisonOutputs[ii].count else { return [] }
        return snap.comparisonOutputs[ii][oi]
    }

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            // ── Header ─────────────────────────────────────────────────────
            HStack {
                Image(systemName: "waveform.path.ecg")
                    .foregroundStyle(.green)
                Text("Comparison — Input \(state.selectedInputIdx + 1) → Output \(state.selectedOutputIdx + 1)")
                    .font(.headline)
                Spacer()
                // Legend
                HStack(spacing: 12) {
                    legendDot(.green, "Target")
                    legendDot(.blue,  "Output")
                }
                .font(.system(size: 11))
                .foregroundStyle(.secondary)
            }
            .padding(.horizontal, 16)
            .padding(.top, 12)

            // ── Chart ──────────────────────────────────────────────────────
            if targets.isEmpty && outputs.isEmpty {
                emptyState("Run at least one training iteration.")
            } else {
                Chart {
                    ForEach(targets) { pt in
                        PointMark(
                            x: .value("Input",  pt.x),
                            y: .value("Target", pt.y)
                        )
                        .foregroundStyle(.green.opacity(0.6))
                        .symbolSize(16)
                    }
                    ForEach(outputs) { pt in
                        PointMark(
                            x: .value("Input",  pt.x),
                            y: .value("Output", pt.y)
                        )
                        .foregroundStyle(.blue.opacity(0.6))
                        .symbolSize(16)
                    }
                }
                .chartXAxisLabel("Input")
                .chartYAxisLabel("Value")
                .chartXAxis { standardAxis() }
                .chartYAxis { standardAxis() }
                .padding(.horizontal, 12)
                .padding(.bottom, 12)
            }
        }
        .background(.background)
        .clipShape(RoundedRectangle(cornerRadius: 8))
        .padding(8)
    }

    private func legendDot(_ color: Color, _ label: String) -> some View {
        HStack(spacing: 4) {
            Circle().fill(color).frame(width: 8, height: 8)
            Text(label)
        }
    }
}
