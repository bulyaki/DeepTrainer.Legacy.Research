#include "TrainingWorker.h"
#include "Backpropagation.h"
#include "NeuralNetworkParameters.h"
#include "ResilientPropagation.h"
#include "Checkpoint.h"
#include <sstream>
#include <QElapsedTimer>
#include <QThread>
#include <cmath>
#include <stdexcept>

TrainingWorker::TrainingWorker(QObject* parent) : QObject(parent) {}

void TrainingWorker::start()
{
    using namespace DeepTrainer::StaticGraph;
    try {
        if (datasetPath.isEmpty() || !inputCount || !outputCount || hiddenLayers.empty() || maxEpochs < 1)
            throw std::invalid_argument("Select a dataset and a valid network topology.");
        std::vector<uint> layers{inputCount};
        layers.insert(layers.end(), hiddenLayers.begin(), hiddenLayers.end());
        layers.push_back(outputCount);
        std::vector<EActivation> acts(layers.size(), Sigmoid);
        acts.front() = Input;
        acts.back() = Linear;
        if (!activations.empty()) {
            if (activations.size() != layers.size()) throw std::invalid_argument("Invalid activation count.");
            for (size_t i = 0; i < layers.size(); ++i) acts[i] = static_cast<EActivation>(activations[i]);
        }
        CNeuralNetworkParameters params(datasetPath.toStdString(), layers, acts);
        CNeuralNetwork network(params);
        if (!checkpoint.isEmpty()) {
            std::istringstream stream(checkpoint.toStdString());
            Checkpoint::read(stream, network);
        }

        QElapsedTimer timer;
        timer.start();
        auto train = [&](auto& trainer) {
            for (int epoch = 1; epoch <= maxEpochs; ++epoch) {
                if (QThread::currentThread()->isInterruptionRequested()) return;
                const double mse = trainer.Learn();
                if (!std::isfinite(mse)) throw std::runtime_error("Training error is not finite.");
                emit mseUpdated(mse);
                emit epochCompleted(epoch, mse, timer.elapsed() / 1000.0);
                emit progress(static_cast<int>(100LL * epoch / maxEpochs));
                if (epoch == maxEpochs || (targetMSE > 0 && mse <= targetMSE)) {
                    auto trained = trainer.GetNeuralNetwork().lock();
                    if (!trained) throw std::runtime_error("Training session expired.");
                    std::ostringstream stream;
                    Checkpoint::write(stream, *trained);
                    emit modelReady(QByteArray::fromStdString(stream.str()));
                    emit finalMSE(mse);
                    break;
                }
            }
        };
        if (algorithm == 0) {
            CBackpropagation trainer(network);
            train(trainer);
        } else {
            CResilientPropagation trainer(network);
            train(trainer);
        }
    } catch (const std::exception& failure) {
        emit error(QString::fromUtf8(failure.what()));
    }
    emit finished();
}
