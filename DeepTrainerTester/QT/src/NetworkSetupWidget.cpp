#include "NetworkSetupWidget.h"
#include <QGroupBox>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSlider>
#include <QPushButton>
#include <QSpinBox>
#include <QComboBox>
#include <QIcon>
#include <QStyle>

NetworkSetupWidget::NetworkSetupWidget(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
}

void NetworkSetupWidget::setupUI()
{
    groupBox = new QGroupBox("Neural Network Topology", this);
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(groupBox);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    auto groupLayout = new QVBoxLayout(groupBox);
    
    // Top row: labels and slider
    auto topRow = new QWidget(groupBox);
    auto topLayout = new QHBoxLayout(topRow);
    topLayout->setContentsMargins(0, 0, 0, 0);
    
    inputLabel = new QLabel("Inputs:", topRow);
    topLayout->addWidget(inputLabel);
    
    layerSlider = new QSlider(Qt::Horizontal, topRow);
    layerSlider->setMinimum(1);
    layerSlider->setMaximum(8);
    layerSlider->setValue(3);
    layerSlider->setTickPosition(QSlider::TicksBelow);
    layerSlider->setTickInterval(1);
    topLayout->addWidget(layerSlider, 1);
    
    outputLabel = new QLabel("Outputs:", topRow);
    topLayout->addWidget(outputLabel);
    
    groupLayout->addWidget(topRow);
    
    // Middle row: neuron count spin boxes (10 total)
    auto neuronRow = new QWidget(groupBox);
    auto neuronLayout = new QHBoxLayout(neuronRow);
    neuronLayout->setContentsMargins(10, 5, 10, 5);
    neuronLayout->setSpacing(6);
    
    for (int i = 0; i < 10; ++i)
    {
        auto spin = new QSpinBox(neuronRow);
        spin->setMinimum(1);
        spin->setMaximum(256);
        spin->setValue(16);
        spin->setFixedWidth(54);
        neuronSpins.push_back(spin);
        neuronLayout->addWidget(spin);
        
        connect(spin, QOverload<int>::of(&QSpinBox::valueChanged), this, &NetworkSetupWidget::setupChanged);
    }
    
    groupLayout->addWidget(neuronRow);
    
    // Bottom row: lock button + activation combo boxes
    auto activationRow = new QWidget(groupBox);
    auto activationLayout = new QHBoxLayout(activationRow);
    activationLayout->setContentsMargins(10, 0, 10, 5);
    activationLayout->setSpacing(6);
    
    // Lock button (left side)
    lockButton = new QPushButton(activationRow);
    lockButton->setCheckable(true);
    lockButton->setFlat(true);
    lockButton->setIcon(style()->standardIcon(QStyle::SP_DialogNoButton)); // Unlocked
    lockButton->setFixedSize(26, 20);
    lockButton->setToolTip("Lock/unlock activation functions for hidden layers");
    activationLayout->addWidget(lockButton);
    
    // Activation combo boxes (10 total)
    QStringList activationItems;
    activationItems << "Linear" << "Sigmoid" << "TanH" << "ArcTan" 
                    << "ReLU" << "PReLU" << "ELU" << "SoftPlus";
    
    for (int i = 0; i < 10; ++i)
    {
        auto combo = new QComboBox(activationRow);
        combo->addItems(activationItems);
        combo->setFixedWidth(54);
        QFont smallFont = combo->font();
        smallFont.setPointSize(smallFont.pointSize() - 1);
        combo->setFont(smallFont);
        activationCombos.push_back(combo);
        activationLayout->addWidget(combo);
        
        connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
                this, &NetworkSetupWidget::onActivationChanged);
    }
    
    groupLayout->addWidget(activationRow);
    
    // Set initial values
    neuronSpins[0]->setValue(1);  // Input layer
    neuronSpins[9]->setValue(1);  // Output layer
    
    // Input layer: no activation combo (hidden)
    activationCombos[0]->setCurrentIndex(1); // Sigmoid (but will be hidden)
    activationCombos[0]->setEnabled(false);
    activationCombos[0]->setVisible(false);
    
    // Hidden layers: TanH (index 2)
    for (int i = 1; i < 9; ++i)
    {
        activationCombos[i]->setCurrentIndex(2); // TanH
    }
    
    // Output layer: TanH (will typically be Linear in practice)
    activationCombos[9]->setCurrentIndex(2); // TanH
    activationCombos[9]->setVisible(true);
    neuronSpins[9]->setVisible(true);
    
    // Connect signals
    connect(layerSlider, &QSlider::valueChanged, this, &NetworkSetupWidget::onSliderChanged);
    connect(neuronSpins[0], QOverload<int>::of(&QSpinBox::valueChanged), this, &NetworkSetupWidget::onInputChanged);
    connect(neuronSpins[9], QOverload<int>::of(&QSpinBox::valueChanged), this, &NetworkSetupWidget::onOutputChanged);
    connect(lockButton, &QPushButton::toggled, this, &NetworkSetupWidget::onLockToggled);
    
    // Initial visibility update
    updateVisibility();
}

void NetworkSetupWidget::onSliderChanged(int value)
{
    updateVisibility();
    emit setupChanged();
}

void NetworkSetupWidget::updateVisibility()
{
    int visibleCount = layerSlider->value();
    
    // Input (0) and Output (9) are always visible
    neuronSpins[0]->setVisible(true);
    neuronSpins[9]->setVisible(true);
    activationCombos[9]->setVisible(true);
    
    // Hidden layers (1-8) visibility based on slider
    for (int i = 1; i < 9; ++i)
    {
        bool visible = (i <= visibleCount);
        neuronSpins[i]->setVisible(visible);
        activationCombos[i]->setVisible(visible);
    }
}

