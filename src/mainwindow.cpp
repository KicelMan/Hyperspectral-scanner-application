#define IMAGE_DIR "O:/Projects/Hyperspectral-scanner-application/images"

#include "mainwindow.h"
#include <QApplication>

#include <QSerialPortInfo>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDateTime>
#include <QDir>
#include <QFileDialog>
#include <QThread>

// Qt Charts
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QChartView>

// OpenCV
#include <opencv2/opencv.hpp>

// Спдлог для логирования
#include <spdlog/spdlog.h>

// Конструктор
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      serialPortManager(new SerialPortManager(this)),
      imageGrabber(new ImageGrabber(&cameraGUI, this)),
      channelConfig(new ChannelConfig()),
      ledController(new LEDController(serialPortManager, this)),
      rawImageWriter(new RawImageWriter()),
      hdrFileWriter(new HdrFileWriter())
{


    if (!channelConfig->loadFromFile(configPath))
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
        spdlog::error("Failed to load channel configuration from {}", configPath);
    }
    sortedChannels = channelConfig->getChannelsSortedByWavelength();
    // MainWindow::onUpdateSerialPortsClicked();
    // Инициализация пользовательского интерфейса
    setupUI();

    // Подключение сигналов и слотов
    setupConnections();
    // Обновление списков камер и последовательных портов
    serialPortManager->populateSerialPortList();
    updateCameraList();

    spdlog::info("MainWindow initialized.");
}

// Деструктор
MainWindow::~MainWindow()
{
    // Остановка видеозахвата, если он запущен
    if (imageGrabber->isRunning())
    {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }

    // Отключение последовательного порта, если он открыт
    if (serialPortManager->isConnected())
    {
        serialPortManager->disconnectSerialPort();
    }
    spdlog::info("MainWindow destroyed.");
}

void MainWindow::setupUI()
{
    // Создание центрального виджета и макета
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *centralLayout = new QVBoxLayout(centralWidget);

    // QLabel для отображения изображения
    photoLabel = new QLabel(this);
    photoLabel->setAlignment(Qt::AlignCenter);
    photoLabel->setMinimumSize(800, 600); // Установите минимальные размеры по необходимости
    centralLayout->addWidget(photoLabel);

    setCentralWidget(centralWidget);

    // Создание меню "View"
    QMenuBar *menuBarPtr = this->menuBar();
    viewMenu = menuBarPtr->addMenu(tr("View"));

    // Создание действий для отображения/скрытия док-виджетов
    toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
    toggleSerialCameraDockAction->setCheckable(true);
    toggleSerialCameraDockAction->setChecked(true);

    toggleHistogramDockAction = new QAction(tr("Histogram"), this);
    toggleHistogramDockAction->setCheckable(true);
    toggleHistogramDockAction->setChecked(true);

    toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
    toggleLEDControlDockAction->setCheckable(true);
    toggleLEDControlDockAction->setChecked(true);

    // Добавление действий в меню
    viewMenu->addAction(toggleSerialCameraDockAction);
    viewMenu->addAction(toggleHistogramDockAction);
    viewMenu->addAction(toggleLEDControlDockAction);

    // Создание док-виджетов
    createSerialCameraDockWidget();
    createLEDControlDockWidget();
    createHistogramDockWidget();
}

void MainWindow::setupConnections()
{
    // Подключение сигналов кнопок камеры
    connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
    connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
    connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
    connect(captureAllChannelsButton, &QPushButton::clicked, this, &MainWindow::onCaptureAllChannelsButtonClicked);
    connect(captureDarkReferenceButton, &QPushButton::clicked, this, &MainWindow::onCaptureDarkReferenceButtonClicked);
    connect(takeStatButton, &QPushButton::clicked, this, &MainWindow::onTakeStatButtonClicked);
    connect(captureWhiteReferenceButton, &QPushButton::clicked, this, &MainWindow::onCaptureWhiteReferenceButtonClicked);

    // Подключение сигналов кнопок последовательного порта
    connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
    connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
    connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
    connect(serialPortManager, &SerialPortManager::serialPortsUpdated, this, &MainWindow::updateSerialPortComboBox);
    connect(serialPortManager, &SerialPortManager::portConnected, this, []()
            {
                // QMessageBox::information(nullptr, "Serial Port", "Порт успешно подключен.");
            });
    connect(serialPortManager, &SerialPortManager::portDisconnected, this, []()
            {
                // QMessageBox::information(nullptr, "Serial Port", "Порт отключен.");
            });

    // Подключение сигналов кнопок управления LED
    connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
    connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
    connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);

    // Подключение сигналов слайдеров экспозиции и усиления
    connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
    connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

    // Подключение сигнала захвата кадра из ImageGrabber
    connect(imageGrabber, &ImageGrabber::frameCaptured, this, &MainWindow::handleFrameCaptured);

    // Подключение действий меню для отображения/скрытия док-виджетов
    connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
    connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
    connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

    // // Подключение сигналов LEDController для обновления UI
    // connect(ledController, &LEDController::channelEnabled, this, [&](int userChannel){
    //     if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
    //         // channelRadioButtons[userChannel]->setStyleSheet("background-color:pink;");
    //     }
    // });
    // connect(ledController, &LEDController::channelDisabled, this, [&](int userChannel){
    //     if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
    //         channelRadioButtons[userChannel]->setStyleSheet("");
    //     }
    // });
    // Подключение сигналов Serial Camera для обновления UI
    connect(ledController, &LEDController::channelEnabled, this, [&](int userChannel)
            {
        if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
            // channelRadioButtons[userChannel]->setStyleSheet("background-color:pink;");
        } });
    connect(ledController, &LEDController::channelDisabled, this, [&](int userChannel)
            {
        if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
            channelRadioButtons[userChannel]->setStyleSheet("");
        } });

     connect(allChannelsCheckBox, &QCheckBox::toggled, this, &MainWindow::onAllChannelsCheckBoxToggled);
    for (QCheckBox* checkBox : channelCheckBoxes)
    {
        connect(checkBox, &QCheckBox::toggled, this, &MainWindow::onChannelCheckBoxToggled);
    }




        connect(analyzeDriftButton, &QPushButton::clicked, this, &MainWindow::onAnalyzeDriftButtonClicked);

}

