
// // #ifndef MAINWINDOW_H
// // #define MAINWINDOW_H

// // #include <QMainWindow>
// // #include "CameraGUI.h"
// // #include "logger.h"
// // #include <QSerialPort>
// // #include <QSerialPortInfo>
// // #include <QRadioButton>
// // #include <QList>
// // #include <QtCharts/QChartView>
// // #include <QtCharts/QChart>
// // #include <QtCharts/QBarSeries>
// // #include <QtCharts/QBarSet>
// // #include <QtCharts/QValueAxis>
// // #include <QtCharts/QBarCategoryAxis>
// // #include <QDockWidget>
// // #include <QLineSeries>
// // #include <QMenuBar>
// // #include <QMenu>
// // #include <QAction>
// // #include <QPushButton>
// // #include <QComboBox>
// // #include <QSlider>
// // #include <QLabel>
// // #include <QVBoxLayout>
// // #include <QHBoxLayout>
// // #include <QTimer>  // Добавляем QTimer

// // QT_BEGIN_NAMESPACE
// // namespace Ui { class MainWindow; }
// // QT_END_NAMESPACE

// // class MainWindow : public QMainWindow {
// //     Q_OBJECT

// // public:
// //     explicit MainWindow(QWidget* parent = nullptr);
// //     ~MainWindow();

// // protected:
// //     void closeEvent(QCloseEvent* event) override;

// // private slots:
// //     // Image acquisition slots
// //     void onCaptureButtonClicked();
// //     void onConnectButtonClicked();
// //     void onDisconnectButtonClicked();
// //     void updateCameraList();
// //     void onStartVideoButtonClicked();
// //     void onStopButtonClicked();

// //     // Serial port slots
// //     void onConnectSerialPortClicked();
// //     void onDisconnectSerialPortClicked();
// //     void onTurnOnButtonClicked();
// //     void onTurnOffButtonClicked();
// //     void onUpdateSerialPortsClicked();

// //     // Exposure and gain control slots
// //     void onExposureSliderValueChanged(int value);
// //     void onGainSliderValueChanged(int value);
// //     void onBrightnessSliderValueChanged(int value);

// //     // Dock widget toggle slots
// //     void toggleSerialCameraDock(bool visible);
// //     void toggleHistogramDock(bool visible);
// //     void toggleLEDControlDock(bool visible);

// //     // Video capture slot
// //     void captureFrame();

// // private:
// //     Ui::MainWindow* ui;
// //     CameraGUI cameraGUI;
// //     QPixmap MatToPixmap(cv::Mat src);
// //     void updateLabelWithImage(const cv::Mat& mat);
// //     void updateHistogram(const cv::Mat& image);

// //     QTimer* videoTimer;  // Таймер для видеозахвата

// //     QSerialPort* serialPort;
// //     QList<QRadioButton*> channelRadioButtons;
// //     void populateSerialPortList();
// //     void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
// //     void enableChannel(int userChannel);
// //     void disableChannel(int userChannel);

// //     // Dock widgets and actions
// //     QDockWidget* dockWidget_histogram;
// //     QDockWidget* dockWidget_serialCamera;
// //     QDockWidget* dockWidget_LEDControl;

// //     QMenu* viewMenu;
// //     QAction* toggleSerialCameraDockAction;
// //     QAction* toggleHistogramDockAction;
// //     QAction* toggleLEDControlDockAction;

// //     // Histogram components
// //     QChart* chart;
// //     QBarSeries* barSeries;
// //     QBarSet* barSet;
// //     QChartView* chartView;

// //     // Channel mapping
// //     QMap<int, int> channelMapping;

// //     // UI Elements
// //     QPushButton* updateCameraButton;
// //     QComboBox* cameraComboBox;
// //     QComboBox* serialPortComboBox;
// //     QPushButton* connectButton;
// //     QPushButton* disconnectButton;
// //     QPushButton* connectSerialPortButton;
// //     QPushButton* disconnectSerialPortButton;

// //     QLabel* gainLabel;
// //     QSlider* gainSlider;
// //     QLabel* exposureLabel;
// //     QSlider* exposureSlider;
// //     QSlider* brightnessSlider;




// //   double  sliderValueToExposure(int sliderValue);
// //   int exposureToSliderValue(double exposure);

// //   QString formatExposure(double exposureMs) ;
// // };

