#ifndef CHANNELTESTERDIALOG_H
#define CHANNELTESTERDIALOG_H

#include <QDialog>
#include <QVector>

class QToolButton;
class QSlider;
class QSpinBox;
class QPushButton;
class QLabel;
class LEDController;

class ChannelTesterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ChannelTesterDialog(LEDController* ledController, QWidget* parent = nullptr);

private slots:
    void onAllOnClicked();
    void onAllOffClicked();
    void onSweepClicked();
    void onPwmSliderChanged(int value);
    void onPwmSpinChanged(int value);

private:
    void buildUi();
    void connectSignals();
    void runSweepStep(int index);
    void setAll(bool on);

    LEDController* m_led = nullptr;

    QVector<QToolButton*> m_buttons; // 0..31
    QSlider*  m_pwmSlider = nullptr;
    QSpinBox* m_pwmSpin   = nullptr;
    QSpinBox* m_delayMs   = nullptr;

    QPushButton* m_btnAllOn  = nullptr;
    QPushButton* m_btnAllOff = nullptr;
    QPushButton* m_btnSweep  = nullptr;
    QPushButton* m_btnClose  = nullptr;
    QLabel*      m_pwmLabel  = nullptr;

    bool m_sweepActive = false;
};

#endif // CHANNELTESTERDIALOG_H
