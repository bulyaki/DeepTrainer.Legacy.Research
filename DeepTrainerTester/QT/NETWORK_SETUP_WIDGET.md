# Network Setup Widget

## Overview

The `NetworkSetupWidget` is a custom Qt widget that replicates the WinForms `NetworkSetupControl` for configuring neural network topology. It provides an intuitive visual interface for designing networks with up to 10 layers (1 input + 8 hidden + 1 output).

## Layout

```
┌─────────────────────────────────────────────────────────────┐
│ Neural Network Topology                                     │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│ Inputs:  [────────────────────────────────]  Outputs:      │
│          ◄─────────────────────────────────►                │
│          Slider (1-8 hidden layers)                         │
│                                                             │
│ [54] [54] [54] [54] [54] [54] [54] [54] [54] [54]          │
│  ↑    ↑    ↑    ↑    ↑    ↑    ↑    ↑    ↑    ↑           │
│  In   H1   H2   H3   H4   H5   H6   H7   H8   Out          │
│                                                             │
│ [🔓] [▼] [▼] [▼] [▼] [▼] [▼] [▼] [▼] [▼] [▼]              │
│ Lock Act Act Act Act Act Act Act Act Act Act               │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## Components

### 1. Horizontal Slider
- **Range**: 1-8 hidden layers
- **Default**: 3 hidden layers
- **Function**: Controls visibility of hidden layer controls
- **Behavior**: 
  - Input (layer 0) and Output (layer 9) are always visible
  - Hidden layers (1-8) show/hide based on slider value

### 2. Neuron Count Spin Boxes (10 total)
- **Position**: Middle row
- **Width**: 54 pixels each
- **Range**: 1-256 neurons
- **Default**: 16 neurons
- **Special Behavior**:
  - **Layer 0 (Input)**: Constrained by `dataColumns - outputs`
  - **Layers 1-8 (Hidden)**: Freely configurable
  - **Layer 9 (Output)**: Constrained by `dataColumns - inputs`
  - Input and Output are linked: `inputs + outputs = dataColumns`

### 3. Activation Function Combo Boxes (10 total)
- **Position**: Bottom row
- **Width**: 54 pixels each
- **Options**: Linear, Sigmoid, TanH, ArcTan, ReLU, PReLU, ELU, SoftPlus
- **Default**: 
  - Input layer: Sigmoid (hidden)
  - Hidden layers: TanH
  - Output layer: TanH (user should change to Linear for regression)
- **Special Behavior**:
  - Layer 0 combo is hidden (input layer activation is implicit)

### 4. Lock Button
- **Position**: Left of activation combos
- **Size**: 26x20 pixels
- **States**:
  - **Unlocked** (default): Each hidden layer can have different activations
  - **Locked**: All visible hidden layers synchronized to same activation
- **Behavior**: When locked, changing any hidden layer activation updates all others

## API

### Public Methods

```cpp
// Get current network configuration
std::vector<unsigned int> getNeuronCounts() const;
std::vector<int> getActivations() const;

// Set constraints based on dataset
void setDataColumns(unsigned int columns);
void setDataInputs(unsigned int inputs);
void setDataOutputs(unsigned int outputs);
```

### Signals

```cpp
void setupChanged();  // Emitted when any configuration changes
```

## Usage Example

```cpp
// Create widget
NetworkSetupWidget* setup = new NetworkSetupWidget(parent);

// Connect to changes
connect(setup, &NetworkSetupWidget::setupChanged, 
        this, &MainWindow::onNetworkConfigChanged);

// Load dataset and configure
setup->setDataColumns(6);      // 6 columns in CSV
setup->setDataInputs(1);        // 1 input column
setup->setDataOutputs(5);       // 5 output columns

// Get configuration for training
auto neurons = setup->getNeuronCounts();     // e.g., [1, 16, 16, 16, 5]
auto activations = setup->getActivations();  // e.g., [0, 1, 1, 1, -3]
```

## Activation Mapping

The combo box indices map to `EActivation` enum values:

| Combo Index | Display Name | EActivation Value | Enum Name |
|-------------|--------------|-------------------|-----------|
| 0 | Linear | -3 | Linear |
| 1 | Sigmoid | 0 | Sigmoid |
| 2 | TanH | 1 | HyperbolicTangent |
| 3 | ArcTan | 2 | ArcusTangent |
| 4 | ReLU | 3 | ReLU |
| 5 | PReLU | 4 | PReLU |
| 6 | ELU | 5 | ELU |
| 7 | SoftPlus | 6 | SoftPlus |

## Implementation Details

### Layer Visibility Logic

```cpp
void updateVisibility()
{
    int visibleCount = layerSlider->value();
    
    // Input (0) and Output (9) always visible
    neuronSpins[0]->setVisible(true);
    neuronSpins[9]->setVisible(true);
    activationCombos[9]->setVisible(true);
    
    // Hidden layers (1-8) based on slider
    for (int i = 1; i < 9; ++i)
    {
        bool visible = (i <= visibleCount);
        neuronSpins[i]->setVisible(visible);
        activationCombos[i]->setVisible(visible);
    }
}
```

### Input/Output Constraint

When the user changes the input neuron count, the output count automatically adjusts to maintain `inputs + outputs = dataColumns`:

```cpp
void onInputChanged(int value)
{
    neuronSpins[0]->setMaximum(dataColumns - 1);
    neuronSpins[9]->setValue(dataColumns - value);
    emit setupChanged();
}
```

### Activation Lock Mechanism

When the lock button is toggled on, all visible hidden layers synchronize:

```cpp
void lockActivationsTo(int index)
{
    for (int i = 1; i < 9; ++i)
    {
        if (activationCombos[i]->isVisible())
        {
            activationCombos[i]->setCurrentIndex(index);
        }
    }
}
```

## Comparison with WinForms Version

### Similarities
✅ 10-layer configuration (input + 8 hidden + output)  
✅ Horizontal slider for layer count  
✅ Spin boxes for neuron counts  
✅ Combo boxes for activation functions  
✅ Lock button for activation synchronization  
✅ Automatic input/output constraint  
✅ Same default values and ranges  

### Differences
- **Icons**: Qt uses standard icons instead of custom lock/unlock images
- **Layout**: Qt uses layouts instead of absolute positioning
- **Font**: Qt uses default system font with slight size adjustment
- **Spacing**: Slightly different spacing due to Qt layout system

## Benefits

1. **Visual Feedback**: See the entire network topology at a glance
2. **Intuitive Control**: Slider makes it easy to add/remove hidden layers
3. **Constraint Enforcement**: Automatic input/output balancing prevents invalid configurations
4. **Activation Synchronization**: Lock button simplifies setting same activation for all hidden layers
5. **Compact Design**: Fits well in a dock widget without scrolling

## Future Enhancements

Potential improvements:
- Visual connection lines between layers
- Display neuron count labels above spin boxes
- Color-coded activation functions
- Preset topology buttons (e.g., "Deep", "Wide", "Pyramid")
- Export/import topology configurations