// // #endif // MAINWINDOW_H
// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QMainWindow>
// #include <QApplication>
// #include<QMenuBar>
// #include <QMenu>
// #include <QLabel>
// #include <QVBoxLayout>
// #include <QTimer>
// #include <QSerialPort>
// #include <QRadioButton>
// #include <QList>
// #include <QtCharts/QChartView>
// #include <QtCharts/QChart>
// #include <QtCharts/QBarSeries>
// #include <QtCharts/QBarSet>
// #include <QtCharts/QValueAxis>
// #include <QtCharts/QBarCategoryAxis>
// #include <QDockWidget>
// #include <QPushButton>
// #include <QComboBox>
// #include <QSlider>
// #include <QLabel>
// #include <QMessageBox>
// #include <cmath> // Для логарифмов и экспонент

// #include "CameraGUI.h"
// #include "ImageGrabber.h"
// #include "logger.h"

// QT_BEGIN_NAMESPACE
// namespace Ui { class MainWindow; }
// QT_END_NAMESPACE

// class MainWindow : public QMainWindow {
//     Q_OBJECT

// public:
//     explicit MainWindow(QWidget* parent = nullptr);
//     ~MainWindow();

// protected:
//     void closeEvent(QCloseEvent* event) override;

// private slots:
//     // Image acquisition slots
//     void onCaptureButtonClicked();
//     void onConnectButtonClicked();
//     void onDisconnectButtonClicked();
//     void updateCameraList();
//     void onStartVideoButtonClicked();
//     void onStopButtonClicked();

//     // Serial port slots
//     void onConnectSerialPortClicked();
//     void onDisconnectSerialPortClicked();
//     void onTurnOnButtonClicked();
//     void onTurnOffButtonClicked();
//     void onUpdateSerialPortsClicked();

//     // Exposure and gain control slots
//     void onExposureSliderValueChanged(int value);
//     void onGainSliderValueChanged(int value);
//     void onBrightnessSliderValueChanged(int value);

//     // Dock widget toggle slots
//     void toggleSerialCameraDock(bool visible);
//     void toggleHistogramDock(bool visible);
//     void toggleLEDControlDock(bool visible);

//     // Video capture slot
//     void captureFrame();

// private:

//     void windowResized(QResizeEvent* event);
//     void resizeImage();
//     // UI Elements
//     CameraGUI cameraGUI;

//     QLabel* photoLabel; // Новое поле для QLabel

//     // Другие элементы интерфейса
//     QSerialPort* serialPort;
//     QList<QRadioButton*> channelRadioButtons;
//     QTimer* videoTimer;
//     ImageGrabber* imageGrabber;


//     // Методы
//     QPixmap MatToPixmap(cv::Mat src);
//     void updateLabelWithImage(const cv::Mat& mat);
//     void updateHistogram(const cv::Mat& image);
//     void populateSerialPortList();
//     void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
//     void enableChannel(int userChannel);
//     void disableChannel(int userChannel);

//     // Методы маппинга
//     double sliderValueToExposure(int sliderValue);
//     int exposureToSliderValue(double exposure);
//     QString formatExposure(double exposureMs);

//     // Канальная маппинга
//     QMap<int, int> channelMapping;

//     // Dock widgets and actions
//     QDockWidget* dockWidget_histogram;
//     QDockWidget* dockWidget_serialCamera;
//     QDockWidget* dockWidget_LEDControl;

//     QMenu* viewMenu;
//     QAction* toggleSerialCameraDockAction;
//     QAction* toggleHistogramDockAction;
//     QAction* toggleLEDControlDockAction;

//     // Histogram components
//     QChart* chart;
//     QBarSeries* barSeries;
//     QBarSet* barSet;
//     QChartView* chartView;

//     // UI Buttons and Sliders
//     QPushButton* updateCameraButton;
//     QComboBox* cameraComboBox;
//     QComboBox* serialPortComboBox;
//     QPushButton* connectButton;
//     QPushButton* disconnectButton;
//     QPushButton* connectSerialPortButton;
//     QPushButton* disconnectSerialPortButton;

//     QLabel* gainLabel;
//     QSlider* gainSlider;
//     QLabel* exposureLabel;
//     QSlider* exposureSlider;
//     QSlider* brightnessSlider;



// };

// #endif // MAINWINDOW_H


