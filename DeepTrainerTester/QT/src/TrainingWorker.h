#pragma once

#include <QObject>
#include <atomic>
#include <vector>
#include <QString>

class TrainingWorker : public QObject
{
	Q_OBJECT
public:
	explicit TrainingWorker(QObject* parent = nullptr);
    void setDatasetPath(const QString& path) { datasetPath = path; }
    void setTopology(unsigned int inputs, unsigned int outputs, const std::vector<unsigned int>& hidden) { inputCount = inputs; outputCount = outputs; hiddenLayers = hidden; }
    void setActivations(const std::vector<int>& acts) { activations = acts; }
    void setMaxEpochs(int epochs) { maxEpochs = epochs; }
    void setTargetMSE(double mse) { targetMSE = mse; }
    void setSavePath(const QString& path) { savePath = path; }
    void setLoadPath(const QString& path) { loadPath = path; }
    void setAlgorithm(int algo) { algorithm = algo; }
public slots:
	void start();
	void cancel();
signals:
	void progress(int value);
	void finished();
    void mseUpdated(double value);
    void error(QString message);
    void finalMSE(double value);
    void epochCompleted(int epoch, double mse, double elapsed);
private:
	std::atomic<bool> cancelled;
    QString datasetPath;
    unsigned int inputCount = 0;
    unsigned int outputCount = 0;
    std::vector<unsigned int> hiddenLayers;
    std::vector<int> activations;
    int maxEpochs = 100;
    double targetMSE = 0.0; // 0 means no early stop by MSE
    QString savePath;
    QString loadPath;
    int algorithm = 1; // 0=Backprop, 1=RProp (default)
};


