// include/MainWindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// #define CONFIG_DIR "O:/Projects/Hyperspectral-scanner-application/config"
#define CONFIG_DIR "/config"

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
#include <QList>
#include <QCheckBox>
#include <QRadioButton>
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


#include <qdir.h>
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



#include "DriftWindow.h"
#include "DriftAnalyzer.h"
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
    void onCaptureWhiteReferenceButtonClicked();
    void onCaptureDarkReferenceButtonClicked();
    void onTakeStatButtonClicked();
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
    void onAllChannelsCheckBoxToggled(bool checked);
    // Анализатор сдвига краев 
    // void onAnalyzeDriftClicked();
        void onAnalyzeDriftButtonClicked();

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
     * @param captureMode Индекс выбранного режима захвата.
     */
    void captureImagesOnAllChannels(int captureMode);

    /**
     * @brief Обрабатывает сигнал смены состояния чекбокса канала.
     * @param checked Состояние чекбокса (true - выбран, false - не выбран).
     */
    void onChannelCheckBoxToggled(bool checked);

    /**
     * @brief Обновляет состояние чекбокса канала.
    */
//    void onAllChannelsCheckBoxToggled();

   enum captureMode {
    NORMAL_CAPTURE_MODE = 1,
    WHITE_REF_CAPTURE_MODE  = 2,
    DARK_REF_CAPTURE_MODE  = 3
    };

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
    QPushButton* captureWhiteReferenceButton;
    QPushButton* captureDarkReferenceButton;
    QPushButton* takeStatButton;
    QPushButton* turnOnButton;
    QPushButton* turnOffButton;
        QSlider* exposureSlider;
        QLabel* exposureLabel;
        QSlider* gainSlider;
        QLabel* gainLabel;
    QSlider* brightnessSlider;

    QCheckBox* allChannelsCheckBox;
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
    std::vector<Channel> enabledChannels;
    std::vector<cv::Mat> capturedImages;
    CameraGUI cameraGUI;
    LEDController* ledController;
    RawImageWriter* rawImageWriter;
    HdrFileWriter* hdrFileWriter;

    // Маппинг каналов
    QMap<int, int> channelMapping;
    QList<QRadioButton*> channelRadioButtons;
    QList<QCheckBox*> channelCheckBoxes; ;

    // Таймер
    QTimer* videoTimer;

    //Путь сохранения изображений
    QString uniqueSavePath;




   


    // std::string configPath = CONFIG_DIR "/channel_config.json";


    bool initCheckBoxes = true;



std::string configPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation).toStdString();

    QPushButton* analyzeDriftButton;
};

#endif // MAINWINDOW_H