#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDir>
#include <QMainWindow>
#include <QApplication>
#include <QMenuBar>
#include <QMenu>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include <QSerialPort>
#include <QRadioButton>
#include <QList>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>
#include <QDockWidget>
#include <QPushButton>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QMessageBox>
#include <cmath> // Для логарифмов и экспонент

#include "CameraGUI.h"
#include "logger.h"
#include "ImageGrabber.h" // Добавлено
#include "ChannelConfig.h"
#include <memory>
// #include "HistogramData.h"




QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
    
protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    // Image acquisition slots
    void onCaptureButtonClicked();
    void onConnectButtonClicked();
    void onDisconnectButtonClicked();
    void updateCameraList();
    void onStartVideoButtonClicked();
    void onStopButtonClicked();
    void onCaptureAllChannelsButtonClicked();
    // Serial port slots
    void onConnectSerialPortClicked();
    void onDisconnectSerialPortClicked();
    void onTurnOnButtonClicked();
    void onTurnOffButtonClicked();
    void onUpdateSerialPortsClicked();
    //
    
    //


    // Exposure and gain control slots
    void onExposureSliderValueChanged(int value);
    void onGainSliderValueChanged(int value);
    void onBrightnessSliderValueChanged(int value);

    // Dock widget toggle slots
    void toggleSerialCameraDock(bool visible);
    void toggleHistogramDock(bool visible);
    void toggleLEDControlDock(bool visible);

    // Video capture slot
    void captureFrame();

    // Обработка захваченного кадра из ImageGrabber
    void handleFrameCaptured(const cv::Mat& frame);

private:

    void windowResized(QResizeEvent* event);
    void resizeImage();
    std::unique_ptr<ChannelConfig> channelConfig;
    std::vector<Channel> sortedChannels;


    std::vector<cv::Mat> capturedImages;

    // Histogram components

    // UI Elements
    CameraGUI cameraGUI;

    QLabel* photoLabel; // Новое поле для QLabel

    // Другие элементы интерфейса
    QSerialPort* serialPort;
    QList<QRadioButton*> channelRadioButtons;
    QTimer* videoTimer;

    // Методы
    QPixmap MatToPixmap(cv::Mat src);



    void updateLabelWithImage(const cv::Mat& mat);
    void updateHistogram(const cv::Mat& image);
    void populateSerialPortList();
    void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
    void enableChannel(int userChannel);
    void disableChannel(int userChannel);
    // hypech
    void createHyperspectralImage(const std::vector<cv::Mat>& images, const QString& outputPath);
    void createHdrFile(const QString& outputPath, int samples, int lines, int bands);
void captureImagesOnAllChannels( QString& savePath);


    // Методы маппинга
    double sliderValueToExposure(int sliderValue);
    int exposureToSliderValue(double exposure);
    QString formatExposure(double exposureMs);

    // Канальная маппинга
    QMap<int, int> channelMapping;

    // Dock widgets and actions
    QDockWidget* dockWidget_histogram;
    QDockWidget* dockWidget_serialCamera;
    QDockWidget* dockWidget_LEDControl;

    QMenu* viewMenu;
    QAction* toggleSerialCameraDockAction;
    QAction* toggleHistogramDockAction;
    QAction* toggleLEDControlDockAction;

    // Histogram components
    QChart* chart;
    QBarSeries* barSeries;
    QBarSet* barSet;
    QChartView* chartView;

    // UI Buttons and Sliders
    QPushButton* updateCameraButton;
    QComboBox* cameraComboBox;
    QComboBox* serialPortComboBox;
    QPushButton* connectButton;
    QPushButton* disconnectButton;
    QPushButton* connectSerialPortButton;
    QPushButton* disconnectSerialPortButton;

    QLabel* gainLabel;
    QSlider* gainSlider;
    QLabel* exposureLabel;
    QSlider* exposureSlider;
    QSlider* brightnessSlider;

    // ImageGrabber
    ImageGrabber* imageGrabber;



// Структура канала (пример)
struct Channel {
    int channel_number;
    int wavelength;
    double exposure_us; // Время экспозиции в микросекундах
};

// Структура для хранения данных гистограммы
// struct HistogramData {
//     double exposureLog; // Log10(Exposure in microseconds)
//     std::vector<int> histogram; // Pixel counts for brightness 0-255
// };

};

#endif // MAINWINDOW_H