void MainWindow::onAllChannelsCheckBoxToggled(bool checked)
{
    // Отключаем временно сигналы, чтобы избежать рекурсии
    for (QCheckBox* checkBox : channelCheckBoxes)
    {
        if (checkBox->isChecked() != checked)
        {
            checkBox->blockSignals(true);
            checkBox->setChecked(checked);
            checkBox->blockSignals(false);

            // Обновляем конфигурацию
            int channelNumber = sortedChannels[channelCheckBoxes.indexOf(checkBox)].channel_number;
            channelConfig->loadChannelToFile(channelNumber, checked,configPath);
        }
    }

    // Сохраняем изменения в конфигурационный файл
    // channelConfig->saveToFile(configPath);
}

void MainWindow::onChannelCheckBoxToggled(bool checked)
{
    QCheckBox* senderCheckBox = qobject_cast<QCheckBox*>(sender());
    if (!senderCheckBox)
        return;

    int index = channelCheckBoxes.indexOf(senderCheckBox);
    if (index == -1)
        return;

    int channelNumber = sortedChannels[index].channel_number;

    // Обновляем конфигурацию
               channelConfig->loadChannelToFile(channelNumber, checked,configPath);


    // Проверяем, все ли чекбоксы установлены на checked
    bool allChecked = std::all_of(channelCheckBoxes.begin(), channelCheckBoxes.end(),
                                  [](const QCheckBox* cb) { return cb->isChecked(); });

    // Отключаем временно сигнал мастера, чтобы избежать рекурсии
    if (allChannelsCheckBox->isChecked() != allChecked)
    {
        allChannelsCheckBox->blockSignals(true);
        allChannelsCheckBox->setChecked(allChecked);
        allChannelsCheckBox->blockSignals(false);
    }
}