void NetworkSetupWidget::onInputChanged(int value)
{
    // Update output to maintain dataColumns = inputs + outputs
    disconnect(neuronSpins[9], QOverload<int>::of(&QSpinBox::valueChanged), 
               this, &NetworkSetupWidget::onOutputChanged);
    
    neuronSpins[0]->setMaximum(dataColumns - 1);
    neuronSpins[9]->setValue(dataColumns - value);
    
    connect(neuronSpins[9], QOverload<int>::of(&QSpinBox::valueChanged), 
            this, &NetworkSetupWidget::onOutputChanged);
    
    emit setupChanged();
}

void NetworkSetupWidget::onOutputChanged(int value)
{
    // Update input to maintain dataColumns = inputs + outputs
    disconnect(neuronSpins[0], QOverload<int>::of(&QSpinBox::valueChanged), 
               this, &NetworkSetupWidget::onInputChanged);
    
    neuronSpins[9]->setMaximum(dataColumns - 1);
    neuronSpins[0]->setValue(dataColumns - value);
    
    connect(neuronSpins[0], QOverload<int>::of(&QSpinBox::valueChanged), 
            this, &NetworkSetupWidget::onInputChanged);
    
    emit setupChanged();
}

void NetworkSetupWidget::onLockToggled(bool checked)
{
    activationsLocked = checked;
    if (checked)
    {
        lockButton->setIcon(style()->standardIcon(QStyle::SP_DialogYesButton)); // Locked
        // Lock all hidden layers to the current output layer activation
        lockActivationsTo(activationCombos[9]->currentIndex());
    }
    else
    {
        lockButton->setIcon(style()->standardIcon(QStyle::SP_DialogNoButton)); // Unlocked
    }
}

void NetworkSetupWidget::onActivationChanged(int index)
{
    if (activationsLocked)
    {
        // Find which combo triggered this
        QComboBox* sender = qobject_cast<QComboBox*>(QObject::sender());
        if (sender)
        {
            lockActivationsTo(sender->currentIndex());
        }
    }
    emit setupChanged();
}

void NetworkSetupWidget::lockActivationsTo(int index)
{
    // Lock all visible hidden layers (1-8) to the same activation
    for (int i = 1; i < 9; ++i)
    {
        if (activationCombos[i]->isVisible())
        {
            disconnect(activationCombos[i], QOverload<int>::of(&QComboBox::currentIndexChanged),
                      this, &NetworkSetupWidget::onActivationChanged);
            activationCombos[i]->setCurrentIndex(index);
            connect(activationCombos[i], QOverload<int>::of(&QComboBox::currentIndexChanged),
                   this, &NetworkSetupWidget::onActivationChanged);
        }
    }
}

std::vector<unsigned int> NetworkSetupWidget::getNeuronCounts() const
{
    std::vector<unsigned int> counts;
    
    // Always add input layer
    counts.push_back(static_cast<unsigned int>(neuronSpins[0]->value()));
    
    // Add visible hidden layers
    for (int i = 1; i < 9; ++i)
    {
        if (neuronSpins[i]->isVisible())
        {
            counts.push_back(static_cast<unsigned int>(neuronSpins[i]->value()));
        }
    }
    
    // Always add output layer
    counts.push_back(static_cast<unsigned int>(neuronSpins[9]->value()));
    
    return counts;
}

std::vector<int> NetworkSetupWidget::getActivations() const
{
    std::vector<int> activations;
    
    // Map combo box indices to EActivation values
    // ComboBox: 0=Linear, 1=Sigmoid, 2=TanH, 3=ArcTan, 4=ReLU, 5=PReLU, 6=ELU, 7=SoftPlus
    // EActivation: Linear=-3, Sigmoid=0, TanH=1, ArcTan=2, ReLU=3, PReLU=4, ELU=5, SoftPlus=6
    auto mapActivation = [](int comboIndex) -> int {
        switch (comboIndex) {
            case 0: return -3; // Linear
            case 1: return 0;  // Sigmoid
            case 2: return 1;  // TanH
            case 3: return 2;  // ArcTan
            case 4: return 3;  // ReLU
            case 5: return 4;  // PReLU
            case 6: return 5;  // ELU
            case 7: return 6;  // SoftPlus
            default: return 0; // Default to Sigmoid
        }
    };
    
    // Input layer activation (always included, even though combo is hidden)
    activations.push_back(mapActivation(activationCombos[0]->currentIndex()));
    
    // Visible hidden layers
    for (int i = 1; i < 9; ++i)
    {
        if (activationCombos[i]->isVisible())
        {
            activations.push_back(mapActivation(activationCombos[i]->currentIndex()));
        }
    }
    
    // Output layer activation
    activations.push_back(mapActivation(activationCombos[9]->currentIndex()));
    
    return activations;
}

void NetworkSetupWidget::setDataColumns(unsigned int columns)
{
    dataColumns = columns;
    neuronSpins[0]->setMaximum(columns - 1);
    neuronSpins[9]->setMaximum(columns - 1);
    
    if (neuronSpins[0]->value() + neuronSpins[9]->value() > columns)
    {
        neuronSpins[0]->setValue(columns > 1 ? columns - 1 : 1);
        neuronSpins[9]->setValue(1);
    }
}

void NetworkSetupWidget::setDataInputs(unsigned int inputs)
{
    if (inputs < dataColumns)
    {
        neuronSpins[0]->setValue(inputs);
        neuronSpins[9]->setValue(dataColumns - inputs);
    }
}

void NetworkSetupWidget::setDataOutputs(unsigned int outputs)
{
    if (outputs < dataColumns)
    {
        neuronSpins[9]->setValue(outputs);
        neuronSpins[0]->setValue(dataColumns - outputs);
    }
}
