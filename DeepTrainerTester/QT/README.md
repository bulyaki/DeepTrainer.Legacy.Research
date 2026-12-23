# DeepTrainer Qt tester

Build from the repository root with CMake, C++17 and Qt Widgets. Use Qt 6 on Apple Silicon. Set `CMAKE_PREFIX_PATH` to your Qt installation if CMake cannot locate it.

```sh
cmake -S . -B out/qt -DBUILD_QT_TESTER=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build out/qt --config Debug --target DeepTrainerSamples
```

Open `DeepTrainerTesterQT` in the build tree under `DeepTrainerTester/QT`. The samples target places seven CSV files next to the executable. It removes the spreadsheet padding from the packaged Spiral and I5 examples. The original files stay in `DeepTrainerTester/WinForms/DataFiles`.

## Run the first experiment

1. Leave the default hidden layer at 16 neurons and select resilient propagation.
2. Select the sine example under **Sample Data**. Training starts with one input and one target. The log reports the mean squared error after each epoch.
3. Select **Cancel** to stop after the current epoch. For an automatic stop, set a positive target error before starting. A target of zero leaves only the epoch limit.
4. After a completed run, choose **Save** to write a `.dtp` checkpoint containing the trained weights and biases.
5. Choose **Load** before the next run. Select the same dataset and layer sizes, then choose **Start**. The trainer validates the checkpoint against those sizes.

For a custom dataset, choose **Browse**. **Init** assigns the last column as the target. Adjust the input and output counts if the data has several targets. Enter hidden layer sizes as comma-separated positive integers, such as `16,8`. The hidden layers use sigmoid activation and the output layer is linear.
