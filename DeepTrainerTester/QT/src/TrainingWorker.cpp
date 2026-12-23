#include "TrainingWorker.h"
#include <QThread>
#include <QString>
#include <QElapsedTimer>
#include <vector>
#include "../../DeepTrainerLib/StaticGraph/NeuralNetworkParameters.h"
#include "../../DeepTrainerLib/StaticGraph/NeuralNetwork.h"
#include "../../DeepTrainerLib/StaticGraph/ResilientPropagation.h"
#include "../../DeepTrainerLib/StaticGraph/Backpropagation.h"

TrainingWorker::TrainingWorker(QObject* parent)
	: QObject(parent), cancelled(false)
{
}

void TrainingWorker::start()
{
	cancelled = false;
    if (!datasetPath.isEmpty())
    {
        using namespace DeepTrainer::StaticGraph;
        std::vector<uint> layers;
        if (inputCount == 0 || outputCount == 0)
        {
            emit error(QString("Invalid IO configuration: inputs=%1 outputs=%2").arg(inputCount).arg(outputCount));
            emit finished();
            return;
        }
        layers.push_back(inputCount);
        for (auto h : hiddenLayers) layers.push_back(h);
        layers.push_back(outputCount);
        
        // Build activation vector
        std::vector<EActivation> acts;
        if (activations.empty())
        {
            // Default: Sigmoid for all layers
            acts.resize(layers.size(), EActivation::Sigmoid);
            if (!acts.empty()) acts.front() = EActivation::Sigmoid;
            if (acts.size() >= 2) acts.back() = EActivation::Linear;
        }
        else
        {
            for (int a : activations)
            {
                acts.push_back(static_cast<EActivation>(a));
            }
        }
        
        CNeuralNetworkParameters params(datasetPath.toStdString(), layers, acts);
        CNeuralNetwork nn(params);
        if (!loadPath.isEmpty())
        {
            try { nn.Load(loadPath.toStdString()); } catch (...) {}
        }
        nn.Initialize();
        
        QElapsedTimer timer;
        timer.start();
        
        double lastMSE = 0.0;
        
        if (algorithm == 0) // Backpropagation
        {
            CBackpropagation algo(nn);
            for (int epoch = 0; epoch <= maxEpochs; ++epoch)
            {
                if (cancelled.load()) break;
                double mse = algo.Learn();
                lastMSE = mse;
                double elapsed = timer.elapsed() / 1000.0;
                emit mseUpdated(mse);
                emit epochCompleted(epoch, mse, elapsed);
                int pct = maxEpochs > 0 ? (epoch * 100) / maxEpochs : 0;
                emit progress(pct);
                if (targetMSE > 0.0 && mse <= targetMSE) break;
            }
        }
        else // Resilient Propagation (default)
        {
            CResilientPropagation algo(nn);
            for (int epoch = 0; epoch <= maxEpochs; ++epoch)
            {
                if (cancelled.load()) break;
                double mse = algo.Learn();
                lastMSE = mse;
                double elapsed = timer.elapsed() / 1000.0;
                emit mseUpdated(mse);
                emit epochCompleted(epoch, mse, elapsed);
                int pct = maxEpochs > 0 ? (epoch * 100) / maxEpochs : 0;
                emit progress(pct);
                if (targetMSE > 0.0 && mse <= targetMSE) break;
            }
        }
        
        emit finalMSE(lastMSE);
        if (!savePath.isEmpty())
        {
            try { nn.Save(savePath.toStdString()); } catch (...) {}
        }
    }
    else
    {
        for (int i = 0; i <= 100; ++i)
        {
            if (cancelled.load()) break;
            emit progress(i);
            QThread::msleep(30);
        }
    }
	emit finished();
}

void TrainingWorker::cancel()
{
	cancelled = true;
}


