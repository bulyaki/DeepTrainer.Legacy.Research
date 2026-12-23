#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>

#ifdef TEST_DYNAMIC_GRAPH
#include "Algorithms/Activation.h"
#include "Algorithms/AlgorithmFactory.h"
#include "Network/NeuralNetwork.h"
#include "Network/Layers/LayerCollection.h"
#include <cstdio>
using namespace DeepTrainer::DynamicGraph::Network;
#include "Matrix/Matrix.h"
using namespace DeepTrainer::DynamicGraph::Algorithms;
using DeepTrainer::DynamicGraph::Matrix::CMatrix;
#else
#include "Activation.h"
#include "Matrix.h"
#include "DeepTrainerBridge.h"
#include "NeuralNetwork.h"
#include "Checkpoint.h"
#include "NeuralNetworkParameters.h"
#include <sstream>
using namespace DeepTrainer::StaticGraph;
#endif

static void check(bool valid, const char* message)
{
    if (!valid) throw std::runtime_error(message);
}

static bool near(double a, double b)
{
    return std::abs(a - b) < 0.00001;
}

static void matrixTests()
{
    CMatrix a(2, 3), bounds(2, 2);
    for (unsigned i = 0; i < 3; ++i) {
        a.Set(0, i, 7);
        a.Set(1, i, static_cast<float>(2 * i + 1));
    }
    a.NormalizeRows(-1, 1, bounds);
    check(near(a.Get(0, 2), -1) && near(a.Get(1, 1), 0), "normalization");
    a.DeNormalizeRows(bounds);
    check(near(a.Get(0, 0), 7) && near(a.Get(1, 2), 5), "restore original units");
    a.Transpose();
    check(near(a.GetRow(2).Get(0, 1), 5) && near(a.GetColumn(1).Get(1, 0), 3), "transpose");
    CMatrix copied(a);
    check(copied.GetRows() == 3 && copied.GetColumns() == 2 && near(copied.Get(2, 1), 5), "transpose copy");
    a.Transpose();
    CMatrix b(3, 1);
    for (unsigned i = 0; i < 3; ++i) b.Set(i, 0, static_cast<float>(i + 1));
    auto result = a * b;
    check(near(result.Get(0, 0), 42) && near(result.Get(1, 0), 22), "rectangular product");

    SoftPlusActivation soft;
    check(near(soft.Forward(1000), 1000) && near(soft.Forward(0), std::log(2.0)), "softplus");
    ELUActivation elu;
    float x = -1;
    float y = elu.Forward(x);
    elu.Backward(x, y);
    check(near(y, 0.01 * std::expm1(-1.0)) && near(x, 0.01 / std::exp(1.0)), "ELU");
    PReLUActivation prelu;
    x = -2;
    y = prelu.Forward(x);
    prelu.Backward(x, y);
    check(near(y, -0.02) && near(x, 0.01), "PReLU");
}

#ifndef TEST_DYNAMIC_GRAPH
static void checkpointTest()
{
    CMatrix data(2, 2);
    data.Zero();
    CNeuralNetworkParameters params(data, {1, 2, 1}, {Linear, Sigmoid, Sigmoid});
    CNeuralNetwork network(params);
    network.Weight[1][0] = 1.25f;
    network.Bias[2][0] = -0.75f;
    std::ostringstream saved;
    Checkpoint::write(saved, network);
    network.Weight[1][0] = 3;
    network.Bias[2][0] = 4;
    auto bytes = saved.str();
    std::istringstream truncated(bytes.substr(0, bytes.size() - 1));
    bool failed = false;
    try { Checkpoint::read(truncated, network); }
    catch (const std::runtime_error&) { failed = true; }
    check(failed && network.Weight[1][0] == 3 && network.Bias[2][0] == 4, "partial checkpoint");
    std::istringstream complete(bytes);
    Checkpoint::read(complete, network);
    check(network.Weight[1][0] == 1.25f && network.Bias[2][0] == -0.75f, "checkpoint round trip");
}

static DTHandle create(const char* csv, int algorithm)
{
    const uint32_t layers[] = {1, 2, 1};
    const int activations[] = {DT_ACTIVATION_LINEAR, DT_ACTIVATION_SIGMOID, DT_ACTIVATION_SIGMOID};
    return dt_create(csv, layers, 3, activations, 0.1f, 0.9f, algorithm);
}

struct Result { double error; float weights[2]; };

static Result train(int algorithm)
{
    std::unique_ptr<void, decltype(&dt_destroy)> context(create("0,0\n1,1\n2,2", algorithm), dt_destroy);
    auto h = context.get();
    check(h && dt_get_sample_count(h) == 3, "training data");
    const float weights[] = {0.25f, 0.15f}, biases[] = {0, 0};
    dt_set_weight_matrix(h, 1, weights, 2, 1);
    dt_set_weight_matrix(h, 2, weights, 1, 2);
    dt_set_bias_vector(h, 1, biases, 2);
    dt_set_bias_vector(h, 2, biases, 1);
    uint32_t rows = 0, cols = 0;
    dt_get_weight_matrix(h, 2, nullptr, &rows, &cols);
    check(rows == 1 && cols == 2, "weight dimensions");
    Result result{};
    for (int i = 0; i < 3; ++i) {
        result.error = dt_learn(h);
        check(std::isfinite(result.error) && result.error > 0, "training error");
    }
    dt_get_weight_matrix(h, 2, result.weights, &rows, &cols);
    check(result.weights[0] != weights[0] && std::isfinite(result.weights[0]), "trained weights");
    float values[4] = {0, 0, 0, -1};
    uint32_t count = 3;
    dt_get_outputs(h, 0, values, &count);
    check(count == 3 && values[0] > 0 && values[2] > 0 && values[3] == -1, "output samples");
    float targets[3];
    dt_get_targets(h, 0, targets, &count);
    double squared = 0;
    for (unsigned i = 0; i < 3; ++i) squared += std::pow(values[i] - targets[i], 2);
    check(near(result.error, squared / 3), "error differs from displayed predictions");
    count = 1;
    dt_get_inputs(h, 0, values + 2, &count);
    check(count == 1 && near(values[2], 0.1) && values[3] == -1, "bounded sample reads");
    return result;
}
#endif

