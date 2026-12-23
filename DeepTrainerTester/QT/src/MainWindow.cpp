#include "MainWindow.h"
#include <QMenuBar>
#include <QAction>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDoubleSpinBox>
#include <QStatusBar>
#include <QMessageBox>
#include <QTableView>
#include <QProgressBar>
#include <QThread>
#include <QDockWidget>
#include <QWidget>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QTimer>
#include <QToolBar>
#include <QDir>
#include <QCoreApplication>
#include <QFileInfo>
#include "DatasetModel.h"
#include "TrainingWorker.h"

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent), workerThread(nullptr), worker(nullptr)
{
	setWindowTitle("DeepTrainer Tester (Qt)");
	resize(1000, 700);
	createMenus();
    createToolbar();
	createCentral();
}

void MainWindow::createMenus()
{
	auto fileMenu = menuBar()->addMenu("&File");
	auto openAct = new QAction("Open Dataset...", this);
	connect(openAct, &QAction::triggered, this, &MainWindow::onOpenDataset);
	fileMenu->addAction(openAct);

    auto runMenu = menuBar()->addMenu("&Run");
    auto trainAct = new QAction("Run Training", this);
    connect(trainAct, &QAction::triggered, this, &MainWindow::onRunTraining);
    runMenu->addAction(trainAct);
    auto cancelAct = new QAction("Cancel Training", this);
    connect(cancelAct, &QAction::triggered, this, &MainWindow::onCancelTraining);
    runMenu->addAction(cancelAct);

    // Sample Data menu
    auto sampleMenu = menuBar()->addMenu("&Sample Data");
    auto poly1500Act = new QAction("Polynomials 1500x6", this);
    connect(poly1500Act, &QAction::triggered, this, &MainWindow::onSamplePoly1500);
    sampleMenu->addAction(poly1500Act);
    auto poly15000Act = new QAction("Polynomials 15000x6", this);
    connect(poly15000Act, &QAction::triggered, this, &MainWindow::onSamplePoly15000);
    sampleMenu->addAction(poly15000Act);
    auto sineAct = new QAction("Sine 3600x2", this);
    connect(sineAct, &QAction::triggered, this, &MainWindow::onSampleSine);
    sampleMenu->addAction(sineAct);
    auto sinXperXAct = new QAction("Sin(x)/x 3600x2", this);
    connect(sinXperXAct, &QAction::triggered, this, &MainWindow::onSampleSinXperX);
    sampleMenu->addAction(sinXperXAct);
    auto spiralAct = new QAction("Spiral 2200x2", this);
    connect(spiralAct, &QAction::triggered, this, &MainWindow::onSampleSpiral);
    sampleMenu->addAction(spiralAct);
    auto hotRolling7Act = new QAction("Hot Rolling 30282x7", this);
    connect(hotRolling7Act, &QAction::triggered, this, &MainWindow::onSampleHotRolling7);
    sampleMenu->addAction(hotRolling7Act);
    auto hotRolling21Act = new QAction("Hot Rolling 30282x21", this);
    connect(hotRolling21Act, &QAction::triggered, this, &MainWindow::onSampleHotRolling21);
    sampleMenu->addAction(hotRolling21Act);

    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setTextVisible(true);
    statusBar()->addPermanentWidget(progressBar, 1);
    statusBar()->showMessage("Ready");

    // Controls dock
    controlsDock = new QDockWidget("Controls", this);
    controls = new QWidget(controlsDock);
    auto form = new QFormLayout(controls);
    datasetEdit = new QLineEdit(controls);
    browseBtn = new QPushButton("Browse", controls);
    auto datasetRow = new QWidget(controls);
    auto datasetLayout = new QHBoxLayout(datasetRow);
    datasetLayout->setContentsMargins(0,0,0,0);
    datasetLayout->addWidget(datasetEdit);
    datasetLayout->addWidget(browseBtn);
    form->addRow("Dataset", datasetRow);
    inputSpin = new QSpinBox(controls);
    inputSpin->setRange(1, 100000);
    outputSpin = new QSpinBox(controls);
    outputSpin->setRange(1, 100000);
    form->addRow("Inputs", inputSpin);
    form->addRow("Outputs", outputSpin);
    layersEdit = new QLineEdit(controls);
    layersEdit->setPlaceholderText("e.g. 64,64");
    form->addRow("Hidden Layers", layersEdit);
    epochSpin = new QSpinBox(controls);
    epochSpin->setRange(1, 1000000);
    epochSpin->setValue(100);
    form->addRow("Epochs", epochSpin);
    targetMseSpin = new QDoubleSpinBox(controls);
    targetMseSpin->setDecimals(8);
    targetMseSpin->setRange(0.0, 1e6);
    targetMseSpin->setValue(0.0);
    form->addRow("Target MSE", targetMseSpin);
    auto buttonsRow = new QWidget(controls);
    auto buttonsLayout = new QHBoxLayout(buttonsRow);
    buttonsLayout->setContentsMargins(0,0,0,0);
    initBtn = new QPushButton("Init", controls);
    startBtn = new QPushButton("Start", controls);
    cancelBtn = new QPushButton("Cancel", controls);
    saveBtn = new QPushButton("Save", controls);
    loadBtn = new QPushButton("Load", controls);
    buttonsLayout->addWidget(initBtn);
    buttonsLayout->addWidget(startBtn);
    buttonsLayout->addWidget(cancelBtn);
    buttonsLayout->addWidget(saveBtn);
    buttonsLayout->addWidget(loadBtn);
    form->addRow(buttonsRow);
    controls->setLayout(form);
    controlsDock->setWidget(controls);
    addDockWidget(Qt::LeftDockWidgetArea, controlsDock);

    // Log dock
    logDock = new QDockWidget("Log", this);
    logView = new QTextEdit(logDock);
    logView->setReadOnly(true);
    logDock->setWidget(logView);
    addDockWidget(Qt::BottomDockWidgetArea, logDock);

    // Wire controls
    connect(browseBtn, &QPushButton::clicked, this, [this]() { this->onBrowseDataset(); });
    connect(initBtn, &QPushButton::clicked, this, &MainWindow::onInitNetwork);
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::onRunTraining);
    connect(cancelBtn, &QPushButton::clicked, this, &MainWindow::onCancelTraining);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveModel);
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadModel);
}