void MainWindow::createSerialCameraDockWidget()
{
    // Создание док-виджета для управления камерой и последовательным портом
    dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
    addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

    QWidget *widgetSerialCamera = new QWidget();
    QVBoxLayout *layoutSerialCamera = new QVBoxLayout();

    // // Управление камерой
    // updateCameraButton = new QPushButton(tr("Find Cameras"));
    // cameraComboBox = new QComboBox();
    // connectButton = new QPushButton(tr("Connect Camera"));
    // disconnectButton = new QPushButton(tr("Disconnect Camera"));

    // layoutSerialCamera->addWidget(updateCameraButton);
    // layoutSerialCamera->addWidget(cameraComboBox);
    // layoutSerialCamera->addWidget(connectButton);
    // layoutSerialCamera->addWidget(disconnectButton);

    // // layoutSerialCamera->addSpacing(20);

    // // Управление последовательным портом
    // updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
    // serialPortComboBox = new QComboBox();
    // connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
    // disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

    // layoutSerialCamera->addWidget(updateSerialPortsButton);
    // layoutSerialCamera->addWidget(serialPortComboBox);
    // layoutSerialCamera->addWidget(connectSerialPortButton);
    // layoutSerialCamera->addWidget(disconnectSerialPortButton);

    // layoutSerialCamera->addSpacing(20);

    // layoutSerialCamera->addSpacing(20);

    // Управление камерой
    QHBoxLayout *cameraLayout1 = new QHBoxLayout();
    updateCameraButton = new QPushButton(tr("Find Cameras"));
    cameraComboBox = new QComboBox();
    cameraLayout1->addWidget(updateCameraButton);
    cameraLayout1->addWidget(cameraComboBox);

    QHBoxLayout *cameraLayout2 = new QHBoxLayout();
    connectButton = new QPushButton(tr("Connect Camera"));
    disconnectButton = new QPushButton(tr("Disconnect Camera"));
    cameraLayout2->addWidget(connectButton);
    cameraLayout2->addWidget(disconnectButton);

    QVBoxLayout *cameraVerticalLayout = new QVBoxLayout();
    cameraVerticalLayout->addLayout(cameraLayout1);
    cameraVerticalLayout->addLayout(cameraLayout2);
    layoutSerialCamera->addLayout(cameraVerticalLayout);



   analyzeDriftButton = new QPushButton(tr("Analyze Drift"));
  layoutSerialCamera->addWidget(analyzeDriftButton);



    // Небольшой отступ
    // layoutSerialCamera->addSpacing(10);

    // Управление последовательным портом
    QHBoxLayout *serialPortLayout1 = new QHBoxLayout();
    updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
    serialPortComboBox = new QComboBox();
    serialPortLayout1->addWidget(updateSerialPortsButton);
    serialPortLayout1->addWidget(serialPortComboBox);
    layoutSerialCamera->addLayout(serialPortLayout1);


    QHBoxLayout *serialPortLayout2 = new QHBoxLayout();
    connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
    disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));
    serialPortLayout2->addWidget(connectSerialPortButton);
    serialPortLayout2->addWidget(disconnectSerialPortButton);

    QVBoxLayout *serialPortVerticalLayout = new QVBoxLayout();
    serialPortVerticalLayout->addLayout(serialPortLayout2);
    layoutSerialCamera->addLayout(serialPortVerticalLayout);

    QVBoxLayout *checkBoxLayout = new QVBoxLayout();

    // Чекбоксы для выбора каналов
    for (const auto &channel : sortedChannels)
    {
        // if(channel.enable == false) {
        //     continue;
        // }
        QCheckBox *checkBox = new QCheckBox(tr("Channel %1 - %2 nm")
                                                .arg(channel.channel_number)
                                                .arg(channel.wavelength));
        checkBox->setChecked(channel.enable);
        checkBoxLayout->addWidget(checkBox);
        channelCheckBoxes.append(checkBox);
    }

  allChannelsCheckBox = new QCheckBox(tr("All Channels"));
    checkBoxLayout->addWidget(allChannelsCheckBox);

 // Установка состояния мастер-чекбокса на основе индивидуальных чекбоксов
    bool allEnabled = std::all_of(channelCheckBoxes.begin(), channelCheckBoxes.end(),
                                  [](const QCheckBox* cb) { return cb->isChecked(); });
    allChannelsCheckBox->setChecked(allEnabled);


    for (int i = 0; i < channelCheckBoxes.size() - 1; ++i)
    {
        if (!channelCheckBoxes[i]->isChecked())
        {
            allChannelsCheckBox->setChecked(false);
            break;
        }
        // else if (i == channelCheckBoxes.size() - 2)
        // {
        //     channelCheckBoxes.back()->setChecked(true);
        // }
    }
    // allChannelsCheckBox->setChecked(true);
    // channelCheckBoxes.append(allChannelsCheckBox);
    layoutSerialCamera->addLayout(checkBoxLayout);
    // Кнопки захвата
    captureAllChannelsButton = new QPushButton(tr("Capture Images on All Channels"));
    captureDarkReferenceButton = new QPushButton(tr("Capture Dark Reference"));
    takeStatButton = new QPushButton(tr("Take Stat"));
    captureWhiteReferenceButton = new QPushButton(tr("Capture White Reference"));

    layoutSerialCamera->addWidget(captureAllChannelsButton);
    layoutSerialCamera->addWidget(captureDarkReferenceButton);
    layoutSerialCamera->addWidget(captureWhiteReferenceButton);
    layoutSerialCamera->addWidget(takeStatButton);

    widgetSerialCamera->setLayout(layoutSerialCamera);
    dockWidget_serialCamera->setWidget(widgetSerialCamera);
}

