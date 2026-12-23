#pragma once

#include <QWidget>
#include <QSpinBox>
#include <QComboBox>
#include <QSlider>
#include <QPushButton>
#include <vector>

class QGroupBox;
class QLabel;

class NetworkSetupWidget : public QWidget
{
    Q_OBJECT
public:
    explicit NetworkSetupWidget(QWidget* parent = nullptr);
    
    // Get network configuration
    std::vector<unsigned int> getNeuronCounts() const;
    std::vector<int> getActivations() const;
    
    // Set data columns (updates input/output constraints)
    void setDataColumns(unsigned int columns);
    void setDataInputs(unsigned int inputs);
    void setDataOutputs(unsigned int outputs);
    
signals:
    void setupChanged();
    
private slots:
    void onSliderChanged(int value);
    void onInputChanged(int value);
    void onOutputChanged(int value);
    void onLockToggled(bool checked);
    void onActivationChanged(int index);
    
private:
    void setupUI();
    void updateVisibility();
    void lockActivationsTo(int index);
    
    QGroupBox* groupBox;
    QSlider* layerSlider;
    QLabel* inputLabel;
    QLabel* outputLabel;
    QPushButton* lockButton;
    
    // 10 layers: input(0), hidden(1-8), output(9)
    std::vector<QSpinBox*> neuronSpins;
    std::vector<QComboBox*> activationCombos;
    
    unsigned int dataColumns = 2;
    bool activationsLocked = false;
};