void MainWindow::createToolbar()
{
    toolbar = addToolBar("Samples");
    
    // Sample data buttons
    auto poly1500Btn = toolbar->addAction("Poly 1500x6");
    connect(poly1500Btn, &QAction::triggered, this, &MainWindow::onSamplePoly1500);
    
    auto poly15000Btn = toolbar->addAction("Poly 15000x6");
    connect(poly15000Btn, &QAction::triggered, this, &MainWindow::onSamplePoly15000);
    
    auto sineBtn = toolbar->addAction("Sine 3600x2");
    connect(sineBtn, &QAction::triggered, this, &MainWindow::onSampleSine);
    
    auto sinXperXBtn = toolbar->addAction("Sin(x)/x 3600x2");
    connect(sinXperXBtn, &QAction::triggered, this, &MainWindow::onSampleSinXperX);
    
    auto spiralBtn = toolbar->addAction("Spiral 2200x2");
    connect(spiralBtn, &QAction::triggered, this, &MainWindow::onSampleSpiral);
    
    auto hotRolling7Btn = toolbar->addAction("HotRoll 7");
    connect(hotRolling7Btn, &QAction::triggered, this, &MainWindow::onSampleHotRolling7);
    
    auto hotRolling21Btn = toolbar->addAction("HotRoll 21");
    connect(hotRolling21Btn, &QAction::triggered, this, &MainWindow::onSampleHotRolling21);
}

void MainWindow::createCentral()
{
	model = new DatasetModel(this);
	table = new QTableView(this);
	table->setModel(model);
	setCentralWidget(table);
}