void MainWindow::createLEDControlDockWidget()
{
    // Создание док-виджета для управления LED
    dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
    addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

    QWidget *widgetLEDControl = new QWidget();
    QVBoxLayout *layoutLEDControl = new QVBoxLayout();

    // Радио-кнопки для выбора каналов
    for (const auto &channel : sortedChannels)
    {
        QRadioButton *radioButton = new QRadioButton(tr("Channel %1 - %2 nm")
                                                         .arg(channel.channel_number)
                                                         .arg(channel.wavelength));
        layoutLEDControl->addWidget(radioButton);
        channelRadioButtons.append(radioButton);
    }

    // Кнопки включения и выключения
    turnOnButton = new QPushButton(tr("Turn On"));
    turnOffButton = new QPushButton(tr("Turn Off"));
    startVideoButton = new QPushButton(tr("Start Video"));
    stopButton = new QPushButton(tr("Stop"));
    captureButton = new QPushButton(tr("Capture One Frame"));

    layoutLEDControl->addWidget(turnOnButton);
    layoutLEDControl->addWidget(turnOffButton);
    layoutLEDControl->addWidget(captureButton);
    layoutLEDControl->addWidget(startVideoButton);
    layoutLEDControl->addWidget(stopButton);

    // Слайдер яркости
    QLabel *brightnessLabel = new QLabel(tr("Brightness"));
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(0, 4095);
    brightnessSlider->setValue(4095); // Максимальная яркость по умолчанию
    layoutLEDControl->addWidget(brightnessLabel);
    layoutLEDControl->addWidget(brightnessSlider);

    // Слайдеры экспозиции и усиления
    exposureLabel = new QLabel(tr("Exposure: 20 µs"));
    exposureSlider = new QSlider(Qt::Horizontal);
    exposureSlider->setMinimum(0);
    exposureSlider->setMaximum(1000);
    exposureSlider->setValue(0);
    exposureSlider->setTickPosition(QSlider::TicksBelow);
    exposureSlider->setTickInterval(100);

    gainLabel = new QLabel(tr("Gain: 0"));
    gainSlider = new QSlider(Qt::Horizontal);
    gainSlider->setMinimum(0);
    gainSlider->setMaximum(48);
    gainSlider->setValue(0);

    layoutLEDControl->addWidget(exposureLabel);
    layoutLEDControl->addWidget(exposureSlider);
    layoutLEDControl->addWidget(gainLabel);
    layoutLEDControl->addWidget(gainSlider);

    widgetLEDControl->setLayout(layoutLEDControl);
    dockWidget_LEDControl->setWidget(widgetLEDControl);
}

void MainWindow::createHistogramDockWidget()
{
    // Создание док-виджета для отображения гистограммы
    dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
    dockWidget_histogram->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetMovable);
    dockWidget_histogram->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    dockWidget_histogram->setStyleSheet("background-color: rgb(10, 10, 10);");
    // dockWidget_histogram->setFeatures(QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetMovable);
    // dockWidget_histogram->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // dockWidget_histogram->setFloating(true); // Разрешить док-виджету выноситься из окна
    // dockWidget_histogram->setMinimumWidth(200); // Установить минимальную ширину
    // dockWidget_histogram->setMinimumHeight(200); // Установить минимальную высоту
    // dockWidget_histogram->setWindowFlags(Qt::Window);
    addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

    // Инициализация компонентов гистограммы
    chart = new QChart();
    chart->setTitle("Histogram");

    barSet = new QBarSet("Intensity");
    for (int i = 0; i < 256; ++i)
        barSet->append(0);

    barSeries = new QBarSeries();
    barSeries->append(barSet);

    chart->addSeries(barSeries);
    chart->setAnimationOptions(QChart::NoAnimation);

    // Настройка осей
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    QStringList categories;
    for (int i = 0; i < 256; ++i)
        categories << QString::number(i);
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, 1000);
    chart->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    // Создание ChartView и установка его в док-виджет
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    dockWidget_histogram->setWidget(chartView);

    dockWidget_histogram->setStyleSheet("background-color: rgb(10, 10, 10); QChart { background-color: white; } QChartView { background-color: white; } QWidget { background-color: white; }");
}

void MainWindow::updateCameraList()
{
    // Получение списка доступных камер
    auto cameras = cameraGUI.detectCameras();
    cameraComboBox->clear();
    for (const auto &camera : cameras)
    {
        cameraComboBox->addItem(QString::fromStdString(camera));
    }
    spdlog::info("Camera list updated with {} cameras.", cameras.size());
}

void MainWindow::onConnectButtonClicked()
{
    QString selectedCamera = cameraComboBox->currentText();
    if (selectedCamera.isEmpty())
    {
        // QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите камеру.");
        return;
    }

    if (cameraGUI.connectToCamera(selectedCamera.toStdString()))
    {
        // QMessageBox::information(this, "Успех", "Камера успешно подключена.");
        spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
    }
    else
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к камере.");
        spdlog::error("Failed to connect to camera: {}", selectedCamera.toStdString());
    }
}

void MainWindow::onDisconnectButtonClicked()
{
    cameraGUI.disconnectCamera();
    // QMessageBox::information(this, "Информация", "Камера отключена.");
    spdlog::info("Camera disconnected.");
}

