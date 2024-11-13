

// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QDir>
// #include <QMainWindow>
// #include <QApplication>
// #include <QMenuBar>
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
// #include "logger.h"
// #include "ImageGrabber.h" // Добавлено
// #include "ChannelConfig.h"
// #include "SerialPortManager.h"

// // #include "HistogramData.h"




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
//     void onCaptureAllChannelsButtonClicked();
//     // Serial port slots
//     void onConnectSerialPortClicked();
//     void onDisconnectSerialPortClicked();
//     void onTurnOnButtonClicked();
//     void onTurnOffButtonClicked();
//     void onUpdateSerialPortsClicked();

//     void updateSerialPortComboBox(const QStringList& ports); // Новый слот

//     //
    
//     //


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

//     // Обработка захваченного кадра из ImageGrabber
//     void handleFrameCaptured(const cv::Mat& frame);

// private:

//     void windowResized(QResizeEvent* event);
//     void resizeImage();
//     std::unique_ptr<ChannelConfig> channelConfig;
//     std::vector<Channel> sortedChannels;

//     SerialPortManager* serialPortManager;

//     std::vector<cv::Mat> capturedImages;

//     // Histogram components

//     // UI Elements
//     CameraGUI cameraGUI;

//     QLabel* photoLabel; // Новое поле для QLabel

//     // Другие элементы интерфейса
//     QSerialPort* serialPort;
//     QList<QRadioButton*> channelRadioButtons;
//     QTimer* videoTimer;

//     // Методы
//     QPixmap MatToPixmap(cv::Mat src);



//     void updateLabelWithImage(const cv::Mat& mat);
//     void updateHistogram(const cv::Mat& image);
//     void populateSerialPortList();
//     void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);
//     void enableChannel(int userChannel);
//     void disableChannel(int userChannel);
//     // hypech
//     void createHyperspectralImage(const std::vector<cv::Mat>& images, const QString& outputPath);
//     void createHdrFile(const QString& outputPath, int samples, int lines, int bands);
// void captureImagesOnAllChannels( QString& savePath);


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

//     // ImageGrabber
//     ImageGrabber* imageGrabber;



// // Структура канала (пример)
// struct Channel {
//     int channel_number;
//     int wavelength;
//     double exposure_us; // Время экспозиции в микросекундах
// };

// // Структура для хранения данных гистограммы
// // struct HistogramData {
// //     double exposureLog; // Log10(Exposure in microseconds)
// //     std::vector<int> histogram; // Pixel counts for brightness 0-255
// // };

// };

// #endif // MAINWINDOW_H

// // include/MainWindow.h
// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QMainWindow>
// #include <QLabel>
// #include <QTimer>
// #include <QComboBox>
// #include <QPushButton>
// #include <QSlider>
// #include <QDockWidget>
// #include <QMenu>
// #include <QMenuBar>
// #include <QAction>
// #include <QRadioButton>
// #include <QList>
// #include <QtCharts/QChartView>
// #include <QtCharts/QChart>
// #include <QtCharts/QBarSeries>
// #include <QtCharts/QBarSet>
// #include <QtCharts/QValueAxis>
// #include <QMessageBox>
// #include <opencv2/opencv.hpp>
// #include <QApplication>

// // Включение новых модулей
// #include "LEDController.h"
// #include "RawImageWriter.h"
// #include "HdrFileWriter.h"

// // Другие включения проекта
// #include "CameraGUI.h"
// #include "ImageGrabber.h"
// #include "ChannelConfig.h"
// #include "SerialPortManager.h"
// #include "Logger.h"

// QT_BEGIN_NAMESPACE
// namespace Ui { class MainWindow; }
// QT_END_NAMESPACE

// /**
//  * @brief Основное окно приложения для создания гиперспектральных изображений.
//  */
// class MainWindow : public QMainWindow {
//     Q_OBJECT

// public:
//     /**
//      * @brief Конструктор MainWindow.
//      * @param parent Родительский виджет (по умолчанию nullptr).
//      */
//     explicit MainWindow(QWidget* parent = nullptr);

//     /**
//      * @brief Деструктор MainWindow.
//      */
//     ~MainWindow();

// protected:
//     /**
//      * @brief Обработчик события закрытия окна.
//      * @param event Событие закрытия.
//      */
//     void closeEvent(QCloseEvent* event) override;

