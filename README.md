# DeepTrainer Legacy Research

DeepTrainer explores feed-forward neural networks, matrix operations and parallel training. The static graph library powers the desktop experiments. It supports online, batch and distributed batch backpropagation, plus serial and distributed resilient propagation (RProp). The distributed algorithms split a batch between CPU threads on one computer.

The original dynamic graph experiment explored changing the layer structure. The current C++ library extends that work with training, checkpoint loading and changes to hidden layers between epochs. The desktop applications still use the static graph.

## Build the C++ libraries

Use CMake 3.16 or later with a C++17 compiler. Run these commands from the repository root.

```sh
cmake -S . -B out/native -DCMAKE_BUILD_TYPE=Debug
cmake --build out/native --config Debug
cd out/native
ctest -C Debug --output-on-failure
```

The tests exercise rectangular matrix operations, transposes, constant inputs and activation derivatives. Both graph tests run all five training algorithms. The dynamic tests also check hidden-layer gradients, held-out samples, predictions after edits, serial and parallel agreement, and continued learning after a topology change.

## Change a network between epochs

Link against `DeepTrainerLib.DynamicGraph`. Data rows contain inputs followed by targets. Supply one width, activation and algorithm per layer, including the input layer. The first algorithm entry is unused.

```cpp
#include "Network/NeuralNetwork.h"

using namespace DeepTrainer::DynamicGraph::Network;
using namespace DeepTrainer::DynamicGraph::Algorithms;

void experiment(const DeepTrainer::DynamicGraph::Matrix::CMatrix& data)
{
    CNeuralNetworkParameters parameters(data, {1, 4, 1},
        {Input, HyperbolicTangent, Linear},
        {Backpropagation, BatchBackpropagation, BatchBackpropagation});
    CNeuralNetwork network(parameters);
    network.Learn();
    network.ResizeHiddenLayer(1, 8);
    network.InsertHiddenLayer(2, 8, Linear, ResilientPropagation);
    network.Learn();
    network.RemoveHiddenLayer(2);
    network.Learn();
}
```

Layer indices start at zero. Insertion places a new layer before the given index. The input and output widths are fixed. Growing a layer preserves the current prediction by zeroing the outgoing weights of new neurons. A square linear layer starts as an identity. Shrinking a layer discards the removed neurons. Removing a trained layer can change predictions. Edits preserve overlapping weights and biases, reset optimizer history for affected connections and retain the epoch count. Reacquire layer references after each edit.

`Learn()` trains one epoch using each layer’s configured algorithm and returns mean squared error after the update. Parallel batch layers cannot be combined with online updates in the same epoch. For a single optimizer across all layers, use `AlgorithmFactory::Create` and edit the trainer’s working copy through `GetNeuralNetwork().lock()`. Set `TestSetRatio` and call `Initialize()` before training to reserve a deterministic fraction of the rows. Normalization uses the training partition only.

## Try an experiment

- [Qt tester](DeepTrainerTester/QT/README.md) — Open a bundled dataset, select the hidden layer sizes and follow training error by epoch.
- **macOS** — With macOS 14 or later and Swift 5.9 or later, run `bash DeepTrainerTester/MacOS/build.sh --debug` from the repository root. The script prints the application path. Set `DEEPTRAINER_BUILD_DIR` to keep build products in another directory.
- **Windows** — Open `DeepTrainer.sln` in Visual Studio 2022 with C++ desktop development, C++/CLI support for v143, the Windows SDK and the .NET Framework 4.8 targeting pack. Restore NuGet packages and build the WPF or WinForms startup project in Debug x64. The two projects have the same display name and different solution folders.
- **CUDA** — The separate Windows `DeepTrainerCUDA` project builds the static graph with GPU matrix multiplication. The default toolkit version is 12.8. The matching CUDA runtime DLL must be available on the executable search path. CPU builds do not require the toolkit.

Use numeric data without a header. Each row contains the inputs followed by the targets. Use commas between fields with a decimal point, or semicolons between fields with a decimal point or decimal comma. All rows must have the same width and finite values. For example, `sqr_sqrt_1500_rows.csv` has one input and five targets.

Mean squared error is calculated from the normalized predictions and targets across all output values and samples. Older revisions reported a gradient-based quantity, so the historical error curves use a different scale.

## Saved weights

Keep the original dataset with each experiment. Windows XNNS files refer to a data file. The macOS tester uses its own XML layout with the same filename extension. Qt and both native graph libraries share a binary `.dtp` format for weights and biases. Treat the three formats as application-specific. Loading weights starts a new optimizer history.

## Service projects

The OWIN development service listens on `http://127.0.0.1:8080/` by default. The address can be set through `DEEPTRAINER_URL`. Each authenticated account has one in-memory network, which expires after an hour of inactivity. Export the state before stopping the service. The current limits are one million weights per network and 1,000 iterations per request.

The Windows container recipe uses the x64 Release output of the service. The historical Azure worker requires the Cloud Services SDK and a reference to Microsoft.WindowsAzure.ServiceRuntime 2.7. The example configuration omits remote administration and storage credentials. The HTTP endpoint is for isolated testing. Keep it off public networks. Neither deployment is part of the desktop build.

## Research notes

- [c11 dll library for the matrix rprop algorithm](https://bulyaki.com/2018/04/02/c11-dll-library-for-the-matrix-rprop-algorithm/)
- [old demo for the rprop algorithm using matrices](https://bulyaki.com/2018/04/01/old-demo-for-the-rprop-algorithm-using-matrices/)
- [the matrix form of the rprop algorithm](https://bulyaki.com/2013/04/14/the-matrix-form-of-the-rprop-algorithm/)
- [the matrix form of the backpropagation algorithm](https://bulyaki.com/2013/04/14/the-matrix-form-of-the-backpropagation-algorithm/)

## License

See [LICENSE](LICENSE) for the GNU General Public License, version 3.

### Original third-party license links

- [DevZest.WpfDocking](https://opensource.org/licenses/mit-license.php)
- [Extended.Wpf.Toolkit](https://github.com/xceedsoftware/wpftoolkit/blob/master/license.md)
- [OxyPlot.Core](https://raw.githubusercontent.com/oxyplot/oxyplot/master/LICENSE)
- [OxyPlot.Wpf](https://raw.githubusercontent.com/oxyplot/oxyplot/master/LICENSE)
- [DockPanelSuite](http://www.opensource.org/licenses/mit-license.php)
- [OxyPlot.WindowsForms](https://raw.githubusercontent.com/oxyplot/oxyplot/master/LICENSE)
