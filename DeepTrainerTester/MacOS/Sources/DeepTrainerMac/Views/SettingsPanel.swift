//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//  SettingsPanel.swift — Left-hand configuration panel
//  Mirror of WinForms SettingsForm + NetworkSetupControl.
//***************************************************************************

import SwiftUI

struct SettingsPanel: View {
    @Environment(AppState.self) private var state
    @EnvironmentObject private var holder: EngineHolder

    private var engine: TrainingEngine? { holder.engine }

    var body: some View {
        @Bindable var s = state

        ScrollView {
            VStack(alignment: .leading, spacing: 0) {
                header("Data")
                Group {
                    LabeledRow("File") {
                        Text(state.csvFilename.isEmpty ? "—" : state.csvFilename)
                            .foregroundStyle(.secondary)
                            .lineLimit(1)
                            .truncationMode(.middle)
                    }
                }
                .padding(.horizontal, 12)

                Divider().padding(.vertical, 8)

                header("Network Topology")
                Group {
                    // Inputs / outputs
                    StepperRow(label: "Inputs",  value: $s.settings.inputCount,  in: 1...64)
                    StepperRow(label: "Outputs", value: $s.settings.outputCount, in: 1...64)

                    Picker("Input activation", selection: $s.settings.inputActivation) {
                        ForEach(ActivationType.allCases) { a in
                            Text(a.displayName).tag(a)
                        }
                    }
                    .pickerStyle(.menu)
                    .labelsHidden()

                    // Hidden layers
                    HStack {
                        Text("Hidden layers:")
                            .font(.caption).foregroundStyle(.secondary)
                        Spacer()
                        Button("+") {
                            guard state.settings.hiddenLayers.count < 8 else { return }
                            state.settings.hiddenLayers.append(LayerDef())
                        }
                        .buttonStyle(.borderless)
                        Button("−") {
                            if !state.settings.hiddenLayers.isEmpty {
                                state.settings.hiddenLayers.removeLast()
                            }
                        }
                        .buttonStyle(.borderless)
                        .disabled(state.settings.hiddenLayers.isEmpty)
                    }
                    .padding(.top, 4)

                    ForEach($s.settings.hiddenLayers) { $layer in
                        HStack(spacing: 6) {
                            Text("·").foregroundStyle(.secondary)
                            TextField("", value: $layer.neurons, format: .number)
                                .frame(width: 48)
                                .textFieldStyle(.squareBorder)
                            Picker("", selection: $layer.activation) {
                                ForEach(ActivationType.allCases) { a in
                                    Text(a.displayName).tag(a)
                                }
                            }
                            .pickerStyle(.menu)
                            .frame(maxWidth: .infinity)
                        }
                    }

                    StepperRow(label: "Output neurons", value: $s.settings.outputCount, in: 1...64)
                    Picker("Output activation", selection: $s.settings.outputActivation) {
                        ForEach(ActivationType.allCases) { a in
                            Text(a.displayName).tag(a)
                        }
                    }
                    .pickerStyle(.menu)
                }
                .padding(.horizontal, 12)

                Divider().padding(.vertical, 8)

                header("Training")
                Group {
                    Picker("Algorithm", selection: $s.settings.algorithm) {
                        ForEach(AlgorithmType.allCases) { a in
                            Text(a.displayName).tag(a)
                        }
                    }
                    .pickerStyle(.menu)

                    NumericRow("Max iterations", value: $s.settings.maxIterations,
                               note: "0 = unlimited")

                    NumericRow("Norm low",  value: $s.settings.normLow)
                    NumericRow("Norm high", value: $s.settings.normHigh)

                    if state.settings.algorithm.isBackprop {
                        Divider().padding(.vertical, 4)
                        NumericRow("Learn rate", value: $s.settings.learnRate)
                        NumericRow("Momentum",   value: $s.settings.momentum)
                        NumericRow("L2 lambda",  value: $s.settings.l2Lambda)
                    } else {
                        Divider().padding(.vertical, 4)
                        NumericRow("Update increment", value: $s.settings.updateIncrement)
                        NumericRow("Update decrement", value: $s.settings.updateDecrement)
                        NumericRow("Update minimum",   value: $s.settings.updateMinimum)
                        NumericRow("Update maximum",   value: $s.settings.updateMaximum)
                    }
                }
                .padding(.horizontal, 12)

                Divider().padding(.vertical, 8)

                header("Visualisation")
                Group {
                    NumericRow("Update every", value: $s.updateInterval, note: "iterations")

                    Picker("Output index", selection: $s.selectedOutputIdx) {
                        ForEach(0..<max(1, state.settings.outputCount), id: \.self) { i in
                            Text("Output \(i + 1)").tag(i)
                        }
                    }.pickerStyle(.menu)

                    Picker("Input index", selection: $s.selectedInputIdx) {
                        ForEach(0..<max(1, state.settings.inputCount), id: \.self) { i in
                            Text("Input \(i + 1)").tag(i)
                        }
                    }.pickerStyle(.menu)

                    Picker("Weight layer", selection: $s.selectedLayerIdx) {
                        ForEach(1..<max(2, state.settings.allLayers.count), id: \.self) { i in
                            Text("Layer \(i)").tag(i)
                        }
                    }.pickerStyle(.menu)
                }
                .padding(.horizontal, 12)

                Divider().padding(.vertical, 8)

                // Apply button — re-runs prepare() so new settings take effect.
                Button("Apply & Restart") {
                    engine?.tearDown()
                    engine?.prepare()
                }
                .buttonStyle(.borderedProminent)
                .padding(.horizontal, 12)
                .padding(.bottom, 12)
                .disabled(state.isRunning)
            }
        }
    }

