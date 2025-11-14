#include "ChannelTesterDialog.h"
#include "LEDController.h"

#include <QToolButton>
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QMessageBox>
#include <QSizePolicy>

ChannelTesterDialog::ChannelTesterDialog(LEDController* ledController, QWidget* parent)
    : QDialog(parent), m_led(ledController)
{
    setWindowTitle(tr("Channel Tester (2x16 channels, 4x4 boards)"));
    setModal(false);
    setAttribute(Qt::WA_DeleteOnClose, false);
    buildUi();
    connectSignals();

    if (!m_led) {
        for (auto* b : m_buttons) b->setEnabled(false);
        m_btnAllOn->setEnabled(false);
        m_btnAllOff->setEnabled(false);
        m_btnSweep->setEnabled(false);
    }
}

void ChannelTesterDialog::buildUi()
{
    auto* root = new QVBoxLayout(this);

    // PWM + задержка
    auto* pwmRow = new QHBoxLayout();
    m_pwmLabel  = new QLabel(tr("PWM:"));
    m_pwmSlider = new QSlider(Qt::Horizontal);  m_pwmSlider->setRange(0, 4095); m_pwmSlider->setValue(1024);
    m_pwmSpin   = new QSpinBox();               m_pwmSpin->setRange(0, 4095);   m_pwmSpin->setValue(1024);
    m_delayMs   = new QSpinBox();               m_delayMs->setRange(1, 10000);  m_delayMs->setValue(150);
    auto* delayLbl = new QLabel(tr("Delay, ms (sweep):"));

    pwmRow->addWidget(m_pwmLabel);
    pwmRow->addWidget(m_pwmSlider, 2);
    pwmRow->addWidget(m_pwmSpin);
    pwmRow->addSpacing(12);
    pwmRow->addWidget(delayLbl);
    pwmRow->addWidget(m_delayMs);
    root->addLayout(pwmRow);

// --- Матрицы для 2 плат по 16 каналов ---
auto* grid = new QGridLayout();
grid->setHorizontalSpacing(8);
grid->setVerticalSpacing(8);

// зазор между платами (ширина колонки №4)
grid->setColumnMinimumWidth(4, 50);

m_buttons.resize(32);

// Первая плата (0..15)
for (int row = 0; row < 4; ++row) {
    for (int col = 0; col < 4; ++col) {
        int index = row * 4 + (3 - col);
        auto* btn = new QToolButton(this);
        btn->setText(QString::number(index));
        btn->setCheckable(true);
        btn->setMinimumSize(50, 50);
        btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_buttons[index] = btn;
        grid->addWidget(btn, row, col);
    }
}

// Вторая плата (16..31)
for (int row = 0; row < 4; ++row) {
    for (int col = 0; col < 4; ++col) {
        int index = 16 + row * 4 + (3 - col);
        auto* btn = new QToolButton(this);
        btn->setText(QString::number(index));
        btn->setCheckable(true);
        btn->setMinimumSize(50, 50);
        btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_buttons[index] = btn;
        grid->addWidget(btn, row, col + 5); // смещение после спейсера
    }
}


    root->addLayout(grid);

    // Кнопки действий
    auto* actions = new QHBoxLayout();
    m_btnAllOn  = new QPushButton(tr("All ON"));
    m_btnAllOff = new QPushButton(tr("All OFF"));
    m_btnSweep  = new QPushButton(tr("Sweep ▶"));
    m_btnClose  = new QPushButton(tr("Close"));
    actions->addWidget(m_btnAllOn);
    actions->addWidget(m_btnAllOff);
    actions->addWidget(m_btnSweep);
    actions->addStretch();
    actions->addWidget(m_btnClose);
    root->addLayout(actions);
}

void ChannelTesterDialog::connectSignals()
{
    // PWM
    connect(m_pwmSlider, &QSlider::valueChanged, this, &ChannelTesterDialog::onPwmSliderChanged);
    connect(m_pwmSpin,   qOverload<int>(&QSpinBox::valueChanged), this, &ChannelTesterDialog::onPwmSpinChanged);

    // Каналы
    for (int i = 0; i < m_buttons.size(); ++i) {
        auto* btn = m_buttons[i];
        connect(btn, &QToolButton::toggled, this, [this, i](bool on){
            if (!m_led) return;
            int pwm = m_pwmSpin->value();
            if (on)  m_led->enableRaw(static_cast<uint8_t>(i), pwm);
            else     m_led->disableRaw(static_cast<uint8_t>(i));
        });
    }

    // Действия
    connect(m_btnAllOn,  &QPushButton::clicked, this, &ChannelTesterDialog::onAllOnClicked);
    connect(m_btnAllOff, &QPushButton::clicked, this, &ChannelTesterDialog::onAllOffClicked);
    connect(m_btnSweep,  &QPushButton::clicked, this, &ChannelTesterDialog::onSweepClicked);
    connect(m_btnClose,  &QPushButton::clicked, this, &ChannelTesterDialog::close);
}

void ChannelTesterDialog::onPwmSliderChanged(int value)
{
    if (m_pwmSpin->value() != value) m_pwmSpin->setValue(value);
}

void ChannelTesterDialog::onPwmSpinChanged(int value)
{
    if (m_pwmSlider->value() != value) m_pwmSlider->setValue(value);
}

void ChannelTesterDialog::setAll(bool on)
{
    for (auto* b : m_buttons) b->setChecked(on);
}

void ChannelTesterDialog::onAllOnClicked()
{
    if (!m_led) return;
    setAll(true);
}

void ChannelTesterDialog::onAllOffClicked()
{
    if (!m_led) return;
    setAll(false);
}

void ChannelTesterDialog::onSweepClicked()
{
    if (!m_led) {
        QMessageBox::warning(this, tr("No LED controller"),
                             tr("LED Controller is not initialized or serial port is closed."));
        return;
    }
    if (m_sweepActive) return;
    m_sweepActive = true;
    m_btnSweep->setEnabled(false);
    setAll(false);
    runSweepStep(0);
}

void ChannelTesterDialog::runSweepStep(int index)
{
    if (!m_sweepActive) return;
    if (index >= m_buttons.size()) {
        m_sweepActive = false;
        m_btnSweep->setEnabled(true);
        return;
    }

    int delay = m_delayMs->value();
    // включаем
    m_buttons[index]->setChecked(true);

    // выключаем через половину задержки
    QTimer::singleShot(delay / 2, this, [this, index]() {
        m_buttons[index]->setChecked(false);
    });

    // через полную задержку идём дальше
    QTimer::singleShot(delay, this, [this, index]() {
        runSweepStep(index + 1);
    });
}