#ifdef TEST_DYNAMIC_GRAPH
static void dynamicTraining()
{
    CMatrix data(7, 2);
    for (unsigned i = 0; i < 7; ++i) {
        data.Set(i, 0, float(i));
        data.Set(i, 1, float(2 * i + 1));
    }
    CNeuralNetwork original(CNeuralNetworkParameters(data, {1, 2, 1},
        {Input, HyperbolicTangent, Linear}, {Backpropagation, BatchBackpropagation, BatchBackpropagation}));
    auto& hidden = (*original.Layers)[1];
    auto& output = (*original.Layers)[2];
    *hidden.Weight = 0.5f;
    *output.Weight = 0.25f;
    *output.Bias = 0.2f;
    (*original.NetworkInput)[0] = 0.6f;
    original.Forward();
    check(near((*original.Output)[0], 0.5 * std::tanh(0.15) + 0.2), "dynamic forward");
    double errors[5]{};
    for (auto type : {Backpropagation, BatchBackpropagation, DistributedBatchBackpropagation,
                      ResilientPropagation, DistributedResilientPropagation}) {
        auto trainer = AlgorithmFactory::Create(original, type);
        auto model = trainer->GetNeuralNetwork().lock();
        if (auto batch = dynamic_cast<CBatchBackpropagation*>(trainer.get())) batch->BatchSize = 7;
        const double first = trainer->Learn();
        for (int i = 0; i < 11; ++i) errors[type] = trainer->Learn();
        check(trainer->GetConnections() == 7 * 4 * 12, "connection count");
        check(errors[type] < first && model->Iteration == 12, "dynamic loss must fall");
        double mse = 0;
        for (unsigned i = 0; i < 7; ++i)
            mse += std::pow(model->OutputData->Get(0, i) - model->TargetData->Get(0, i), 2);
        check(near(mse / 7, errors[type]), "dynamic displayed error");
        check(!near((*(*model->Layers)[1].Weight)[0], 0.5), "hidden layer did not train");
        check(near((*hidden.Weight)[0], 0.5), "trainer mutated the original network");
    }
    check(near(errors[1], errors[2]) && near(errors[3], errors[4]), "parallel and serial updates differ");

    CNeuralNetwork net(original);
    net.TestSetRatio = 0.3;
    net.Initialize();
    check(net.TrainIndex.size() == 5 && net.TestIndex.size() == 2, "split counts");
    net.Learn();
    check(net.TestMeanSquareError > 0, "held-out samples were not evaluated");
    const auto before = (*net.Output)[0];
    const auto weight = (*(*net.Layers)[1].Weight)[0];
    const auto input = (*net.NetworkInput)[0];
    auto predict = [&] {
        (*net.NetworkInput)[0] = input;
        net.Forward();
        return (*net.Output)[0];
    };
    net.ResizeHiddenLayer(1, 4);
    check(near((*(*net.Layers)[1].Weight)[0], weight) && near(predict(), before), "growth changed prediction");
    net.InsertHiddenLayer(2, 4, Linear, ResilientPropagation);
    check(net.LayerCount == 4 && near(predict(), before), "identity insertion");
    check((*net.Layers)[2].Previous.lock() == net.Layers->Share(1), "broken predecessor");
    CNeuralNetwork edited(net);
    const auto next = edited.Learn();
    check(std::isfinite(next) && edited.Iteration == 2, "mixed optimizer epoch");
    check(!near((*(*edited.Layers)[2].Weight)[0], 1), "new layer did not learn");
    check(near(predict(), before), "edited clone modified original");
    net.RemoveHiddenLayer(2);
    net.ResizeHiddenLayer(1, 2);
    check(near(predict(), before), "remove and shrink");
    try { net.ResizeHiddenLayer(1, 0); check(false, "zero width accepted"); }
    catch (const std::invalid_argument&) {}
    try { net.RemoveHiddenLayer(2); check(false, "output removal accepted"); }
    catch (const std::out_of_range&) {}
    check(near(predict(), before), "failed edit modified the network");
    net.Save("dynamic-test.dtp");
    const double first = net.Learn();
    for (int i = 0; i < 10; ++i) net.Learn();
    check(net.MeanSquareError < first && net.Iteration == 12, "training after edit");
    net.Load("dynamic-test.dtp");
    std::remove("dynamic-test.dtp");
    check(near(predict(), before), "dynamic checkpoint restoration");
}
#endif

int main()
{
    try {
        matrixTests();
#ifdef TEST_DYNAMIC_GRAPH
        dynamicTraining();
#else
        checkpointTest();
        for (auto csv : {"0,0\n1", "1,no", "1,2,3", "1,2\n3,4,", "1,NaN", "2,3x"})
            check(!create(csv, DT_ALGO_RPROP), "malformed input");
        for (int i = DT_ALGO_BACKPROP; i <= DT_ALGO_DIST_BATCH_BACKPROP; ++i) train(i);
        auto serial = train(DT_ALGO_RPROP);
        auto parallel = train(DT_ALGO_DIST_RPROP);
        check(near(serial.error, parallel.error) && near(serial.weights[0], parallel.weights[0])
            && near(serial.weights[1], parallel.weights[1]), "parallel RProp differs from serial");
#endif
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