    // ── Helpers ───────────────────────────────────────────────────────────

    private func header(_ title: String) -> some View {
        Text(title.uppercased())
            .font(.system(size: 10, weight: .semibold))
            .foregroundStyle(.secondary)
            .padding(.horizontal, 12)
            .padding(.top, 8)
            .padding(.bottom, 2)
    }
}

// ── Reusable row components ───────────────────────────────────────────────

private struct LabeledRow<C: View>: View {
    let label: String
    let content: () -> C

    init(_ label: String, @ViewBuilder content: @escaping () -> C) {
        self.label   = label
        self.content = content
    }

    var body: some View {
        HStack {
            Text(label)
                .font(.system(size: 12))
                .frame(width: 100, alignment: .trailing)
                .foregroundStyle(.secondary)
            content()
            Spacer()
        }
        .padding(.vertical, 2)
    }
}

private struct StepperRow: View {
    let label: String
    @Binding var value: Int
    let range: ClosedRange<Int>

    init(label: String, value: Binding<Int>, in range: ClosedRange<Int>) {
        self.label = label
        self._value = value
        self.range  = range
    }

    var body: some View {
        HStack {
            Text(label)
                .font(.system(size: 12))
                .frame(width: 100, alignment: .trailing)
                .foregroundStyle(.secondary)
            Stepper("\(value)", value: $value, in: range)
        }
        .padding(.vertical, 2)
    }
}

private struct NumericRow: View {
    let label: String
    @Binding var value: Double
    var note: String = ""

    init(_ label: String, value: Binding<Double>, note: String = "") {
        self.label = label
        self._value = value
        self.note   = note
    }

    // Int overload
    init(_ label: String, value: Binding<Int>, note: String = "") {
        self.label = label
        self._value = Binding(
            get: { Double(value.wrappedValue) },
            set: { value.wrappedValue = Int($0) }
        )
        self.note = note
    }

    var body: some View {
        HStack {
            Text(label)
                .font(.system(size: 12))
                .frame(width: 130, alignment: .trailing)
                .foregroundStyle(.secondary)
            TextField("", value: $value, format: .number)
                .textFieldStyle(.squareBorder)
                .frame(width: 80)
            if !note.isEmpty {
                Text(note).font(.system(size: 10)).foregroundStyle(.secondary)
            }
            Spacer()
        }
        .padding(.vertical, 2)
    }
}