void MainWindow::onCaptureButtonClicked()
{
    // Проверка, не запущен ли видеозахват
    if (imageGrabber->isRunning())
    {
        // QMessageBox::warning(this, "Предупреждение", "Видеозахват запущен. Пожалуйста, остановите его перед захватом изображения.");
        return;
    }

    // Проверка подключения камеры
    if (!cameraGUI.isConnected())
    {
        // QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }

    // Захват изображения
    cv::Mat capturedImage = cameraGUI.captureImage();
    if (capturedImage.empty())
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
        spdlog::error("Image capture failed.");
        return;
    }

    // Обновление UI
    updateLabelWithImage(capturedImage);
    updateHistogram(capturedImage);
    spdlog::info("Image captured and displayed.");
}

void MainWindow::onStartVideoButtonClicked()
{
    // Проверка, не запущен ли видеозахват
    if (imageGrabber->isRunning())
    {
        // QMessageBox::information(this, "Информация", "Видеозахват уже запущен.");
        return;
    }

    // Проверка подключения камеры
    if (!cameraGUI.isConnected())
    {
        // QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }

    // Запуск захвата видео
    cameraGUI.startGrabbing();
    imageGrabber->start();
    // QMessageBox::information(this, "Информация", "Видеозахват начат.");
    spdlog::info("Video capture started.");
}

void MainWindow::onStopButtonClicked()
{
    // Проверка, запущен ли видеозахват
    if (!imageGrabber->isRunning())
    {
        // QMessageBox::information(this, "Информация", "Видеозахват не запущен.");
        return;
    }

    // Остановка захвата видео
    imageGrabber->stop();
    imageGrabber->wait();
    cameraGUI.stopGrabbing();
    // QMessageBox::information(this, "Информация", "Видеозахват остановлен.");
    spdlog::info("Video capture stopped.");
}

void MainWindow::handleFrameCaptured(const cv::Mat &frame)
{
    if (!frame.empty())
    {
        updateLabelWithImage(frame);
        updateHistogram(frame);
        spdlog::info("Frame captured and displayed.");
    }
    else
    {
        spdlog::warn("Captured frame is empty.");
    }
}

void MainWindow::updateLabelWithImage(const cv::Mat &mat)
{

    // Нормализуем изображение для отображения, если оно не в 8-битном формате
    // cv::Mat chToDisplay;
    cv::Mat chToDisplay=mat;

    // if (mat.type() != CV_8UC1) {
        // cv::normalize(mat, chToDisplay, 0, 255, cv::NORM_MINMAX, CV_8UC1);
    // } else {
        // chToDisplay = mat;
    // }

    // Конвертируем изображение в формат QImage для отображения в QGraphicsView
    QImage qImage(chToDisplay.data, chToDisplay.cols, chToDisplay.rows, chToDisplay.step, QImage::Format_Grayscale8);
    QPixmap pixmap = QPixmap::fromImage(qImage);



    // QPixmap pixmap = MatToPixmap(mat);
    if (!pixmap.isNull())
    {
        photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    else
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось преобразовать изображение для отображения.");
        spdlog::error("Failed to convert cv::Mat to QPixmap.");
    }
}

QPixmap MainWindow::MatToPixmap(const cv::Mat &src)
{
    QImage::Format format = QImage::Format_Grayscale8;
    int channels = src.channels();
    if (channels == 3)
        format = QImage::Format_RGB888;

    QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
    if (channels == 3)
        img = img.rgbSwapped();

    return QPixmap::fromImage(img.copy());
}

void MainWindow::updateHistogram(const cv::Mat &image)
{
    
    // Нормализуем изображение для отображения, если оно не в 8-битном формате
    cv::Mat chToHist;

    // if (image.type() != CV_8UC1) {
        cv::normalize(image, chToHist, 0, 255, cv::NORM_MINMAX, CV_8UC1);
    // } else {
        // chToHist = image;
    // }

   

    // Конвертация в оттенки серого, если необходимо
    cv::Mat grayImage;
    if (chToHist.channels() == 3)
        cv::cvtColor(chToHist, grayImage, cv::COLOR_BGR2GRAY);
    else
        grayImage = chToHist.clone();

    // Вычисление гистограммы
    int histSize = 256;
    float range[] = {0, 256};
    const float *histRange = {range};
    cv::Mat hist;
    cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

    // Обновление значений бар-сета
    for (int i = 0; i < histSize; ++i)
        barSet->replace(i, hist.at<float>(i));

    // Обновление диапазона оси Y
    double maxVal = 0;
    cv::minMaxLoc(hist, 0, &maxVal);
    QValueAxis *axisY = qobject_cast<QValueAxis *>(chart->axisY());
    if (axisY)
    {
        axisY->setRange(0, maxVal * 1.1); // Немного увеличиваем верхнюю границу
    }
}

void MainWindow::onCaptureAllChannelsButtonClicked()
{
    captureImagesOnAllChannels(NORMAL_CAPTURE_MODE);
}
void MainWindow::onCaptureDarkReferenceButtonClicked()
{
    captureImagesOnAllChannels(DARK_REF_CAPTURE_MODE);
}
void MainWindow::onCaptureWhiteReferenceButtonClicked()
{
    captureImagesOnAllChannels(WHITE_REF_CAPTURE_MODE);
}

void MainWindow::captureImagesOnAllChannels(int captureMode)
{
    if (imageGrabber->isRunning())
    {
        spdlog::warn("ImageGrabber is already running. Stopping it.");
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }


 if (!channelConfig->loadFromFile(configPath))
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
        spdlog::error("Failed to load channel configuration from {}", configPath);
    }
    sortedChannels = {};
    sortedChannels = channelConfig->getChannelsSortedByWavelength();
    // Проверка подключения камеры
    if (!cameraGUI.isConnected())
    {
                spdlog::warn("Camera is not connected.");

        // QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }

    // // Выбор директории для сохранения изображений
    // QString savePath = QFileDialog::getExistingDirectory(this, tr("Select Save Directory"), "", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    // if(savePath.isEmpty()) {
    //     //QMessageBox::information(this, "Информация", "Директория не выбрана.");
    //     return;
    // }

    // Создание уникальной подпапки на основе текущего времени
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");
    uniqueSavePath = IMAGE_DIR "/images_" + timestamp;
    QDir dir;
    if (!dir.mkpath(uniqueSavePath))
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
        spdlog::error("Failed to create directory: {}", uniqueSavePath.toStdString());
        return;
    }

    // Очистка ранее захваченных изображений
    capturedImages= {};
    // Создаем вектор только включенных каналов
    std::vector<Channel> enabledChannels = {};
    for (const auto &channel : sortedChannels)
    {
        if (channel.enable)
            enabledChannels.push_back(channel);
    }
    // Последовательный захват изображений по каналам
    for (const auto &channel : enabledChannels)
    {
        int userChannel = channel.channel_number;

        // // Выбор соответствующей радио-кнопки
        // if (userChannel >= 0 && userChannel < channelRadioButtons.size())
        //     channelRadioButtons[userChannel]->setChecked(true);

        // Включение канала с соответствующей экспозицией

        switch (captureMode)
        {
        case NORMAL_CAPTURE_MODE:
            ledController->enableChannel(userChannel, brightnessSlider->value());

            break;
        case WHITE_REF_CAPTURE_MODE:
            ledController->enableChannel(userChannel, brightnessSlider->value());

            break;
        case DARK_REF_CAPTURE_MODE:
            int brightnessValue = brightnessSlider->value();
            brightnessSlider->setValue(0);
            ledController->enableChannel(userChannel, brightnessSlider->value());
            brightnessSlider->setValue(brightnessValue);

            break;
        }

        // exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
        
        // double exposureSliderValue = exposureToSliderValue(channel.exposure_us);
        // exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
        // exposureSlider->setValue(static_cast<int>(exposureSliderValue)); // Установка значения слайдера освещением->
        // QApplication::processEvents(); // Обработка событий Qt
cameraGUI.setExposure(channel.exposure_us);
        bool exposureSet = false;
for (int i = 0; i < 10; ++i){
    double a = cameraGUI.getExposure();
    if (a == channel.exposure_us){
        exposureSet = true;
        spdlog::info("Exposure successfully set to {}", channel.exposure_us);
        break;
    }
    QThread::msleep(50); // Подождать 20 мс перед повторной проверкой
if (!exposureSet){
    spdlog::warn("Exposure not set correctly. Expected: {}, Got: {}", channel.exposure_us, cameraGUI.getExposure());
}
}





        // Ожидание стабилизации освещения
        // QThread::msleep(channel.exposure_us/1000+150);

        // Захват изображения
        cv::Mat capturedImage = cameraGUI.captureImage();
        if (capturedImage.empty())
        {
            // QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
            spdlog::error("Failed to capture image on channel {}", userChannel);
            ledController->disableChannel(userChannel);
            QApplication::processEvents();
            QThread::msleep(100);
            continue;
        }

        // Обновление UI
        updateLabelWithImage(capturedImage);
        updateHistogram(capturedImage);

        // Добавление изображения в вектор
        capturedImages.push_back(capturedImage.clone());
        spdlog::info("Captured image on channel {}", userChannel);

        // Отключение канала
        ledController->disableChannel(userChannel);
        QApplication::processEvents();

        // Ожидание перед переключением на следующий канал
        QThread::msleep(100);
    }

    // Создание уникального имени для изображения на основе текущего времени
    QString imageFileName;
    switch (captureMode)
    {
    case NORMAL_CAPTURE_MODE:
        imageFileName = QString("image_%1").arg(timestamp);
        break;
    case WHITE_REF_CAPTURE_MODE:
        imageFileName = QString("white_ref_%1").arg(timestamp);
        break;
    case DARK_REF_CAPTURE_MODE:
        imageFileName = QString("dark_ref_%1").arg(timestamp);
        break;
    default:
        break;
    }
    // Запись RAW-файла гиперспектрального изображения
    QString rawFilePath = uniqueSavePath + "/" + imageFileName;
    if (!rawImageWriter->writeRaw(capturedImages, rawFilePath))
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось создать RAW-файл гиперспектрального изображения.");
        return;
    }

    // Подготовка данных для .hdr файла
    HdrData hdrData;

    hdrData.deviceType = "Basler daA1920-160uc";
    hdrData.sensorType = "IMX392";
    hdrData.acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");
    hdrData.samples = capturedImages[0].cols;
    hdrData.lines = capturedImages[0].rows;
    hdrData.bands = static_cast<int>(capturedImages.size());
    hdrData.interleave = "bip";
    hdrData.dataType = 8;                  // Например, 1 для 8-битных целых чисел
    hdrData.byteOrder = 0;                 // 0 для little endian, 1 для big endian
    hdrData.defaultBands = "64, 128, 192"; // Пример

    // Заполнение списка длин волн
    for (const auto &channel : enabledChannels)
    {
        hdrData.wavelengths.push_back(channel.wavelength);
    }

    // Запись .hdr файла
    if (!hdrFileWriter->writeHdr(hdrData, rawFilePath))
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось создать .hdr файл.");
        return;
    }

    // QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
    spdlog::info("Hyperspectral image and .hdr file created successfully at {}", uniqueSavePath.toStdString());
}

