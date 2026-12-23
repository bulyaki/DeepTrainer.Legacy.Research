# DeepTrainer Tester (Qt)

A cross-platform neural network training test harness built with Qt and C++, ported from the original C# WinForms application.

## Features

### Core Functionality
- **Dataset Loading**: Load CSV datasets with automatic preview in table view
- **Network Configuration** (WinForms-style UI):
  - Visual network topology editor with horizontal slider (1-8 hidden layers)
  - Per-layer neuron count configuration via spin boxes
  - Per-layer activation function selection via combo boxes
  - Lock button to synchronize activation functions across hidden layers
  - Automatic input/output constraint based on dataset columns
  - Algorithm selection (Backpropagation or Resilient Propagation)
- **Training Controls**:
  - Maximum epochs
  - Target MSE for early stopping
  - Real-time progress tracking
  - Cancel training at any time
- **Model Persistence**: Save and load trained models
- **Sample Datasets**: Quick access to pre-configured sample datasets

### User Interface
- **Central Table View**: Preview loaded CSV datasets
- **Controls Dock** (left): 
  - Dataset selection with browse button
  - **Network Topology Widget** (matches WinForms layout):
    - Horizontal slider to adjust number of hidden layers (1-8)
    - 10 spin boxes for neuron counts (input + 8 hidden + output)
    - 10 combo boxes for activation functions per layer
    - Lock button to synchronize hidden layer activations
  - Algorithm selection dropdown
  - Training parameters (epochs, target MSE)
  - Control buttons (Init, Start, Cancel, Save, Load)
- **Log Dock** (bottom): Real-time training log with MSE updates
- **Status Bar**: Live display of:
  - Training progress bar
  - Current epoch
  - Current MSE
  - Elapsed time
- **Menu Bar**: File operations, training controls, sample data, and help
- **Toolbar**: Quick access to sample datasets

## Activation Functions

The application supports the following activation functions from DeepTrainerLib:

| Index | Name | Description |
|-------|------|-------------|
| -3 | Linear | Linear activation (typically for output layer) |
| 0 | Sigmoid | Sigmoid function (default) |
| 1 | TanH | Hyperbolic tangent |
| 2 | ArcTan | Arcus tangent |
| 3 | ReLU | Rectified Linear Unit |
| 4 | PReLU | Parametric ReLU |
| 5 | ELU | Exponential Linear Unit |
| 6 | SoftPlus | Smooth approximation of ReLU |

### Usage in Network Topology Widget
Select activation functions from dropdown combo boxes for each layer:
- **Input layer**: Activation combo is hidden (automatically Sigmoid)
- **Hidden layers**: Select from dropdown (Linear, Sigmoid, TanH, ArcTan, ReLU, PReLU, ELU, SoftPlus)
- **Output layer**: Select from dropdown (typically Linear for regression)

**Lock Button**: Click the lock button to synchronize all visible hidden layers to the same activation function. When locked, changing any hidden layer's activation will update all others.

## Training Algorithms

### 1. Backpropagation
Classic gradient descent with backpropagation. Good for general-purpose training.

### 2. Resilient Propagation (RProp) - Default
Advanced algorithm that adapts learning rates per weight. Often converges faster than standard backpropagation.

## Building

### Prerequisites
- CMake 3.10+
- C++17 compatible compiler
- Qt6 (or Qt5) with Widgets module
- DeepTrainerLib (StaticGraph)

### Build Instructions

```bash
cd /path/to/DeepTrainerPrivate
mkdir -p build && cd build
cmake .. -DBUILD_QT_TESTER=ON
cmake --build . --target DeepTrainerTesterQT -j8
```

### macOS Apple Silicon
Qt6 is automatically selected on Apple Silicon to avoid deprecated framework issues.

### Running
```bash
# From build directory
./DeepTrainerTester/QT/DeepTrainerTesterQT.app/Contents/MacOS/DeepTrainerTesterQT

# Or open the app bundle
open ./DeepTrainerTester/QT/DeepTrainerTesterQT.app
```

## Usage Guide

### Basic Workflow

1. **Load Dataset**
   - Click "Browse" or use File → Open Dataset
   - Select a CSV file (no headers, comma-separated)
   - Preview appears in the central table

