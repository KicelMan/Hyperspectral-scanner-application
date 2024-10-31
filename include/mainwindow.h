// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QMainWindow>
// #include "CameraGUI.h"
// #include "logger.h"
// #include <thread>
// #include <atomic>
// #include <QSerialPort>  // Добавляем QSerialPort
// #include <QSerialPortInfo>
// #include <QRadioButton>
// #include <QList>

// #include <QChartView>
// #include <QChart>
// #include <QBarSeries>
// #include <QBarSet>
// #include <QValueAxis>
// #include <QBarCategoryAxis>

// using namespace QtCharts;

// namespace Ui {
// class MainWindow;
// }

// class MainWindow : public QMainWindow {
//     Q_OBJECT

// public:
//     explicit MainWindow(QWidget* parent = nullptr);
//     ~MainWindow();

// protected:
//     void closeEvent(QCloseEvent* event) override;

// private slots:
// //получение изображений
//     void onCaptureButtonClicked();
//     void onConnectButtonClicked();
//     void onDisconnectButtonClicked();
//     void updateCameraList();
//     void onStartVideoButtonClicked();
//     void onStopButtonClicked();
// //работа с последовательным портом
//     void onConnectSerialPortClicked();
//     void onDisconnectSerialPortClicked();
//     void onTurnOnButtonClicked();
//     void onTurnOffButtonClicked();
//     void onUpdateSerialPortsClicked();


// private:
//     Ui::MainWindow* ui;
//     CameraGUI cameraGUI;
//     QPixmap MatToPixmap(cv::Mat src);
//     void updateLabelWithImage(const cv::Mat& mat);

//     std::atomic_bool isCapturingVideo{false};
//     std::thread videoCaptureThread;

//     QSerialPort* serialPort;
//     QList<QRadioButton*> channelRadioButtons;

//     void initializeSerialPort();
//     void populateSerialPortList();
//     void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
//     void enableChannel(int userChannel);
//     void disableChannel(int userChannel);


// };

// #endif // MAINWINDOW_H
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "CameraGUI.h"
#include "logger.h"
#include <thread>
#include <atomic>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QRadioButton>
#include <QList>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

//using namespace QtCharts;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    // Получение изображений
    void onCaptureButtonClicked();
    void onConnectButtonClicked();
    void onDisconnectButtonClicked();
    void updateCameraList();
    void onStartVideoButtonClicked();
    void onStopButtonClicked();

    // Работа с последовательным портом
    void onConnectSerialPortClicked();
    void onDisconnectSerialPortClicked();
    void onTurnOnButtonClicked();
    void onTurnOffButtonClicked();
    void onUpdateSerialPortsClicked();

    // Управление экспозицией и усилением
    void onExposureSliderValueChanged(int value);
    void onGainSliderValueChanged(int value);

private:
    Ui::MainWindow* ui;
    CameraGUI cameraGUI;
    QPixmap MatToPixmap(cv::Mat src);
    void updateLabelWithImage(const cv::Mat& mat);
    void updateHistogram(const cv::Mat& image);

    std::atomic_bool isCapturingVideo{false};
    std::thread videoCaptureThread;

    QSerialPort* serialPort;
    QList<QRadioButton*> channelRadioButtons;

    void populateSerialPortList();
    void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
    void enableChannel(int userChannel);
    void disableChannel(int userChannel);

    // Гистограмма
    QChart* chart;
    QChartView* chartView;
    QBarSet* barSet;
    QBarSeries* barSeries;

    // Сопоставление пользовательских каналов с реальными
    QMap<int, int> channelMapping = {
        {0, 6},
        {1, 5},
        {2, 13},
        {3, 3},
        {4, 11},
        {5, 1},
        {6, 2},
        {7, 17},
        {8, 0},
        {9, 12},
        {10,14 },
        {11,10 },
        {12,4 },
        {13,18 },
        {14,7 },
        {15,16 },
        {16,19},
        {17,15 },
        {18,9 },
        {19,8 }
    };
};

#endif // MAINWINDOW_H
