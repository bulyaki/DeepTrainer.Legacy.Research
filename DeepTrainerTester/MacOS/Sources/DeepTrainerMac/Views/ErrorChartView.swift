//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  ErrorChartView.swift — MSE vs iteration line chart
//  Mirror of WinForms ErrorsForm.cs (OxyPlot LineSeries).
//***************************************************************************

import SwiftUI
import Charts

struct ErrorChartView: View {
    @Environment(AppState.self) private var state

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            // ── Header ─────────────────────────────────────────────────────
            HStack {
                Image(systemName: "chart.line.downtrend.xyaxis")
                    .foregroundStyle(.orange)
                Text("Mean Squared Error")
                    .font(.headline)
                Spacer()
                if state.iteration > 0 {
                    Text(String(format: "Latest: %.6f", state.currentMSE))
                        .font(.system(size: 11, design: .monospaced))
                        .foregroundStyle(.secondary)
                }
            }
            .padding(.horizontal, 16)
            .padding(.top, 12)

            // ── Chart ──────────────────────────────────────────────────────
            if state.errorHistory.isEmpty {
                emptyState("Start training to see the error curve.")
            } else {
                Chart(state.errorHistory) { pt in
                    LineMark(
                        x: .value("Iteration", pt.x),
                        y: .value("MSE",        pt.y)
                    )
                    .foregroundStyle(
                        LinearGradient(
                            colors: [.orange, .red],
                            startPoint: .leading,
                            endPoint: .trailing
                        )
                    )
                    .lineStyle(StrokeStyle(lineWidth: 1.5))
                }
                .chartXAxis {
                    AxisMarks(values: .automatic(desiredCount: 6)) { _ in
                        AxisGridLine().foregroundStyle(.quaternary)
                        AxisTick()
                        AxisValueLabel()
                    }
                }
                .chartYAxis {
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
                .chartYScale(domain: .automatic(includesZero: false))
                .padding(.horizontal, 12)
                .padding(.bottom, 12)
                .animation(.none, value: state.errorHistory.count)
            }
        }
        .background(.background)
        .clipShape(RoundedRectangle(cornerRadius: 8))
        .padding(8)
    }
}

// ── Shared empty-state placeholder ────────────────────────────────────────

func emptyState(_ message: String) -> some View {
    VStack {
        Spacer()
        Image(systemName: "chart.bar.doc.horizontal")
            .font(.largeTitle)
            .foregroundStyle(.quaternary)
        Text(message)
            .font(.callout)
            .foregroundStyle(.secondary)
            .multilineTextAlignment(.center)
        Spacer()
    }
    .frame(maxWidth: .infinity, maxHeight: .infinity)
}