// private slots:
//     // Слоты для управления камерой
//     void onCaptureButtonClicked();
//     void onConnectButtonClicked();
//     void onDisconnectButtonClicked();
//     void updateCameraList();
//     void onStartVideoButtonClicked();
//     void onStopButtonClicked();
//     void onCaptureAllChannelsButtonClicked();
//     void handleFrameCaptured(const cv::Mat& frame);

//     // Слоты для управления последовательным портом
//     void onConnectSerialPortClicked();
//     void onDisconnectSerialPortClicked();
//     void onUpdateSerialPortsClicked();
//     void updateSerialPortComboBox(const QStringList& ports);

//     // Слоты для управления LED
//     void onTurnOnButtonClicked();
//     void onTurnOffButtonClicked();
//     void onBrightnessSliderValueChanged(int value);

//     // Слоты для управления экспозицией и усилением
//     void onExposureSliderValueChanged(int value);
//     void onGainSliderValueChanged(int value);

//     // Слоты для отображения/скрытия док-виджетов
//     void toggleSerialCameraDock(bool visible);
//     void toggleHistogramDock(bool visible);
//     void toggleLEDControlDock(bool visible);

// private:
//     /**
//      * @brief Инициализирует пользовательский интерфейс.
//      */
//     void setupUI();

//     /**
//      * @brief Устанавливает соединения сигналов и слотов.
//      */
//     void setupConnections();

//     /**
//      * @brief Создает док-виджет для управления камерой и последовательным портом.
//      */
//     void createSerialCameraDockWidget();

//     /**
//      * @brief Создает док-виджет для управления LED.
//      */
//     void createLEDControlDockWidget();

//     /**
//      * @brief Создает док-виджет для отображения гистограммы.
//      */
//     void createHistogramDockWidget();

//     /**
//      * @brief Преобразует изображение OpenCV (cv::Mat) в QPixmap для отображения.
//      * @param src Исходное изображение в формате cv::Mat.
//      * @return QPixmap для отображения в QLabel.
//      */
//     QPixmap MatToPixmap(const cv::Mat& src);

//     /**
//      * @brief Обновляет QLabel с новым изображением.
//      * @param mat Новое изображение в формате cv::Mat.
//      */
//     void updateLabelWithImage(const cv::Mat& mat);

//     /**
//      * @brief Обновляет гистограмму на основе нового изображения.
//      * @param image Новое изображение в формате cv::Mat.
//      */
//     void updateHistogram(const cv::Mat& image);

//     /**
//      * @brief Захватывает изображения на всех каналах и сохраняет их.
//      * @param savePath Путь для сохранения изображений.
//      */
//     void captureImagesOnAllChannels(QString& savePath);

//     /**
//      * @brief Преобразует значение слайдера экспозиции в микросекунды.
//      * @param sliderValue Значение слайдера (0-1000).
//      * @return Экспозиция в микросекундах.
//      */
//     double sliderValueToExposure(int sliderValue);

//     /**
//      * @brief Преобразует экспозицию в микросекундах в значение слайдера.
//      * @param exposure Экспозиция в микросекундах.
//      * @return Значение слайдера (0-1000).
//      */
//     int exposureToSliderValue(double exposure);

//     /**
//      * @brief Форматирует значение экспозиции для отображения.
//      * @param exposureUs Экспозиция в микросекундах.
//      * @return Отформатированная строка.
//      */
//     QString formatExposure(double exposureUs);

//     // UI компоненты
//     QLabel* photoLabel;
//     QComboBox* cameraComboBox;
//     QComboBox* serialPortComboBox;
//     QPushButton* updateCameraButton;
//     QPushButton* connectButton;
//     QPushButton* disconnectButton;
//     QPushButton* updateSerialPortsButton;
//     QPushButton* connectSerialPortButton;
//     QPushButton* disconnectSerialPortButton;
//     QPushButton* captureButton;
//     QPushButton* startVideoButton;
//     QPushButton* stopButton;
//     QPushButton* captureAllChannelsButton;
//     QPushButton* turnOnButton;
//     QPushButton* turnOffButton;
//     QSlider* exposureSlider;
//     QLabel* exposureLabel;
//     QSlider* gainSlider;
//     QLabel* gainLabel;
//     QSlider* brightnessSlider;