2. **Configure Network**
   - Click "Init" to auto-configure inputs/outputs based on CSV columns
   - Use the horizontal slider to set number of hidden layers (1-8)
   - Adjust neuron counts for each layer using spin boxes
   - Select activation functions from dropdown combos for each layer
   - Optionally click lock button to synchronize hidden layer activations
   - Choose Algorithm (Backpropagation or Resilient Propagation)

3. **Set Training Parameters**
   - Epochs: Maximum number of training iterations
   - Target MSE: Stop early if MSE reaches this threshold (0 = no early stop)

4. **Train**
   - Click "Start" or Run → Run Training
   - Monitor progress in status bar and log
   - Cancel anytime with "Cancel" button

5. **Save Model** (optional)
   - Click "Save" to export trained model
   - Load later with "Load" button

### Sample Datasets

Quick-start with pre-configured datasets via Sample Data menu or toolbar:
- **Poly 1500x6**: Polynomial regression (1500 rows, 6 columns)
- **Poly 15000x6**: Large polynomial dataset (15000 rows)
- **Sine 3600x2**: Sine wave approximation
- **Sin(x)/x 3600x2**: Sinc function
- **Spiral 2200x2**: Spiral classification
- **HotRoll 7**: Hot rolling process (4 inputs, 3 outputs)
- **HotRoll 21**: Complex hot rolling (7 inputs, 14 outputs)

## Architecture

### Components

- **MainWindow**: Main application window with UI orchestration
- **NetworkSetupWidget**: Custom widget matching WinForms topology editor
  - 10-layer configuration (input + 8 hidden + output)
  - Horizontal slider for layer visibility control
  - Spin boxes for neuron counts
  - Combo boxes for activation functions
  - Lock button for activation synchronization
- **DatasetModel**: QAbstractTableModel for CSV data display
- **TrainingWorker**: QObject running training in a separate QThread
- **DeepTrainerLib.StaticGraph**: Core neural network library (C++)

### Threading Model

Training runs in a dedicated worker thread to keep the UI responsive:
- Main thread: UI updates, user interactions
- Worker thread: Neural network training (Learn() calls)
- Communication: Qt signals/slots with queued connections

## Debugging

### VS Code / LLDB
A debug configuration is provided in `.vscode/launch.json`:

```json
{
    "name": "Debug DeepTrainerTesterQT (LLDB)",
    "type": "cppdbg",
    "request": "launch",
    "program": "${workspaceFolder}/build/DeepTrainerTester/QT/DeepTrainerTesterQT.app/Contents/MacOS/DeepTrainerTesterQT",
    ...
}
```

## Differences from WinForms Version

### Implemented
✅ Dataset loading and preview  
✅ Network topology configuration  
✅ Activation function selection  
✅ Algorithm selection (Backprop, RProp)  
✅ Training with progress tracking  
✅ Real-time MSE display  
✅ Model save/load  
✅ Sample datasets  
✅ Cancel training  
✅ Elapsed time tracking  

### Not Yet Implemented
❌ Visualization windows (error charts, regression plots, comparison graphs)  
❌ Distributed training algorithms  
❌ Batch backpropagation  
❌ Advanced settings (momentum, learning rate, regularization)  
❌ Hardware info display  
❌ Theme customization  

## License

Copyright © 2019-2025 Peter Bulyaki

## Contributing

This is a port of the original C# WinForms application. Additional features from the WinForms version can be ported as needed.

## Troubleshooting

### "Sample file not found"
Sample CSV files should be located in `DeepTrainerTester/WinForms/DataFiles/`. The application searches multiple relative paths from the executable location.

### Training not starting
- Verify CSV columns match inputs + outputs
- Check that dataset is loaded (preview visible)
- Ensure epochs > 0

### UI freezes
Training runs in a separate thread, so the UI should remain responsive. If freezing occurs, it may indicate a Qt event loop issue.

### Build errors on macOS
Ensure Qt6 is installed via Homebrew:
```bash
brew install qt@6
```

## Future Enhancements

Potential additions from the WinForms version:
- OxyPlot-style visualization for error history, regression, and comparison
- Distributed training support
- Batch training modes
- Advanced hyperparameter controls
- Real-time network visualization
- Export training history to CSV
