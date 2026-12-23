//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  RegressionView.swift — Target vs. Network-Output scatter plot
//  Mirror of WinForms RegressionForm.cs
//***************************************************************************

import SwiftUI
import Charts

struct RegressionView: View {
    @Environment(AppState.self) private var state

    private var points: [DataPoint] {
        let oi = state.selectedOutputIdx
        let snap = state.snapshot
        guard oi < snap.regressionPoints.count else { return [] }
        return snap.regressionPoints[oi]
    }

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            // ── Header ─────────────────────────────────────────────────────
            HStack {
                Image(systemName: "chart.dots.scatter")
                    .foregroundStyle(.blue)
                Text("Regression — Output \(state.selectedOutputIdx + 1)")
                    .font(.headline)
                Spacer()
                Text("\(points.count) samples")
                    .font(.system(size: 11))
                    .foregroundStyle(.secondary)
            }
            .padding(.horizontal, 16)
            .padding(.top, 12)

            // ── Chart ──────────────────────────────────────────────────────
            if points.isEmpty {
                emptyState("Run at least one training iteration.")
            } else {
                Chart {
                    // Ideal diagonal (y = x)
                    let allVals = points.flatMap { [$0.x, $0.y] }
                    let lo = allVals.min() ?? 0
                    let hi = allVals.max() ?? 1
                    LineMark(
                        x: .value("Target", lo),
                        y: .value("Output", lo)
                    )
                    LineMark(
                        x: .value("Target", hi),
                        y: .value("Output", hi)
                    )
                    .foregroundStyle(.gray.opacity(0.4))
                    .lineStyle(StrokeStyle(lineWidth: 1, dash: [4, 4]))
                    .annotation(position: .top) {
                        Text("ideal")
                            .font(.system(size: 9))
                            .foregroundStyle(.secondary)
                    }

                    // Scatter points
                    ForEach(points) { pt in
                        PointMark(
                            x: .value("Target", pt.x),
                            y: .value("Output", pt.y)
                        )
                        .foregroundStyle(.blue.opacity(0.55))
                        .symbolSize(18)
                    }
                }
                .chartXAxisLabel("Target")
                .chartYAxisLabel("Network Output")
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
}

// ── Shared axis style ─────────────────────────────────────────────────────

@AxisContentBuilder
func standardAxis() -> some AxisContent {
    AxisMarks(values: .automatic(desiredCount: 5)) { v in
        AxisGridLine().foregroundStyle(.quaternary)
        AxisTick()
        AxisValueLabel {
            if let d = v.as(Double.self) {
                Text(String(format: "%.3g", d))
                    .font(.system(size: 9, design: .monospaced))
            }
        }
    }
}