void MainWindow::onConnectSerialPortClicked()
{
    QString portName = serialPortComboBox->currentText();
    if (portName.isEmpty())
    {
        // QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
        return;
    }

    if (serialPortManager->connectSerialPort(portName))
    {
        // QMessageBox::information(this, "Успех", "Последовательный порт успешно подключен.");
        spdlog::info("Connected to serial port: {}", portName.toStdString());
    }
    else
    {
        // QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к последовательному порту.");
        spdlog::error("Failed to connect to serial port: {}", portName.toStdString());
    }
}

void MainWindow::onDisconnectSerialPortClicked()
{
    if (serialPortManager->isConnected())
    {
        serialPortManager->disconnectSerialPort();
        // QMessageBox::information(this, "Информация", "Последовательный порт отключен.");
        spdlog::info("Serial port disconnected.");
    }
    else
    {
        // QMessageBox::warning(this, "Предупреждение", "Последовательный порт не подключен.");
    }
}

void MainWindow::updateSerialPortComboBox(const QStringList &ports)
{
    serialPortComboBox->clear();
    serialPortComboBox->addItems(ports);
    spdlog::info("Serial port list updated with {} ports.", ports.size());
}

void MainWindow::onUpdateSerialPortsClicked()
{
    serialPortManager->populateSerialPortList();
}

