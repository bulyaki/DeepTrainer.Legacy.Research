#pragma once

#include <QMainWindow>
class QTableView;
class QComboBox;
class DatasetModel;
class QProgressBar;
class QThread;
class TrainingWorker;
class QDockWidget;
class QWidget;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTextEdit;
class QDoubleSpinBox;
class QToolBar;

class MainWindow : public QMainWindow
{
	Q_OBJECT
public:
	explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;
private:
	void createMenus();
    void createToolbar();
    void createCentral();
    void startSample(const QString& csvPath, unsigned int inputs, unsigned int outputs);
private slots:
	void onOpenDataset();
	void onRunTraining();
    void onCancelTraining();
    void onWorkerProgress(int value);
    void onWorkerFinished();
    void onBrowseDataset();
    void onInitNetwork();
    void onFinalMSE(double value);
    void onSaveModel();
    void onLoadModel();
    // Sample data slots
    void onSamplePoly1500();
    void onSamplePoly15000();
    void onSampleSine();
    void onSampleSinXperX();
    void onSampleSpiral();
    void onSampleHotRolling7();
    void onSampleHotRolling21();
private:
    QString currentDatasetPath;
    QByteArray trainedModel;
    QByteArray pendingModel;
    QTableView* table;
    DatasetModel* model;
    QProgressBar* progressBar;
    QThread* workerThread;
    TrainingWorker* worker;
    // Controls dock
    QDockWidget* controlsDock;
    QWidget* controls;
    QLineEdit* datasetEdit;
    QPushButton* browseBtn;
    QSpinBox* inputSpin;
    QSpinBox* outputSpin;
    QLineEdit* layersEdit;
    QComboBox* algorithmBox;
    QPushButton* initBtn;
    QPushButton* startBtn;
    QPushButton* cancelBtn;
    QSpinBox* epochSpin;
    QDoubleSpinBox* targetMseSpin;
    QPushButton* saveBtn;
    QPushButton* loadBtn;
    // Log dock
    QDockWidget* logDock;
    QTextEdit* logView;
    // Toolbar
    QToolBar* toolbar;
};