void MainWindow::onOpenDataset()
{
	QFileDialog dialog(this, "Open CSV");
	dialog.setOption(QFileDialog::DontUseNativeDialog, true);
	dialog.setWindowModality(Qt::ApplicationModal);
	dialog.setFileMode(QFileDialog::ExistingFile);
	dialog.setNameFilters(QStringList() << "CSV Files (*.csv)" << "All Files (*)");
	dialog.setDirectory(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
	dialog.raise();
	dialog.activateWindow();
	if (dialog.exec() == QDialog::Accepted)
	{
        const QString file = dialog.selectedFiles().isEmpty() ? QString() : dialog.selectedFiles().first();
        if (!file.isEmpty())
        {
            currentDatasetPath = file;
            if (datasetEdit) datasetEdit->setText(currentDatasetPath);
            if (model->loadCsv(file))
            {
                statusBar()->showMessage(QString("Loaded: %1 (%2x%3)").arg(file).arg(model->rowCount()).arg(model->columnCount()));
            }
            else
            {
                QMessageBox::warning(this, "Open", "Failed to load CSV");
            }
        }
	}
}

void MainWindow::onBrowseDataset()
{
    onOpenDataset();
    if (!currentDatasetPath.isEmpty())
        datasetEdit->setText(currentDatasetPath);
}

void MainWindow::onInitNetwork()
{
    if (currentDatasetPath.isEmpty())
    {
        QMessageBox::warning(this, "Init", "Please select a dataset first.");
        return;
    }
    // For now, just reflect inputs/outputs from the model columns
    if (model->columnCount() > 1)
    {
        inputSpin->setValue(model->columnCount() - 1);
        outputSpin->setValue(1);
    }
    statusBar()->showMessage("Network params initialized");
}
void MainWindow::onRunTraining()
{
    if (workerThread) return;
    workerThread = new QThread(this);
    worker = new TrainingWorker();
    if (!currentDatasetPath.isEmpty())
        worker->setDatasetPath(currentDatasetPath);
    // Parse topology
    unsigned int inputs = static_cast<unsigned int>(inputSpin->value());
    unsigned int outputs = static_cast<unsigned int>(outputSpin->value());
    // Validate CSV columns against inputs+outputs
    int cols = model->columnCount();
    if (cols > 0 && static_cast<int>(inputs + outputs) != cols)
    {
        QMessageBox::warning(this, "Training", QString("CSV columns (%1) do not match inputs+outputs (%2)").arg(cols).arg(inputs + outputs));
        return;
    }
    std::vector<unsigned int> hidden;
    for (const auto &part : layersEdit->text().split(',', Qt::SkipEmptyParts))
    {
        bool ok = false;
        int v = part.trimmed().toInt(&ok);
        if (ok && v > 0) hidden.push_back(static_cast<unsigned int>(v));
    }
    worker->setTopology(inputs, outputs, hidden);
    worker->setMaxEpochs(epochSpin->value());
    worker->setTargetMSE(targetMseSpin->value());
    worker->moveToThread(workerThread);
    connect(workerThread, &QThread::started, worker, &TrainingWorker::start);
    connect(worker, &TrainingWorker::progress, this, &MainWindow::onWorkerProgress);
    connect(worker, &TrainingWorker::mseUpdated, this, [this](double mse){
        logView->append(QString("MSE: %1").arg(mse, 0, 'g', 8));
    });
    connect(worker, &TrainingWorker::error, this, [this](const QString& msg){
        QMessageBox::warning(this, "Training", msg);
        logView->append(QString("Error: %1").arg(msg));
    });
    connect(worker, &TrainingWorker::finished, this, &MainWindow::onWorkerFinished);
    connect(worker, &TrainingWorker::finished, workerThread, &QThread::quit);
    connect(workerThread, &QThread::finished, workerThread, &QObject::deleteLater);
    connect(workerThread, &QThread::finished, worker, &QObject::deleteLater);
    connect(worker, &TrainingWorker::finalMSE, this, &MainWindow::onFinalMSE);
    statusBar()->showMessage("Training...");
    progressBar->setValue(0);
    workerThread->start();
}

void MainWindow::onCancelTraining()
{
    if (worker)
    {
        QMetaObject::invokeMethod(worker, "cancel", Qt::QueuedConnection);
    }
}

void MainWindow::onWorkerProgress(int value)
{
    progressBar->setValue(value);
}

void MainWindow::onWorkerFinished()
{
    statusBar()->showMessage("Ready");
    workerThread = nullptr;
    worker = nullptr;
}

void MainWindow::onFinalMSE(double value)
{
    logView->append(QString("Final MSE: %1").arg(value, 0, 'g', 10));
}

void MainWindow::onSaveModel()
{
	QFileDialog dialog(this, "Save Model");
	dialog.setOption(QFileDialog::DontUseNativeDialog, true);
	dialog.setWindowModality(Qt::ApplicationModal);
	dialog.setAcceptMode(QFileDialog::AcceptSave);
	dialog.setNameFilters(QStringList() << "Model Files (*.csv)" << "All Files (*)");
	dialog.raise();
	dialog.activateWindow();
	if (dialog.exec() == QDialog::Accepted)
	{
        const QString path = dialog.selectedFiles().isEmpty() ? QString() : dialog.selectedFiles().first();
        if (path.isEmpty()) return;
        if (worker) worker->setSavePath(path);
	}
}

void MainWindow::onLoadModel()
{
	QFileDialog dialog(this, tr("Load  Model"));
	dialog.setWindowModality(Qt::ApplicationModal);
	dialog.setFileMode(QFileDialog::ExistingFile);
	dialog.setNameFilters(QStringList() << tr("Model Files (*.csv)") << tr("All Files (*)"));
	dialog.raise();
	dialog.activateWindow();
	if (dialog.exec() == QDialog::Accepted)
	{
        const QString path = dialog.selectedFiles().isEmpty() ? QString() : dialog.selectedFiles().first();
        if (path.isEmpty()) return;
        if (worker) worker->setLoadPath(path);
	}
}

void MainWindow::startSample(const QString& csvPath, unsigned int inputs, unsigned int outputs)
{
    // Cancel any running training
    if (workerThread)
    {
        onCancelTraining();
        // Wait a bit for the thread to finish
        QTimer::singleShot(200, this, [this, csvPath, inputs, outputs]() {
            startSample(csvPath, inputs, outputs);
        });
        return;
    }

    // Check if file exists
    QFileInfo fileInfo(csvPath);
    if (!fileInfo.exists())
    {
        QMessageBox::warning(this, "Sample Data", QString("Sample file not found: %1").arg(csvPath));
        return;
    }

    // Load the CSV
    currentDatasetPath = csvPath;
    if (datasetEdit) datasetEdit->setText(currentDatasetPath);
    
    if (model->loadCsv(csvPath))
    {
        statusBar()->showMessage(QString("Loaded: %1 (%2x%3)").arg(csvPath).arg(model->rowCount()).arg(model->columnCount()));
        logView->append(QString("Sample loaded: %1").arg(fileInfo.fileName()));
    }
    else
    {
        QMessageBox::warning(this, "Sample Data", "Failed to load sample CSV");
        return;
    }

    // Set the parameters
    inputSpin->setValue(inputs);
    outputSpin->setValue(outputs);
    
    // Auto-start training
    onRunTraining();
}

// Sample data handlers
void MainWindow::onSamplePoly1500()
{
    QString basePath = QCoreApplication::applicationDirPath();
    // Try multiple possible locations
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_1500_rows.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_1500_rows.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_1500_rows.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_1500_rows.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 1, 5);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file sqr_sqrt_1500_rows.csv not found");
}