void MainWindow::onTurnOnButtonClicked()
{
    for (int i = 0; i < channelRadioButtons.size(); ++i)
    {
        if (channelRadioButtons[i]->isChecked())
        {
            ledController->enableChannel(i, brightnessSlider->value());
        }
    }
}

void MainWindow::onTurnOffButtonClicked()
{
    for (int i = 0; i < channelRadioButtons.size(); ++i)
    {
        if (channelRadioButtons[i]->isChecked())
        {
            ledController->disableChannel(i);
        }
    }
}

void MainWindow::onBrightnessSliderValueChanged(int value)
{
    spdlog::info("Brightness set to {}", value);
    // Дополнительные действия при изменении яркости, если необходимо
}

void MainWindow::onExposureSliderValueChanged(int value)
{
    double exposure = sliderValueToExposure(value);
    cameraGUI.setExposure(exposure);
    exposureLabel->setText(formatExposure(exposure));
    spdlog::info("Exposure set to {} µs", exposure);
}

void MainWindow::onGainSliderValueChanged(int value)
{
    cameraGUI.setGain(static_cast<double>(value));
    gainLabel->setText(QString("Gain: %1").arg(value));
    spdlog::info("Gain set to {}", value);
}

double MainWindow::sliderValueToExposure(int sliderValue)
{
    // Логарифмическое преобразование значения слайдера в экспозицию
    double minExposure = 0.02;    // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах

    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);

    double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
    double exposure = std::pow(10.0, logExposure);

    return exposure * 1000; // перевод в микросекунды
}

int MainWindow::exposureToSliderValue(double exposureUs)
{
    // Обратное логарифмическое преобразование экспозиции в значение слайдера
    double minExposure = 0.02;    // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах

    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);
    double logExposure = std::log10(exposureUs / 1000.0); // перевод в миллисекунды

    double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
    return static_cast<int>(sliderVal);
}