//     // Dock Widgets
//     QDockWidget* dockWidget_serialCamera;
//     QDockWidget* dockWidget_LEDControl;
//     QDockWidget* dockWidget_histogram;

//     // Меню и действия
//     QMenu* viewMenu;
//     QAction* toggleSerialCameraDockAction;
//     QAction* toggleHistogramDockAction;
//     QAction* toggleLEDControlDockAction;

//     // Компоненты гистограммы
//     QChart* chart;
//     QBarSeries* barSeries;
//     QBarSet* barSet;
//     QChartView* chartView;

//     // Данные и объекты
//     SerialPortManager* serialPortManager;   ///< Менеджер последовательного порта.
//     ImageGrabber* imageGrabber;             ///< Захватчик изображений.
//     std::unique_ptr<ChannelConfig> channelConfig; ///< Конфигурация каналов.
//     std::vector<Channel> sortedChannels;    ///< Каналы, отсортированные по длине волны.
//     std::vector<cv::Mat> capturedImages;    ///< Захваченные изображения.
//     CameraGUI cameraGUI;                    ///< Управление камерой.
//     LEDController* ledController;           ///< Контроллер LED.
//     RawImageWriter* rawImageWriter;         ///< Писатель RAW-файлов.
//     HdrFileWriter* hdrFileWriter;           ///< Писатель .hdr файлов.

//     // Маппинг каналов
//     QMap<int, int> channelMapping;           ///< Маппинг пользовательских каналов на реальные каналы.
//     QList<QRadioButton*> channelRadioButtons;///< Радио-кнопки для выбора каналов.

//     // Таймер
//     QTimer* videoTimer;                      ///< Таймер для видеозахвата.
// };

// #endif // MAINWINDOW_H



// include/MainWindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QComboBox>
#include <QPushButton>
#include <QSlider>
#include <QDockWidget>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QRadioButton>
#include <QList>
// #include <QtCharts/QChartView>
// #include <QtCharts/QChart>
// #include <QtCharts/QBarSeries>
// #include <QtCharts/QBarSet>
// #include <QtCharts/QValueAxis>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>

#include <QMessageBox>
#include <opencv2/opencv.hpp>

// Включение новых модулей
#include "LEDController.h"
#include "RawImageWriter.h"
#include "HdrFileWriter.h"

// Другие включения проекта
#include "CameraGUI.h"
#include "ImageGrabber.h"
#include "ChannelConfig.h"
#include "SerialPortManager.h"
#include "Logger.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief Основное окно приложения для создания гиперспектральных изображений.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Конструктор MainWindow.
     * @param parent Родительский виджет (по умолчанию nullptr).
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief Деструктор MainWindow.
     */
    ~MainWindow();

protected:
    /**
     * @brief Обработчик события закрытия окна.
     * @param event Событие закрытия.
     */
    void closeEvent(QCloseEvent* event) override;

private slots:
    // Слоты для управления камерой
    void onCaptureButtonClicked();
    void onConnectButtonClicked();
    void onDisconnectButtonClicked();
    void updateCameraList();
    void onStartVideoButtonClicked();
    void onStopButtonClicked();
    void onCaptureAllChannelsButtonClicked();
    void handleFrameCaptured(const cv::Mat& frame);

    // Слоты для управления последовательным портом
    void onConnectSerialPortClicked();
    void onDisconnectSerialPortClicked();
    void onUpdateSerialPortsClicked();
    void updateSerialPortComboBox(const QStringList& ports);

    // Слоты для управления LED
    void onTurnOnButtonClicked();
    void onTurnOffButtonClicked();
    void onBrightnessSliderValueChanged(int value);

    // Слоты для управления экспозицией и усилением
    void onExposureSliderValueChanged(int value);
    void onGainSliderValueChanged(int value);

    // Слоты для отображения/скрытия док-виджетов
    void toggleSerialCameraDock(bool visible);
    void toggleHistogramDock(bool visible);
    void toggleLEDControlDock(bool visible);