void MainWindow::onSamplePoly15000()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_15000_rows.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_15000_rows.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_15000_rows.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/sqr_sqrt_15000_rows.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 1, 5);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file sqr_sqrt_15000_rows.csv not found");
}

void MainWindow::onSampleSine()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/sin.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/sin.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/sin.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/sin.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 1, 1);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file sin.csv not found");
}

void MainWindow::onSampleSinXperX()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/SINX_per_X.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/SINX_per_X.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/SINX_per_X.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/SINX_per_X.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 1, 1);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file SINX_per_X.csv not found");
}

void MainWindow::onSampleSpiral()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/Spiral.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/Spiral.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/Spiral.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/Spiral.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 1, 1);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file Spiral.csv not found");
}

void MainWindow::onSampleHotRolling7()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/I5.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/I5.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/I5.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/I5.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 4, 3);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file I5.csv not found");
}

void MainWindow::onSampleHotRolling21()
{
    QString basePath = QCoreApplication::applicationDirPath();
    QStringList possiblePaths;
    possiblePaths << basePath + "/../../../DeepTrainerTester/WinForms/DataFiles/F5.csv";
    possiblePaths << basePath + "/../../DeepTrainerTester/WinForms/DataFiles/F5.csv";
    possiblePaths << basePath + "/../DeepTrainerTester/WinForms/DataFiles/F5.csv";
    possiblePaths << "/Volumes/External HD/Work/DeepTrainerPrivate/DeepTrainerTester/WinForms/DataFiles/F5.csv";
    
    for (const QString& path : possiblePaths)
    {
        QFileInfo info(path);
        if (info.exists())
        {
            startSample(info.absoluteFilePath(), 7, 14);
            return;
        }
    }
    
    QMessageBox::warning(this, "Sample Data", "Sample file F5.csv not found");
}