QString MainWindow::formatExposure(double exposureUs)
{
    if (exposureUs < 2000.0)
    { // меньше 2 мс
        return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));
    }
    else if (exposureUs < 1000000.0)
    { // от 2 мс до 999 мс
        double exposureMs = exposureUs / 1000.0;
        return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
    }
    else
    { // 1 с и больше
        double exposureS = exposureUs / 1000000.0;
        return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Остановка видеозахвата, если он запущен
    if (imageGrabber->isRunning())
    {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }

    // Отключение последовательного порта, если он открыт
    if (serialPortManager->isConnected())
    {
        serialPortManager->disconnectSerialPort();
    }

    QMainWindow::closeEvent(event);
}

void MainWindow::toggleSerialCameraDock(bool visible)
{
    dockWidget_serialCamera->setVisible(visible);
}

void MainWindow::toggleHistogramDock(bool visible)
{
    dockWidget_histogram->setVisible(visible);
}

void MainWindow::toggleLEDControlDock(bool visible)
{
    dockWidget_LEDControl->setVisible(visible);
}







// void MainWindow::onAnalyzeDriftButtonClicked() {
//     if (capturedImages.empty()) {
//         QMessageBox::warning(this, "No Images", "No images captured to analyze.");
//         return;
//     }

//     std::vector<cv::Mat> Images;
//     for (const auto& image : capturedImages) {
//         cv::Mat normalizedImage;
//         cv::normalize(image, normalizedImage, 0, 255, cv::NORM_MINMAX, CV_8UC1);
//         Images.push_back(normalizedImage);
//     }

//     DriftAnalyzer analyzer;
//     cv::Size patternSize(14, 9); // Размер шахматной доски

//     // Анализ дрифта
//     std::vector<double> drifts = analyzer.analyzeDrift(Images, patternSize);

//     // Проверяем, есть ли корректные результаты
//     if (drifts.empty() || drifts[0] == -1) {
//         QMessageBox::warning(this, "Analysis Failed", "Chessboard corners not found in the reference image.");
//         return;
//     }

//     // Создаём окно DriftWindow и передаём данные
//     DriftWindow* driftWindow = new DriftWindow(this);
//     driftWindow->setDriftData(drifts, analyzer.getDetailedDrift(), Images, patternSize);
//     driftWindow->exec();

//     delete driftWindow;
// }

void MainWindow::onAnalyzeDriftButtonClicked() {
    // Проверяем, есть ли изображения
    if (capturedImages.empty()) {
        QMessageBox::warning(this, "No Images", "No images captured to analyze.");
        return;
    }

    // Нормализуем изображения
    std::vector<cv::Mat> normalizedImages;
    for (const auto& image : capturedImages) {
        if (image.empty()) continue; // Пропускаем пустые изображения
        cv::Mat normalizedImage = image.clone();
        // cv::normalize(image, normalizedImage, 0, 255, cv::NORM_MINMAX, CV_8UC1);
        normalizedImages.push_back(normalizedImage);
    }

    // Проверяем, что после нормализации есть данные
    if (normalizedImages.empty()) {
        QMessageBox::warning(this, "No Valid Images", "No valid images found for analysis.");
        return;
    }

    DriftAnalyzer analyzer;
    cv::Size patternSize(14, 9); // Размер шахматной доски

    // Анализ дрифта
    std::vector<double> drifts = analyzer.analyzeDrift(normalizedImages, patternSize);

    // Проверяем, найдены ли углы на эталонном изображении
    if (drifts.empty() || drifts[8] == -1) {
        // QMessageBox::warning(this, "Analysis Failed", "Chessboard corners not found in the reference image.");
        return;
    }

    // Проверяем, найдены ли углы на остальных изображениях
    bool allChannelsValid = std::all_of(drifts.begin(), drifts.end(), [](double d) { return d != -1; });
    if (!allChannelsValid) {
        // QMessageBox::warning(this, "Partial Analysis", "Corners were not found in some channels. Results may be incomplete.");
    }

    // Создаём окно DriftWindow и передаём данные
    DriftWindow* driftWindow = new DriftWindow(this);
    driftWindow->setDriftData(normalizedImages, patternSize);


    QThread::sleep(2);
    driftWindow->onExportToCSV();

    //  driftWindow->exec();

    /////////////////

    delete driftWindow;
}

void MainWindow::onTakeStatButtonClicked(){
    for (int i = 0; i < 1000; ++i) {
        onCaptureAllChannelsButtonClicked();
        QThread::sleep(10+3);
        onAnalyzeDriftButtonClicked();
        QThread::sleep(10+3);
        
    }
    QMessageBox::information(this, "Success", "All done!");
    spdlog::info("Stat taken. Drift analyzed.");
}
