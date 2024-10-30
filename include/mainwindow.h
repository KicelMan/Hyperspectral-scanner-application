#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "CameraGUI.h"
#include "logger.h"
#include <thread>
#include <atomic>
#include <QSerialPort>  // Добавляем QSerialPort
#include <QSerialPortInfo>
#include <QRadioButton>
#include <QList>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
//получение изображений
    void onCaptureButtonClicked();
    void onConnectButtonClicked();
    void onDisconnectButtonClicked();
    void updateCameraList();
    void onStartVideoButtonClicked();
    void onStopButtonClicked();
//работа с последовательным портом
    void onConnectSerialPortClicked();
    void onDisconnectSerialPortClicked();
    void onTurnOnButtonClicked();
    void onTurnOffButtonClicked();
    void onUpdateSerialPortsClicked();


private:
    Ui::MainWindow* ui;
    CameraGUI cameraGUI;
    QPixmap MatToPixmap(cv::Mat src);
    void updateLabelWithImage(const cv::Mat& mat);

    std::atomic_bool isCapturingVideo{false};
    std::thread videoCaptureThread;

    QSerialPort* serialPort;
    QList<QRadioButton*> channelRadioButtons;

    void initializeSerialPort();
    void populateSerialPortList();
    void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
    void enableChannel(int userChannel);
    void disableChannel(int userChannel);


};

#endif // MAINWINDOW_H