private:
    /**
     * @brief Инициализирует пользовательский интерфейс.
     */
    void setupUI();

    /**
     * @brief Устанавливает соединения сигналов и слотов.
     */
    void setupConnections();

    /**
     * @brief Создает док-виджет для управления камерой и последовательным портом.
     */
    void createSerialCameraDockWidget();

    /**
     * @brief Создает док-виджет для управления LED.
     */
    void createLEDControlDockWidget();

    /**
     * @brief Создает док-виджет для отображения гистограммы.
     */
    void createHistogramDockWidget();

    /**
     * @brief Обновляет QLabel с новым изображением.
     * @param mat Изображение в формате cv::Mat.
     */
    void updateLabelWithImage(const cv::Mat& mat);

    /**
     * @brief Преобразует cv::Mat в QPixmap для отображения.
     * @param src Исходное изображение.
     * @return QPixmap, готовый для отображения.
     */
    QPixmap MatToPixmap(const cv::Mat& src);

    /**
     * @brief Обновляет гистограмму на основе изображения.
     * @param image Исходное изображение.
     */
    void updateHistogram(const cv::Mat& image);

    /**
     * @brief Преобразует значение слайдера в экспозицию.
     * @param sliderValue Значение слайдера.
     * @return Экспозиция в микросекундах.
     */
    double sliderValueToExposure(int sliderValue);

    /**
     * @brief Преобразует экспозицию в значение слайдера.
     * @param exposureUs Экспозиция в микросекундах.
     * @return Значение слайдера.
     */
    int exposureToSliderValue(double exposureUs);

    /**
     * @brief Форматирует значение экспозиции для отображения.
     * @param exposureUs Экспозиция в микросекундах.
     * @return Отформатированная строка.
     */
    QString formatExposure(double exposureUs);

    /**
     * @brief Захватывает изображения на всех каналах и сохраняет их.
     * @param savePath Путь для сохранения изображений.
     */
    void captureImagesOnAllChannels(QString& savePath);

    // /**
    //  * @brief Переключает видимость док-виджета для управления камерой.
    //  * @param visible Флаг видимости (true - видимый, false - скрытый).
    // */
    // void toggleSerialCameraDock(bool visible);

    // /**
    //  * @brief Переключает видимость док-виджета для отображения гистограммы.    
    //  * @param visible Флаг видимости (true - видимый, false - скрытый).
    // */
    // void toggleHistogramDock(bool visible);

    // /**
    //  * @brief Переключает видимость док-виджета для управления LED.
    //  * @param visible Флаг видимости (true - видимый, false - скрытый).
    // */
    // void toggleLEDControlDock(bool visible);




    // UI компоненты
    QLabel* photoLabel;
    QComboBox* cameraComboBox;
    QComboBox* serialPortComboBox;
    QPushButton* updateCameraButton;
    QPushButton* connectButton;
    QPushButton* disconnectButton;
    QPushButton* updateSerialPortsButton;
    QPushButton* connectSerialPortButton;
    QPushButton* disconnectSerialPortButton;
    QPushButton* captureButton;
    QPushButton* startVideoButton;
    QPushButton* stopButton;
    QPushButton* captureAllChannelsButton;
    QPushButton* turnOnButton;
    QPushButton* turnOffButton;
    QSlider* exposureSlider;
    QLabel* exposureLabel;
    QSlider* gainSlider;
    QLabel* gainLabel;
    QSlider* brightnessSlider;

    // Dock Widgets
    QDockWidget* dockWidget_serialCamera;
    QDockWidget* dockWidget_LEDControl;
    QDockWidget* dockWidget_histogram;

    // Меню и действия
    QMenu* viewMenu;
    QAction* toggleSerialCameraDockAction;
    QAction* toggleHistogramDockAction;
    QAction* toggleLEDControlDockAction;

    // Компоненты гистограммы
    QChart* chart;
    QBarSeries* barSeries;
    QBarSet* barSet;
    QChartView* chartView;

    // Данные и объекты
    SerialPortManager* serialPortManager;
    ImageGrabber* imageGrabber;
    std::unique_ptr<ChannelConfig> channelConfig;
    std::vector<Channel> sortedChannels;
    std::vector<cv::Mat> capturedImages;
    CameraGUI cameraGUI;
    LEDController* ledController;
    RawImageWriter* rawImageWriter;
    HdrFileWriter* hdrFileWriter;

    // Маппинг каналов
    QMap<int, int> channelMapping;
    QList<QRadioButton*> channelRadioButtons;

    // Таймер
    QTimer* videoTimer;

    //Путь сохранения изображений
    QString uniqueSavePath;
};

#endif // MAINWINDOW_H
