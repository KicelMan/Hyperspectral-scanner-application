
// // #include "mainwindow.h"
// // #include <QSerialPortInfo>
// // #include <QMessageBox>
// // #include <QDebug>
// // #include <QVBoxLayout>
// // #include <QHBoxLayout>
// // #include <QPushButton>
// // #include <QComboBox>
// // #include <QtConcurrent>


// // MainWindow::MainWindow(QWidget* parent)
// //     : QMainWindow(parent), 
// //     //   serialPort(new QSerialPort(this)), 
// //       serialPortManager(new SerialPortManager(this)),
// //       videoTimer(new QTimer(this)),
// //       imageGrabber(new ImageGrabber(&cameraGUI, this)),
// //       channelConfig(new ChannelConfig())


// // {
// //     // Инициализация канальной маппинга
// //     channelMapping = {
// //         {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
// //         {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
// //         {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
// //         {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
// //     };
// //     std::string configPath =  "O:/Projects/Hyperspectral-scanner-application/resources/channel_config.json"; // Убедитесь, что путь правильный
// //     spdlog::info("Loading channel configuration from {}", configPath);
// //     if (!channelConfig->loadFromFile(configPath)) {
// //         //QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
// //         spdlog::error("Failed to load channel configuration.");
// //         // Вы можете завершить приложение или продолжить без конфигурации
// //     }
// //     sortedChannels = channelConfig->getChannelsSortedByWavelength();

// //     // Создание меню
// //     QMenuBar* menuBarPtr = this->menuBar();
// //     viewMenu = menuBarPtr->addMenu(tr("View"));

// //     // Создание действий для отображения/скрытия док-виджетов
// //     toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
// //     toggleSerialCameraDockAction->setCheckable(true);
// //     toggleSerialCameraDockAction->setChecked(true);

// //     toggleHistogramDockAction = new QAction(tr("Histogram"), this);
// //     toggleHistogramDockAction->setCheckable(true);
// //     toggleHistogramDockAction->setChecked(true);

// //     toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
// //     toggleLEDControlDockAction->setCheckable(true);
// //     toggleLEDControlDockAction->setChecked(true);

// //     // Добавление действий в меню
// //     viewMenu->addAction(toggleSerialCameraDockAction);
// //     viewMenu->addAction(toggleHistogramDockAction);
// //     viewMenu->addAction(toggleLEDControlDockAction);

// //     // Подключение сигналов к слотам
// //     connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
// //     connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
// //     connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

// //     // Создание док-виджетов
// //     // 1. Serial Port and Camera Dock Widget
// //     dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
// //     addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

// //     QWidget* widgetSerialCamera = new QWidget();
// //     QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

// //     // Камера управление
// //     updateCameraButton = new QPushButton(tr("Find Cameras"));
// //     cameraComboBox = new QComboBox();
// //     connectButton = new QPushButton(tr("Connect Camera"));
// //     disconnectButton = new QPushButton(tr("Disconnect Camera"));

// //     // Serial port управление
// //     QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
// //     serialPortComboBox = new QComboBox();
// //     connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
// //     disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

// //     // Sliders для экспозиции и усиления
// //     exposureSlider = new QSlider(Qt::Horizontal);
// //     exposureSlider->setTickPosition(QSlider::TicksBelow);
// //     exposureSlider->setTickInterval(1000); // Настройте в зависимости от масштаба
// //     exposureSlider->setMinimum(0); // Логарифмическая шкала будет обрабатывать значения
// //     exposureSlider->setMaximum(1000);
// //     exposureSlider->setValue(0); // Начальное значение (пример)
// //     exposureLabel = new QLabel(tr("Exposure: 20 µs")); // Начальная метка

// //     gainSlider = new QSlider(Qt::Horizontal);
// //     gainSlider->setMinimum(0);
// //     gainSlider->setMaximum(48);
// //     gainSlider->setValue(0); // Default value
// //     gainLabel = new QLabel(tr("Gain: 0"));

// //     // Кнопки захвата кадров
// //     QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
// //     QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
// //     QPushButton* stopButton = new QPushButton(tr("Stop"));
// //     QPushButton* captureAllChannelsButton = new QPushButton(tr("Capture Images on All Channels"));


// //     // Добавление элементов в макет
    
// //     layoutSerialCamera->addWidget(updateCameraButton);
// //     layoutSerialCamera->addWidget(cameraComboBox);
// //     layoutSerialCamera->addWidget(connectButton);
// //     layoutSerialCamera->addWidget(disconnectButton);
// //     layoutSerialCamera->addSpacing(20);
// //     layoutSerialCamera->addWidget(updateSerialPortsButton);
// //     layoutSerialCamera->addWidget(serialPortComboBox);
// //     layoutSerialCamera->addWidget(connectSerialPortButton);
// //     layoutSerialCamera->addWidget(disconnectSerialPortButton);
// //     layoutSerialCamera->addSpacing(20);
// //     layoutSerialCamera->addWidget(exposureLabel);
// //     layoutSerialCamera->addWidget(exposureSlider);
// //     layoutSerialCamera->addWidget(gainLabel);
// //     layoutSerialCamera->addWidget(gainSlider);
// //     layoutSerialCamera->addWidget(captureButton);
// //     layoutSerialCamera->addWidget(captureAllChannelsButton);
// //     layoutSerialCamera->addWidget(startVideoButton);
// //     layoutSerialCamera->addWidget(stopButton);

// //     widgetSerialCamera->setLayout(layoutSerialCamera);
// //     dockWidget_serialCamera->setWidget(widgetSerialCamera);

// //     // 2. LED Control Dock Widget
// //     dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
// //     addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

// //     QWidget* widgetLEDControl = new QWidget();
// //     QVBoxLayout* layoutLEDControl = new QVBoxLayout();

// //     // Создание радио-кнопок для каналов
// //     // for(int i = 1; i <= 20; ++i) {
// //     //     QRadioButton* radioButton = new QRadioButton(tr("Channel %1").arg(i));
// //     //     layoutLEDControl->addWidget(radioButton);
// //     //     channelRadioButtons.append(radioButton);
// //     // }
// // for(const auto& channel : sortedChannels) {
// //         QRadioButton* radioButton = new QRadioButton(tr("Channel %1 - %2 nm").arg(channel.channel_number).arg(channel.wavelength));
// //         layoutLEDControl->addWidget(radioButton);
// //         channelRadioButtons.append(radioButton);
// //     }
// //     // Кнопки включения и выключения
// //     QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
// //     QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
// //     layoutLEDControl->addWidget(turnOnButton);
// //     layoutLEDControl->addWidget(turnOffButton);

// //     // Слайдер яркости
// //     brightnessSlider = new QSlider(Qt::Horizontal);
// //     brightnessSlider->setRange(0, 4095);
// //     brightnessSlider->setValue(4095); // Default brightness
// //     QLabel* brightnessLabel = new QLabel(tr("Brightness"));
// //     layoutLEDControl->addWidget(brightnessLabel);
// //     layoutLEDControl->addWidget(brightnessSlider);

// //     widgetLEDControl->setLayout(layoutLEDControl);
// //     dockWidget_LEDControl->setWidget(widgetLEDControl);

// //     // 3. Histogram Dock Widget
// //     dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
// //     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

// //     // Инициализация компонентов гистограммы
// //     chart = new QChart();
// //     chart->setTitle("Histogram");

// //     barSet = new QBarSet("Intensity");
// //     for (int i = 0; i < 256; ++i)
// //         barSet->append(0);

// //     barSeries = new QBarSeries();
// //     barSeries->append(barSet);

// //     chart->addSeries(barSeries);
// //     chart->setAnimationOptions(QChart::NoAnimation);

// //     // Настройка осей
// //     QBarCategoryAxis* axisX = new QBarCategoryAxis();
// //     QStringList categories;
// //     for (int i = 0; i < 256; ++i)
// //         categories << QString::number(i);
// //     axisX->append(categories);
// //     chart->addAxis(axisX, Qt::AlignBottom);
// //     barSeries->attachAxis(axisX);

// //     QValueAxis* axisY = new QValueAxis();
// //     axisY->setRange(0, 1000);
// //     chart->addAxis(axisY, Qt::AlignLeft);
// //     barSeries->attachAxis(axisY);

// //     // Создание ChartView и установка его в док-виджет
// //     chartView = new QChartView(chart);
// //     chartView->setRenderHint(QPainter::VerticalSubpixelPositioning);
// //     dockWidget_histogram->setWidget(chartView);

// //     // Создание центрального виджета и photoLabel
// //     QWidget* centralWidget = new QWidget(this);
// //     QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);

// //     // Создание photoLabel
// //     photoLabel = new QLabel(this);
// //     photoLabel->setAlignment(Qt::AlignCenter);
// //     photoLabel->setMinimumSize(400, 300); // Установите минимальные размеры по необходимости

// //     // Добавление photoLabel в центральный макет
// //     centralLayout->addWidget(photoLabel);



// //  // Создание DockWidget для 3D-гистограммы
    

// //     // Получение отсортированного списка каналов
// //     sortedChannels = channelConfig->getChannelsSortedByWavelength();

// //     // Создание радио-кнопок
// //     QWidget* ledControlWidget = new QWidget();
// //     QVBoxLayout* ledLayout = new QVBoxLayout();

// //     for(const auto& channel : sortedChannels) {
// //         QRadioButton* radio = new QRadioButton(QString("Channel %1 - %2 nm").arg(channel.channel_number).arg(channel.wavelength));
// //         ledLayout->addWidget(radio);
// //         channelRadioButtons.push_back(radio);
// //     }
// // ///
// //     // Установка центрального виджета
// //     setCentralWidget(centralWidget);

// //     // Подключение сигналов и слотов
// //     // Image acquisition
// //     connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
// //     connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
// //     connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
// //     connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
// //     connect(captureAllChannelsButton, &QPushButton::clicked, this, &MainWindow::onCaptureAllChannelsButtonClicked);
// //     connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
// //     connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
// //     // Serial port
// //     connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
// //     connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
// //     connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
// //     connect(serialPortManager, &SerialPortManager::serialPortsUpdated, this, &MainWindow::updateSerialPortComboBox);

// //  connect(serialPortManager, &SerialPortManager::portConnected, this, []() {
// //         //QMessageBox::information(nullptr, "Serial Port", "Port connected successfully.");
// //     });
// //     connect(serialPortManager, &SerialPortManager::portDisconnected, this, []() {
// //         //QMessageBox::information(nullptr, "Serial Port", "Port disconnected.");
// //     });




// //     // LED control
// //     connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
// //     connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
// //     connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);

// //     // Exposure and gain
// //     connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
// //     connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

// //     // Подключение сигнала захвата кадра из ImageGrabber к слоту обновления изображения
// //     connect(imageGrabber, &ImageGrabber::frameCaptured, this, &MainWindow::handleFrameCaptured);

// //     // Инициализация виджета гистограммы
// //     // Инициализация списков камер и последовательных портов
// //     updateCameraList();
// //     serialPortManager->populateSerialPortList();

// //     // Инициализация и подключение таймера для видеозахвата (можно удалить, если используете ImageGrabber)
// //     // connect(videoTimer, &QTimer::timeout, this, &MainWindow::captureFrame);



// // }

// // MainWindow::~MainWindow() {
// //     // Остановка видеозахвата, если он запущен
// //     if (imageGrabber->isRunning()) {
// //         imageGrabber->stop();
// //         imageGrabber->wait();
// //         cameraGUI.stopGrabbing();
// //     }

// //     // Закрытие последовательного порта, если открыт
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //     }

// //     delete chartView;
// //     delete chart;
// //     delete barSeries;
// //     delete barSet;
// //     delete dockWidget_histogram;
// //     delete dockWidget_serialCamera;
// //     delete dockWidget_LEDControl;

// //     delete photoLabel;

// //     spdlog::info("MainWindow destroyed.");
// // }

// // void MainWindow::handleFrameCaptured(const cv::Mat& frame) {
// //     if (!frame.empty()) {
// //         updateLabelWithImage(frame);
// //         updateHistogram(frame);
// //     }
// // }



// // void MainWindow::onConnectButtonClicked() {
// //     QString selectedCamera = cameraComboBox->currentText();
// //     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
// //         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
// //     } else {
// //         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
// //     }
// // }

// // void MainWindow::captureFrame() {
// //     if (!cameraGUI.isConnected() || !cameraGUI.isGrabbing()) {
// //         spdlog::warn("Camera not connected or not grabbing.");
// //         videoTimer->stop();
// //         return;
// //     }

// //     cv::Mat frame = cameraGUI.retrieveImage();
// //     if (frame.empty()) {
// //         spdlog::error("Failed to capture frame.");
// //         return;
// //     }

// //     updateLabelWithImage(frame);
// //     updateHistogram(frame);
// // }

// // void MainWindow::updateCameraList() {
// //     auto cameras = cameraGUI.detectCameras();
// //     cameraComboBox->clear();
// //     for (const auto& camera : cameras) {
// //         cameraComboBox->addItem(QString::fromStdString(camera));
// //     }
// //     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// // }

// // void MainWindow::onStartVideoButtonClicked() {
// //     if (imageGrabber->isRunning()) {
// //         spdlog::info("Video capture is already running.");
// //         //QMessageBox::information(this, "Информация", "Видео захват уже запущен.");
// //         return;
// //     }

// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Cannot start video capture.");
// //         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно начать видео захват.");
// //         return;
// //     }

// //     cameraGUI.startGrabbing();
// //     imageGrabber->start();
    
// //     spdlog::info("Video capture started in separate thread.");
// //     //QMessageBox::information(this, "Информация", "Видео захват начат.");
// // }

// // void MainWindow::onStopButtonClicked() {
// //     if (!imageGrabber->isRunning()) {
// //         spdlog::info("Video capture is not running.");
// //         //QMessageBox::information(this, "Информация", "Видео захват не запущен.");
// //         return;
// //     }

// //     imageGrabber->stop();
// //     imageGrabber->wait(); // Ждем завершения потока
// //     cameraGUI.stopGrabbing();
    
// //     spdlog::info("Video capture stopped.");
// //     //QMessageBox::information(this, "Информация", "Видео захват остановлен.");
// // }

// // void MainWindow::onCaptureButtonClicked() {
// //     if (imageGrabber->isRunning()) {
// //         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
// //         //QMessageBox::warning(this, "Предупреждение", "Видео захват запущен. Пожалуйста, остановите его перед захватом изображения.");
// //         return;
// //     }

// //     spdlog::info("Capturing image...");
// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Capture is not possible.");
// //         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Захват изображения невозможен.");
// //         return;
// //     }

// //     cv::Mat capturedImage = cameraGUI.captureImage();
// //     if (capturedImage.empty()) {
// //         spdlog::error("Error: Image capture failed.");
// //         //QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
// //         return;
// //     }

// //     updateLabelWithImage(capturedImage);
// //     updateHistogram(capturedImage);
// //     spdlog::info("Image successfully updated in QLabel.");
// // }

// // void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
// //     QPixmap image = MatToPixmap(mat);
// //     if (!image.isNull()) {
// //         // Обновляем QLabel в основном потоке
// //         photoLabel->setPixmap(image.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
// //     } else {
// //         spdlog::error("Error converting image to QPixmap.");
// //         //QMessageBox::critical(this, "Ошибка", "Ошибка преобразования изображения.");
// //     }
// // }

// // void MainWindow::onCaptureAllChannelsButtonClicked() {
    
// //     // Убедитесь, что камера подключена
// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Cannot capture images.");
// //         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно захватить изображения.");
// //         return;
// //     }

// //     // Создаем новую папку в папке images
// //     QString currentDir = QApplication::applicationDirPath();
// //     QString savePath = currentDir + "/images/";
// //     QDir dir(savePath);
// //     if (!dir.exists()) {
// //         dir.mkpath(savePath);
// //     }
// //     // Создаем новую папку
// //     QString newDirName = QString("images_%1").arg(QDateTime::currentDateTime().toString("ddMMyyyy_hhmmss"));
// //     savePath += newDirName;
// //     dir.mkpath(savePath);

// //     // Захватываем изображения на каждом канале
// //     captureImagesOnAllChannels(savePath);
// // }


// // void MainWindow::captureImagesOnAllChannels(QString& savePath) {
// //     if (sortedChannels.empty()) {
// //         //QMessageBox::warning(this, "Предупреждение", "Нет доступных каналов для захвата.");
// //         return;
// //     }

// //     // Создаем директорию, если она не существует
// //     QDir dir(savePath);
// //     if (!dir.exists()) {
// //         if (!dir.mkpath(savePath)) {
// //             //QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
// //             return;
// //         }
// //     }

// //     // Очищаем вектор перед захватом новых изображений
// //     capturedImages.clear();

// //     // Последовательный захват изображений по увеличению длины волны
// //     for (const auto& channel : sortedChannels) {
// //         int userChannel = channel.channel_number;

// //         // Выбор соответствующей радио-кнопки
// //         if (userChannel >= 0 && userChannel < channelRadioButtons.size()) {
// //             channelRadioButtons[userChannel]->setChecked(true);
// //         }

// //         // Включаем канал с соответствующей экспозицией
// //         enableChannel(userChannel);
// //         cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
// //         exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
// //         QApplication::processEvents(); // Обрабатываем события Qt

// //         // Ждем некоторое время для стабилизации освещения
// //         QThread::msleep(100); // Задержка 100 мс (можно настроить)

// //         // Захватываем изображение
// //         cv::Mat capturedImage = cameraGUI.captureImage();

// //         if (capturedImage.empty()) {
// //             spdlog::error("Failed to capture image on channel {}", userChannel);
// //             //QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
// //             disableChannel(userChannel);
// //             QApplication::processEvents();
// //             QThread::msleep(200); // Задержка перед следующим каналом
// //             continue;
// //         }

// //         // Обновляем интерфейс
// //         updateLabelWithImage(capturedImage);
// //         updateHistogram(capturedImage);

// //         // Добавляем изображение в вектор
// //         capturedImages.push_back(capturedImage.clone());

// //         spdlog::info("Captured image on channel {}", userChannel);

// //         // Выключаем текущий канал
// //         disableChannel(userChannel);
// //         QApplication::processEvents();

// //         // Ждем перед переключением на следующий канал
// //         QThread::msleep(100); // Задержка 100 мс (можно настроить)
// //     }

// //     // Генерируем имя файла гиперспектрального изображения
// //     QDateTime dateTime = QDateTime::currentDateTime();
// //     QString filename = QString("object_%1-%2-%3_%4-%5-%6.raw")
// //         .arg(dateTime.date().year())
// //         .arg(dateTime.date().month(), 2, 10, QLatin1Char('0'))
// //         .arg(dateTime.date().day(), 2, 10, QLatin1Char('0'))
// //         .arg(dateTime.time().hour(), 2, 10, QLatin1Char('0'))
// //         .arg(dateTime.time().minute(), 2, 10, QLatin1Char('0'))
// //         .arg(dateTime.time().second(), 2, 10, QLatin1Char('0'));
// //     QString fullPath = savePath + "/" + filename;

// //     // Создаем гиперспектральное изображение из вектора Mat
// //     createHyperspectralImage(capturedImages, fullPath);

// //     //QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
// // }


// // QPixmap MainWindow::MatToPixmap(cv::Mat src) {
// //     QImage::Format format = QImage::Format_Grayscale8;
// //     int channels = src.channels();
// //     if (channels == 3)
// //         format = QImage::Format_RGB888;
// //     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
// //     if (channels == 3)
// //         img = img.rgbSwapped();
// //     return QPixmap::fromImage(img.copy());
// // }

// // void MainWindow::updateHistogram(const cv::Mat& image) {
// //     // Convert image to grayscale if necessary
// //     cv::Mat grayImage;
// //     if (image.channels() == 3) {
// //         cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
// //     } else {
// //         grayImage = image.clone();
// //     }

// //     // Compute histogram
// //     int histSize = 256;
// //     float range[] = { 0, 256 };
// //     const float* histRange = { range };
// //     cv::Mat hist;
// //     cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

// //     // Update barSet values
// //     for (int i = 0; i < histSize; ++i) {
// //         barSet->replace(i, hist.at<float>(i));
// //     }

// //     // Update Y-axis range
// //     double maxVal = 0;
// //     cv::minMaxLoc(hist, 0, &maxVal);
// //     QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
// //     if (axisY) {
// //         axisY->setRange(0, maxVal * 1.1); // Slightly increase the upper bound
// //     }
// // }

// // void MainWindow::closeEvent(QCloseEvent* event) {
// //     // Остановка видеозахвата, если он запущен
// //     if (imageGrabber->isRunning()) {
// //         imageGrabber->stop();
// //         imageGrabber->wait();
// //         cameraGUI.stopGrabbing();
// //     }

// //     // Закрытие последовательного порта, если открыт
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //     }

// //     QMainWindow::closeEvent(event);
// // }

// // // void MainWindow::populateSerialPortList() {
// // //     serialPortComboBox->clear();
// // //     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
// // //         serialPortComboBox->addItem(info.portName());
// // //     }
// // // }


// // // void MainWindow::onConnectSerialPortClicked() {
// // //     QString portName = serialPortComboBox->currentText();
// // //     if (portName.isEmpty()) {
// // //         spdlog::warn("Select a serial port.");
// // //         //QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
// // //         return;
// // //     }
// // //     serialPort->setPortName(portName);
// // //     serialPort->setBaudRate(QSerialPort::Baud115200);
// // //     serialPort->setDataBits(QSerialPort::Data8);
// // //     serialPort->setParity(QSerialPort::NoParity);
// // //     serialPort->setStopBits(QSerialPort::OneStop);
// // //     if (serialPort->open(QIODevice::ReadWrite)) {
// // //         spdlog::info("Serial port opened.");
// // //         //QMessageBox::information(this, "Успех", "Последовательный порт успешно открыт.");
// // //     } else {
// // //         spdlog::error("Failed to open serial port.");
// // //         //QMessageBox::critical(this, "Ошибка", "Не удалось открыть последовательный порт.");
// // //     }
// // // }



// // void MainWindow::updateSerialPortComboBox(const QStringList& ports) {
// //     serialPortComboBox->clear();           // Очистка текущего списка
// //     serialPortComboBox->addItems(ports);    // Добавление нового списка портов
// // }

// // // Slot for updating serial port list
// // void MainWindow::onUpdateSerialPortsClicked() {
// //     serialPortManager->populateSerialPortList();
// // }

// // // Slot for connecting to the selected serial port
// // void MainWindow::onConnectSerialPortClicked() {
// //     QString portName = serialPortComboBox->currentText();
// //     if (!serialPortManager->connectSerialPort(portName)) {
// //         //QMessageBox::critical(this, "Error", "Failed to connect to serial port.");
// //     }
// // }

// // // Slot for disconnecting from the serial port
// // void MainWindow::onDisconnectSerialPortClicked() {
// //     serialPortManager->disconnectSerialPort();
// // }

// // // void MainWindow::onDisconnectSerialPortClicked() {
// // //     if (serialPort->isOpen()) {
// // //         serialPort->close();
// // //         spdlog::info("Serial port closed.");
// // //         //QMessageBox::information(this, "Информация", "Последовательный порт закрыт.");
// // //     } else {
// // //         spdlog::warn("Serial port not open.");
// // //         //QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
// // //     }
// // // }

// // void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
// //     uint8_t pwmLsb = pwmValue & 0xFF;
// //     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
// //     QByteArray bytesToSend;
// //     bytesToSend.append(0x01);  // Command to turn on channel
// //     bytesToSend.append(channelNumber);
// //     bytesToSend.append(pwmMsb);
// //     bytesToSend.append(pwmLsb);

// //     if (serialPortManager->isConnected()) {
// //         serialPortManager->sendSerialData(bytesToSend);
// //         spdlog::info("Sent command: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
// //     } else {
// //         spdlog::warn("Serial port not open.");
// //         //QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
// //     }
// // }

// // void MainWindow::enableChannel(int userChannel) {
// //     if (channelMapping.contains(userChannel)) {
// //         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
// //         uint16_t pwmValue = brightnessSlider->value();  // Get brightness from slider
// //         sendPwmValueToChannel(realChannel, pwmValue);

// //         // Update UI, e.g., change radio button color
// //         channelRadioButtons[userChannel]->setStyleSheet("background-color: green;");
// //     } else {
// //         spdlog::warn("Invalid user channel number: {}", userChannel);
// //         //QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
// //     }
// // }


// // void MainWindow::disableChannel(int userChannel) {
// //     if (channelMapping.contains(userChannel)) {
// //         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
// //         uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
// //         sendPwmValueToChannel(realChannel, pwmValue);


    
// //      // Update UI, e.g., reset radio button color
// //         channelRadioButtons[userChannel]->setStyleSheet("");
// //     } else {
// //         spdlog::warn("Invalid user channel number: {}", userChannel);
// //         //QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
// //     }
// // }

// // void MainWindow::onTurnOnButtonClicked() {
// //         // disableChannel();

// //     for (int i = 0; i < channelRadioButtons.size(); ++i) {
// //         if (channelRadioButtons[i]->isChecked()) {
// //             enableChannel(i);
// //         }
// //     }
// // }

// // void MainWindow::onTurnOffButtonClicked() {
// //     for (int i = 0; i < channelRadioButtons.size(); ++i) {
// //         if (channelRadioButtons[i]->isChecked()) {
// //             disableChannel(i);
// //         }
// //     }
// // }
// // void MainWindow::onDisconnectButtonClicked() {
// //     cameraGUI.disconnectCamera();
// //     spdlog::info("Camera disconnected.");
// // }

// // // void MainWindow::onUpdateSerialPortsClicked() {
// // //     populateSerialPortList();
// // // }

// // double MainWindow::sliderValueToExposure(int sliderValue) {
// //     // Логарифмическое маппирование: sliderValue от 0 до 1000
// //     // Экспозиция от 50 микросекунд (0.05 ms) до 5000 миллисекунд (5 s)
// //     double minExposure = 0.02; // в миллисекундах
// //     double maxExposure = 10000.0; // в миллисекундах

// //     double logMin = std::log10(minExposure);
// //     double logMax = std::log10(maxExposure);

// //     double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
// //     double exposure = std::pow(10.0, logExposure);

// //     return exposure * 1000; // в миллисекундах
// // }

// // int MainWindow::exposureToSliderValue(double exposure) {
// //     // Обратное логарифмическое маппирование
// //     double minExposure = 0.02; // в миллисекундах
// //     double maxExposure = 10000.0; // в миллисекундах

// //     double logMin = std::log10(minExposure);
// //     double logMax = std::log10(maxExposure);
// //     double logExposure = std::log10(exposure);

// //     double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
// //     return static_cast<int>(sliderVal);
// // }

// // QString MainWindow::formatExposure(double exposureUs) {
// //     if (exposureUs < 2000.0) { // меньше 2 мс
// //         return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));

// //     } else if (exposureUs < 1000000.0) { // от 2 мс до 999 мс
// //         double exposureMs = exposureUs/1000; 
// //         return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
// //     } else { // 1 с и больше
// //         double exposureS = exposureUs / 1000000.0;
// //         return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
// //     }
// // }

// // void MainWindow::onExposureSliderValueChanged(int value) {
// //     double exposure = sliderValueToExposure(value);
// //     cameraGUI.setExposure(exposure);
// //     exposureLabel->setText(formatExposure(exposure));
// //     spdlog::info("Exposure set to {} ms", exposure);
// // }

// // void MainWindow::onGainSliderValueChanged(int value) {
// //     cameraGUI.setGain(static_cast<double>(value));
// //     gainLabel->setText(QString("Gain: %1").arg(value));
// //     spdlog::info("Gain set to {}", value);
// // }

// // void MainWindow::onBrightnessSliderValueChanged(int value) {
// //     spdlog::info("Brightness set to {}", value);
// //     // Optionally, update LED brightness in real-time
// // }

// // void MainWindow::toggleSerialCameraDock(bool visible) {
// //     dockWidget_serialCamera->setVisible(visible);
// // }

// // void MainWindow::toggleHistogramDock(bool visible) {
// //     dockWidget_histogram->setVisible(visible);
// // }

// // void MainWindow::toggleLEDControlDock(bool visible) {
// //     dockWidget_LEDControl->setVisible(visible);
// // }





// // void MainWindow::createHyperspectralImage(const std::vector<cv::Mat>& images, const QString& outputPath) {
// //     if (images.empty()) {
// //         spdlog::error("No images provided for creating hyperspectral image.");
// //         //QMessageBox::critical(this, "Ошибка", "Нет изображений для создания гиперспектрального изображения.");
// //         return;
// //     }

// //     // Проверяем, что все изображения имеют одинаковый размер и тип
// //     cv::Size imageSize = images[0].size();
// //     int type = images[0].type();

// //     for (size_t i = 1; i < images.size(); ++i) {
// //         if (images[i].size() != imageSize || images[i].type() != type) {
// //             spdlog::error("Images have different sizes or types.");
// //             //QMessageBox::critical(this, "Ошибка", "Изображения имеют разные размеры или типы.");
// //             return;
// //         }
// //     }

// //     // Создаем гиперспектральное изображение
// //     // Предполагается, что все изображения одноканальные (градации серого)
// //     // Результат будет иметь тип CV_8UC(numberOfChannels)
// //     int numberOfChannels = static_cast<int>(images.size());
// //     cv::Mat hyperspectralImage(imageSize.height, imageSize.width, CV_8UC(numberOfChannels));

// //     // Заполняем каналы гиперспектрального изображения
// //     for (int i = 0; i < numberOfChannels; ++i) {
// //         std::vector<cv::Mat> channels;
// //         cv::split(hyperspectralImage, channels);
// //         channels[i] = images[i];
// //         cv::merge(channels, hyperspectralImage);
// //     }

// //     // Сохраняем гиперспектральное изображение в RAW формате
// //     std::ofstream outFile(outputPath.toStdString(), std::ios::binary);
// //     if (!outFile) {
// //         spdlog::error("Failed to open output file for hyperspectral image.");
// //         //QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи гиперспектрального изображения.");
// //         return;
// //     }

// //     outFile.write(reinterpret_cast<const char*>(hyperspectralImage.data), hyperspectralImage.total() * hyperspectralImage.elemSize());
// //     outFile.close();

// //     spdlog::info("Hyperspectral image saved to {}", outputPath.toStdString());
// //     //QMessageBox::information(this, "Информация", "Гиперспектральное изображение успешно создано и сохранено.");
// // }






// // void MainWindow::createHdrFile(const QString& outputPath, int samples, int lines, int bands) {
// //     // Шаблон содержимого .hdr файла
// //     QString hdrContent = R"(ENVI
// // description = { Created by Hypech }
// // file type = ENVI

// // Device type: Basler daA1920-160uc
// // Sensor type: IMX392
// // Acquisition time = %1

// // samples = %2
// // lines = %3
// // bands = %4

// // interleave = bip
// // data type = 1
// // byte order = 0
// // default bands = {64, 128, 192}

// // Wavelength = {
// // 395,
// // 400,
// // 420,
// // 458,
// // 475,
// // 500,
// // 590,
// // 610,
// // 645,
// // 680,
// // 700,
// // 730,
// // 750,
// // 780,
// // 800,
// // 830,
// // 860,
// // 880,
// // 920,
// // 975
// // }
// // )";

// //     // Получаем текущее время
// //     QString acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");

// //     // Заполняем шаблон
// //     QString hdrFilled = hdrContent.arg(acquisitionTime).arg(samples).arg(lines).arg(bands);

// //     // Путь для сохранения .hdr файла
// //     QString hdrFilePath = outputPath + ".hdr";

// //     // Записываем содержимое в файл
// //     QFile hdrFile(hdrFilePath);
// //     if (!hdrFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
// //         spdlog::error("Failed to open .hdr file for writing.");
// //         //QMessageBox::critical(this, "Ошибка", "Не удалось открыть .hdr файл для записи.");
// //         return;
// //     }

// //     QTextStream out(&hdrFile);
// //     out << hdrFilled;
// //     hdrFile.close();

// //     spdlog::info(".hdr file saved to {}", hdrFilePath.toStdString());
// //     //QMessageBox::information(this, "Информация", ".hdr файл успешно создан и сохранен.");
// // }

// // src/mainwindow.cpp

// #include "mainwindow.h"
// #include <QSerialPortInfo>
// #include <QMessageBox>
// #include <QVBoxLayout>
// #include <QHBoxLayout>
// #include <QDateTime>
// #include <QDir>
// #include <QFileDialog>

// // Qt Charts
// #include <QtCharts/QBarCategoryAxis>
// #include <QtCharts/QValueAxis>
// #include <QtCharts/QBarSet>
// #include <QtCharts/QBarSeries>
// #include <QtCharts/QChartView>

// // OpenCV
// #include <opencv2/opencv.hpp>

// // Спдлог для логирования
// #include <spdlog/spdlog.h>

// MainWindow::MainWindow(QWidget* parent)
//     : QMainWindow(parent),
//       serialPortManager(new SerialPortManager(this)),
//       imageGrabber(new ImageGrabber(&cameraGUI, this)),
//       channelConfig(new ChannelConfig()),
//       ledController(new LEDController(serialPortManager, this)),
//       rawImageWriter(new RawImageWriter()),
//       hdrFileWriter(new HdrFileWriter())
// {
//     // Инициализация пользовательского интерфейса
//     setupUI();
    
//     // Загрузка конфигурации каналов
//     std::string configPath = "resources/channel_config.json";
//     if (!channelConfig->loadFromFile(configPath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
//         spdlog::error("Failed to load channel configuration from {}", configPath);
//     }
//     sortedChannels = channelConfig->getChannelsSortedByWavelength();
    
//     // Обновление списков камер и последовательных портов
//     updateCameraList();
//     serialPortManager->populateSerialPortList();
    
//     // Подключение сигналов и слотов
//     setupConnections();
    
//     spdlog::info("MainWindow initialized.");
// }

// MainWindow::~MainWindow() {
//     // Остановка видеозахвата, если он запущен
//     if (imageGrabber->isRunning()) {
//         imageGrabber->stop();
//         imageGrabber->wait();
//         cameraGUI.stopGrabbing();
//     }
    
//     // Отключение последовательного порта, если он открыт
//     if(serialPortManager->isConnected()) {
//         serialPortManager->disconnectSerialPort();
//     }
    
//     spdlog::info("MainWindow destroyed.");
// }

// void MainWindow::setupUI() {
//     // Создание центрального виджета и макета
//     QWidget* centralWidget = new QWidget(this);
//     QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);
    
//     // QLabel для отображения изображения
//     photoLabel = new QLabel(this);
//     photoLabel->setAlignment(Qt::AlignCenter);
//     photoLabel->setMinimumSize(800, 600); // Установите минимальные размеры по необходимости
//     centralLayout->addWidget(photoLabel);
    
//     setCentralWidget(centralWidget);
    
//     // Создание меню "View"
//     QMenuBar* menuBarPtr = this->menuBar();
//     viewMenu = menuBarPtr->addMenu(tr("View"));
    
//     // Создание действий для отображения/скрытия док-виджетов
//     toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
//     toggleSerialCameraDockAction->setCheckable(true);
//     toggleSerialCameraDockAction->setChecked(true);
    
//     toggleHistogramDockAction = new QAction(tr("Histogram"), this);
//     toggleHistogramDockAction->setCheckable(true);
//     toggleHistogramDockAction->setChecked(true);
    
//     toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
//     toggleLEDControlDockAction->setCheckable(true);
//     toggleLEDControlDockAction->setChecked(true);
    
//     // Добавление действий в меню
//     viewMenu->addAction(toggleSerialCameraDockAction);
//     viewMenu->addAction(toggleHistogramDockAction);
//     viewMenu->addAction(toggleLEDControlDockAction);
    
//     // Создание док-виджетов
//     createSerialCameraDockWidget();
//     createLEDControlDockWidget();
//     createHistogramDockWidget();
// }

// void MainWindow::setupConnections() {
//     // Подключение сигналов кнопок камеры
//     connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
//     connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
//     connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
//     connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
//     connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
//     connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
//     connect(captureAllChannelsButton, &QPushButton::clicked, this, &MainWindow::onCaptureAllChannelsButtonClicked);
    
//     // Подключение сигналов кнопок последовательного порта
//     connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
//     connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
//     connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
//     connect(serialPortManager, &SerialPortManager::serialPortsUpdated, this, &MainWindow::updateSerialPortComboBox);
//     connect(serialPortManager, &SerialPortManager::portConnected, this, []() {
//         //QMessageBox::information(nullptr, "Serial Port", "Порт успешно подключен.");
//     });
//     connect(serialPortManager, &SerialPortManager::portDisconnected, this, []() {
//         //QMessageBox::information(nullptr, "Serial Port", "Порт отключен.");
//     });
    
//     // Подключение сигналов кнопок управления LED
//     connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
//     connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
//     connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);
    
//     // Подключение сигналов слайдеров экспозиции и усиления
//     connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
//     connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);
    
//     // Подключение сигнала захвата кадра из ImageGrabber
//     connect(imageGrabber, &ImageGrabber::frameCaptured, this, &MainWindow::handleFrameCaptured);
    
//     // Подключение действий меню для отображения/скрытия док-виджетов
//     connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
//     connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
//     connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);
    
//     // Подключение сигналов LEDController для обновления UI
//     connect(ledController, &LEDController::channelEnabled, this, [&](int userChannel){
//         if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
//             channelRadioButtons[userChannel]->setStyleSheet("background-color: green;");
//         }
//     });
//     connect(ledController, &LEDController::channelDisabled, this, [&](int userChannel){
//         if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
//             channelRadioButtons[userChannel]->setStyleSheet("");
//         }
//     });
// }

// void MainWindow::createSerialCameraDockWidget() {
//     // Создание док-виджета для управления камерой и последовательным портом
//     dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
//     addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);
    
//     QWidget* widgetSerialCamera = new QWidget();
//     QVBoxLayout* layoutSerialCamera = new QVBoxLayout();
    
//     // Управление камерой
//     updateCameraButton = new QPushButton(tr("Find Cameras"));
//     cameraComboBox = new QComboBox();
//     connectButton = new QPushButton(tr("Connect Camera"));
//     disconnectButton = new QPushButton(tr("Disconnect Camera"));
    
//     layoutSerialCamera->addWidget(updateCameraButton);
//     layoutSerialCamera->addWidget(cameraComboBox);
//     layoutSerialCamera->addWidget(connectButton);
//     layoutSerialCamera->addWidget(disconnectButton);
    
//     layoutSerialCamera->addSpacing(20);
    
//     // Управление последовательным портом
//     updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
//     serialPortComboBox = new QComboBox();
//     connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
//     disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));
    
//     layoutSerialCamera->addWidget(updateSerialPortsButton);
//     layoutSerialCamera->addWidget(serialPortComboBox);
//     layoutSerialCamera->addWidget(connectSerialPortButton);
//     layoutSerialCamera->addWidget(disconnectSerialPortButton);
    
//     layoutSerialCamera->addSpacing(20);
    
//     // Слайдеры экспозиции и усиления
//     exposureLabel = new QLabel(tr("Exposure: 20 µs"));
//     exposureSlider = new QSlider(Qt::Horizontal);
//     exposureSlider->setMinimum(0);
//     exposureSlider->setMaximum(1000);
//     exposureSlider->setValue(0);
//     exposureSlider->setTickPosition(QSlider::TicksBelow);
//     exposureSlider->setTickInterval(100);
    
//     gainLabel = new QLabel(tr("Gain: 0"));
//     gainSlider = new QSlider(Qt::Horizontal);
//     gainSlider->setMinimum(0);
//     gainSlider->setMaximum(48);
//     gainSlider->setValue(0);
    
//     layoutSerialCamera->addWidget(exposureLabel);
//     layoutSerialCamera->addWidget(exposureSlider);
//     layoutSerialCamera->addWidget(gainLabel);
//     layoutSerialCamera->addWidget(gainSlider);
    
//     layoutSerialCamera->addSpacing(20);
    
//     // Кнопки захвата
//     captureButton = new QPushButton(tr("Capture One Frame"));
//     captureAllChannelsButton = new QPushButton(tr("Capture Images on All Channels"));
//     startVideoButton = new QPushButton(tr("Start Video"));
//     stopButton = new QPushButton(tr("Stop"));
    
//     layoutSerialCamera->addWidget(captureButton);
//     layoutSerialCamera->addWidget(captureAllChannelsButton);
//     layoutSerialCamera->addWidget(startVideoButton);
//     layoutSerialCamera->addWidget(stopButton);
    
//     widgetSerialCamera->setLayout(layoutSerialCamera);
//     dockWidget_serialCamera->setWidget(widgetSerialCamera);
// }

// void MainWindow::createLEDControlDockWidget() {
//     // Создание док-виджета для управления LED
//     dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
//     addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);
    
//     QWidget* widgetLEDControl = new QWidget();
//     QVBoxLayout* layoutLEDControl = new QVBoxLayout();
    
//     // Радио-кнопки для выбора каналов
//     for(const auto& channel : sortedChannels) {
//         QRadioButton* radioButton = new QRadioButton(tr("Channel %1 - %2 nm")
//             .arg(channel.channel_number).arg(channel.wavelength));
//         layoutLEDControl->addWidget(radioButton);
//         channelRadioButtons.append(radioButton);
//     }
    
//     // Кнопки включения и выключения
//     turnOnButton = new QPushButton(tr("Turn On"));
//     turnOffButton = new QPushButton(tr("Turn Off"));
//     layoutLEDControl->addWidget(turnOnButton);
//     layoutLEDControl->addWidget(turnOffButton);
    
//     // Слайдер яркости
//     QLabel* brightnessLabel = new QLabel(tr("Brightness"));
//     brightnessSlider = new QSlider(Qt::Horizontal);
//     brightnessSlider->setRange(0, 4095);
//     brightnessSlider->setValue(4095); // Максимальная яркость по умолчанию
//     layoutLEDControl->addWidget(brightnessLabel);
//     layoutLEDControl->addWidget(brightnessSlider);
    
//     widgetLEDControl->setLayout(layoutLEDControl);
//     dockWidget_LEDControl->setWidget(widgetLEDControl);
// }

// void MainWindow::createHistogramDockWidget() {
//     // Создание док-виджета для отображения гистограммы
//     dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
//     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);
    
//     // Инициализация компонентов гистограммы
//     chart = new QChart();
//     chart->setTitle("Histogram");
    
//     barSet = new QBarSet("Intensity");
//     for(int i = 0; i < 256; ++i)
//         barSet->append(0);
    
//     barSeries = new QBarSeries();
//     barSeries->append(barSet);
    
//     chart->addSeries(barSeries);
//     chart->setAnimationOptions(QChart::NoAnimation);
    
//     // Настройка осей
//     QBarCategoryAxis* axisX = new QBarCategoryAxis();
//     QStringList categories;
//     for(int i = 0; i < 256; ++i)
//         categories << QString::number(i);
//     axisX->append(categories);
//     chart->addAxis(axisX, Qt::AlignBottom);
//     barSeries->attachAxis(axisX);
    
//     QValueAxis* axisY = new QValueAxis();
//     axisY->setRange(0, 1000);
//     chart->addAxis(axisY, Qt::AlignLeft);
//     barSeries->attachAxis(axisY);
    
//     // Создание ChartView и установка его в док-виджет
//     chartView = new QChartView(chart);
//     chartView->setRenderHint(QPainter::Antialiasing);
//     dockWidget_histogram->setWidget(chartView);
// }

// void MainWindow::updateCameraList() {
//     // Получение списка доступных камер
//     auto cameras = cameraGUI.detectCameras();
//     cameraComboBox->clear();
//     for(const auto& camera : cameras) {
//         cameraComboBox->addItem(QString::fromStdString(camera));
//     }
//     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// }

// void MainWindow::onConnectButtonClicked() {
//     QString selectedCamera = cameraComboBox->currentText();
//     if(selectedCamera.isEmpty()) {
//         //QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите камеру.");
//         return;
//     }
    
//     if(cameraGUI.connectToCamera(selectedCamera.toStdString())) {
//         //QMessageBox::information(this, "Успех", "Камера успешно подключена.");
//         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
//     }
//     else {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к камере.");
//         spdlog::error("Failed to connect to camera: {}", selectedCamera.toStdString());
//     }
// }

// void MainWindow::onDisconnectButtonClicked() {
//     cameraGUI.disconnectCamera();
//     //QMessageBox::information(this, "Информация", "Камера отключена.");
//     spdlog::info("Camera disconnected.");
// }

// void MainWindow::onCaptureButtonClicked() {
//     // Проверка, не запущен ли видеозахват
//     if(imageGrabber->isRunning()) {
//         //QMessageBox::warning(this, "Предупреждение", "Видеозахват запущен. Пожалуйста, остановите его перед захватом изображения.");
//         return;
//     }
    
//     // Проверка подключения камеры
//     if(!cameraGUI.isConnected()) {
//         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
//         return;
//     }
    
//     // Захват изображения
//     cv::Mat capturedImage = cameraGUI.captureImage();
//     if(capturedImage.empty()) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
//         spdlog::error("Image capture failed.");
//         return;
//     }
    
//     // Обновление UI
//     updateLabelWithImage(capturedImage);
//     updateHistogram(capturedImage);
//     spdlog::info("Image captured and displayed.");
// }

// void MainWindow::onStartVideoButtonClicked() {
//     // Проверка, не запущен ли видеозахват
//     if(imageGrabber->isRunning()) {
//         //QMessageBox::information(this, "Информация", "Видеозахват уже запущен.");
//         return;
//     }
    
//     // Проверка подключения камеры
//     if(!cameraGUI.isConnected()) {
//         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
//         return;
//     }
    
//     // Запуск захвата видео
//     cameraGUI.startGrabbing();
//     imageGrabber->start();
//     //QMessageBox::information(this, "Информация", "Видеозахват начат.");
//     spdlog::info("Video capture started.");
// }

// void MainWindow::onStopButtonClicked() {
//     // Проверка, запущен ли видеозахват
//     if(!imageGrabber->isRunning()) {
//         //QMessageBox::information(this, "Информация", "Видеозахват не запущен.");
//         return;
//     }
    
//     // Остановка захвата видео
//     imageGrabber->stop();
//     imageGrabber->wait();
//     cameraGUI.stopGrabbing();
//     //QMessageBox::information(this, "Информация", "Видеозахват остановлен.");
//     spdlog::info("Video capture stopped.");
// }

// void MainWindow::handleFrameCaptured(const cv::Mat& frame) {
//     if(!frame.empty()) {
//         updateLabelWithImage(frame);
//         updateHistogram(frame);
//         spdlog::info("Frame captured and displayed.");
//     }
//     else {
//         spdlog::warn("Captured frame is empty.");
//     }
// }

// void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
//     QPixmap pixmap = MatToPixmap(mat);
//     if(!pixmap.isNull()) {
//         photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
//     }
//     else {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось преобразовать изображение для отображения.");
//         spdlog::error("Failed to convert cv::Mat to QPixmap.");
//     }
// }

// QPixmap MainWindow::MatToPixmap(const cv::Mat& src) {
//     QImage::Format format = QImage::Format_Grayscale8;
//     int channels = src.channels();
//     if(channels == 3)
//         format = QImage::Format_RGB888;
    
//     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
//     if(channels == 3)
//         img = img.rgbSwapped();
    
//     return QPixmap::fromImage(img.copy());
// }

// void MainWindow::updateHistogram(const cv::Mat& image) {
//     // Конвертация в оттенки серого, если необходимо
//     cv::Mat grayImage;
//     if(image.channels() == 3)
//         cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
//     else
//         grayImage = image.clone();
    
//     // Вычисление гистограммы
//     int histSize = 256;
//     float range[] = {0, 256};
//     const float* histRange = {range};
//     cv::Mat hist;
//     cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);
    
//     // Обновление значений бар-сета
//     for(int i = 0; i < histSize; ++i)
//         barSet->replace(i, hist.at<float>(i));
    
//     // Обновление диапазона оси Y
//     double maxVal = 0;
//     cv::minMaxLoc(hist, 0, &maxVal);
//     QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
//     if(axisY) {
//         axisY->setRange(0, maxVal * 1.1); // Немного увеличиваем верхнюю границу
//     }
// }

// void MainWindow::onCaptureAllChannelsButtonClicked() {
//     // Проверка подключения камеры
//     if(!cameraGUI.isConnected()) {
//         //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
//         return;
//     }
    
//     // Выбор директории для сохранения изображений
//     QString savePath = QFileDialog::getExistingDirectory(this, tr("Select Save Directory"), "", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
//     if(savePath.isEmpty()) {
//         //QMessageBox::information(this, "Информация", "Директория не выбрана.");
//         return;
//     }
    
//     // Создание уникальной подпапки на основе текущего времени
//     QString timestamp = QDateTime::currentDateTime().toString("ddMMyyyy_hhmmss");
//     QString uniqueSavePath = savePath + "/images_" + timestamp;
//     QDir dir;
//     if(!dir.mkpath(uniqueSavePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
//         spdlog::error("Failed to create directory: {}", uniqueSavePath.toStdString());
//         return;
//     }
    
//     // Очистка ранее захваченных изображений
//     capturedImages.clear();
    
//     // Последовательный захват изображений по каналам
//     for(const auto& channel : sortedChannels) {
//         int userChannel = channel.channel_number;
        
//         // Выбор соответствующей радио-кнопки
//         if(userChannel >=0 && userChannel < channelRadioButtons.size())
//             channelRadioButtons[userChannel]->setChecked(true);
        
//         // Включение канала с соответствующей экспозицией
//         ledController->enableChannel(userChannel, brightnessSlider->value());
//         cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
//         exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
//         QApplication::processEvents(); // Обработка событий Qt
        
//         // Ожидание стабилизации освещения
//         QThread::msleep(100);
        
//         // Захват изображения
//         cv::Mat capturedImage = cameraGUI.captureImage();
//         if(capturedImage.empty()) {
//             //QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             ledController->disableChannel(userChannel);
//             QApplication::processEvents();
//             QThread::msleep(200);
//             continue;
//         }
        
//         // Обновление UI
//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);
        
//         // Добавление изображения в вектор
//         capturedImages.push_back(capturedImage.clone());
//         spdlog::info("Captured image on channel {}", userChannel);
        
//         // Отключение канала
//         ledController->disableChannel(userChannel);
//         QApplication::processEvents();
        
//         // Ожидание перед переключением на следующий канал
//         QThread::msleep(100);
//     }
    
//     // Запись RAW-файла гиперспектрального изображения
//     QString rawFilePath = uniqueSavePath + "/hyperspectral_image.raw";
//     if(!rawImageWriter->writeRaw(capturedImages, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать RAW-файл гиперспектрального изображения.");
//         return;
//     }
    
//     // Подготовка данных для .hdr файла
//     HdrData hdrData;
//     hdrData.deviceType = "Basler daA1920-160uc";
//     hdrData.sensorType = "IMX392";
//     hdrData.acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");
//     hdrData.samples = capturedImages[0].cols;
//     hdrData.lines = capturedImages[0].rows;
//     hdrData.bands = static_cast<int>(capturedImages.size());
//     hdrData.interleave = "bip";
//     hdrData.dataType = 1; // Например, 1 для 8-битных целых чисел
//     hdrData.byteOrder = 0; // 0 для little endian, 1 для big endian
//     hdrData.defaultBands = "64, 128, 192"; // Пример
    
//     // Заполнение списка длин волн
//     for(const auto& channel : sortedChannels) {
//         hdrData.wavelengths.push_back(channel.wavelength);
//     }
    
//     // Запись .hdr файла
//     if(!hdrFileWriter->writeHdr(hdrData, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать .hdr файл.");
//         return;
//     }
    
//     //QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
//     spdlog::info("Hyperspectral image and .hdr file created successfully at {}", uniqueSavePath.toStdString());
// }

// void MainWindow::onConnectSerialPortClicked() {
//     QString portName = serialPortComboBox->currentText();
//     if(portName.isEmpty()) {
//         //QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
//         return;
//     }
    
//     if(serialPortManager->connectSerialPort(portName)) {
//         //QMessageBox::information(this, "Успех", "Последовательный порт успешно подключен.");
//         spdlog::info("Connected to serial port: {}", portName.toStdString());
//     }
//     else {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к последовательному порту.");
//         spdlog::error("Failed to connect to serial port: {}", portName.toStdString());
//     }
// }

// void MainWindow::onDisconnectSerialPortClicked() {
//     if(serialPortManager->isConnected()) {
//         serialPortManager->disconnectSerialPort();
//         //QMessageBox::information(this, "Информация", "Последовательный порт отключен.");
//         spdlog::info("Serial port disconnected.");
//     }
//     else {
//         //QMessageBox::warning(this, "Предупреждение", "Последовательный порт не подключен.");
//     }
// }

// void MainWindow::updateSerialPortComboBox(const QStringList& ports) {
//     serialPortComboBox->clear();
//     serialPortComboBox->addItems(ports);
//     spdlog::info("Serial port list updated with {} ports.", ports.size());
// }

// void MainWindow::onUpdateSerialPortsClicked() {
//     serialPortManager->populateSerialPortList();
// }

// void MainWindow::onTurnOnButtonClicked() {
//     for(int i = 0; i < channelRadioButtons.size(); ++i) {
//         if(channelRadioButtons[i]->isChecked()) {
//             ledController->enableChannel(i, brightnessSlider->value());
//         }
//     }
// }

// void MainWindow::onTurnOffButtonClicked() {
//     for(int i = 0; i < channelRadioButtons.size(); ++i) {
//         if(channelRadioButtons[i]->isChecked()) {
//             ledController->disableChannel(i);
//         }
//     }
// }

// void MainWindow::onBrightnessSliderValueChanged(int value) {
//     spdlog::info("Brightness set to {}", value);
//     // Дополнительные действия при изменении яркости, если необходимо
// }

// void MainWindow::onExposureSliderValueChanged(int value) {
//     double exposure = sliderValueToExposure(value);
//     cameraGUI.setExposure(exposure);
//     exposureLabel->setText(formatExposure(exposure));
//     spdlog::info("Exposure set to {} µs", exposure);
// }

// void MainWindow::onGainSliderValueChanged(int value) {
//     cameraGUI.setGain(static_cast<double>(value));
//     gainLabel->setText(QString("Gain: %1").arg(value));
//     spdlog::info("Gain set to {}", value);
// }

// double MainWindow::sliderValueToExposure(int sliderValue) {
//     // Логарифмическое преобразование значения слайдера в экспозицию
//     double minExposure = 0.02; // в миллисекундах
//     double maxExposure = 10000.0; // в миллисекундах
    
//     double logMin = std::log10(minExposure);
//     double logMax = std::log10(maxExposure);
    
//     double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
//     double exposure = std::pow(10.0, logExposure);
    
//     return exposure * 1000; // перевод в микросекунды
// }

// int MainWindow::exposureToSliderValue(double exposureUs) {
//     // Обратное логарифмическое преобразование экспозиции в значение слайдера
//     double minExposure = 0.02; // в миллисекундах
//     double maxExposure = 10000.0; // в миллисекундах
    
//     double logMin = std::log10(minExposure);
//     double logMax = std::log10(maxExposure);
//     double logExposure = std::log10(exposureUs / 1000.0); // перевод в миллисекунды
    
//     double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
//     return static_cast<int>(sliderVal);
// }

// QString MainWindow::formatExposure(double exposureUs) {
//     if(exposureUs < 2000.0) { // меньше 2 мс
//         return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));
//     }
//     else if(exposureUs < 1000000.0) { // от 2 мс до 999 мс
//         double exposureMs = exposureUs / 1000.0;
//         return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
//     }
//     else { // 1 с и больше
//         double exposureS = exposureUs / 1000000.0;
//         return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
//     }
// }

// void MainWindow::closeEvent(QCloseEvent* event) {
//     // Остановка видеозахвата, если он запущен
//     if(imageGrabber->isRunning()) {
//         imageGrabber->stop();
//         imageGrabber->wait();
//         cameraGUI.stopGrabbing();
//     }
    
//     // Отключение последовательного порта, если он открыт
//     if(serialPortManager->isConnected()) {
//         serialPortManager->disconnectSerialPort();
//     }
    
//     QMainWindow::closeEvent(event);
// }

// void MainWindow::captureImagesOnAllChannels(QString& savePath) {
//     // Проверка наличия доступных каналов
//     if(sortedChannels.empty()) {
//         //QMessageBox::warning(this, "Предупреждение", "Нет доступных каналов для захвата.");
//         return;
//     }

//     // Очистка ранее захваченных изображений
//     capturedImages.clear();

//     // Последовательный захват изображений по каналам
//     for(const auto& channel : sortedChannels) {
//         int userChannel = channel.channel_number;

//         // Выбор соответствующей радио-кнопки
//         if(userChannel >=0 && userChannel < channelRadioButtons.size())
//             channelRadioButtons[userChannel]->setChecked(true);

//         // Включение канала с соответствующей экспозицией
//         ledController->enableChannel(userChannel, brightnessSlider->value());
//         cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
//         exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
//         QApplication::processEvents(); // Обработка событий Qt

//         // Ожидание стабилизации освещения
//         QThread::msleep(100);

//         // Захват изображения
//         cv::Mat capturedImage = cameraGUI.captureImage();
//         if(capturedImage.empty()) {
//             //QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             ledController->disableChannel(userChannel);
//             QApplication::processEvents();
//             QThread::msleep(200);
//             continue;
//         }

//         // Обновление UI
//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);

//         // Добавление изображения в вектор
//         capturedImages.push_back(capturedImage.clone());
//         spdlog::info("Captured image on channel {}", userChannel);

//         // Отключение канала
//         ledController->disableChannel(userChannel);
//         Qt::QApplication::processEvents();

//         // Ожидание перед переключением на следующий канал
//         QThread::msleep(100);
//     }

//     // Запись RAW-файла гиперспектрального изображения
//     QString rawFilePath = savePath + "/hyperspectral_image.raw";
//     if(!rawImageWriter->writeRaw(capturedImages, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать RAW-файл гиперспектрального изображения.");
//         return;
//     }

//     // Подготовка данных для .hdr файла
//     HdrData hdrData;
//     hdrData.deviceType = "Basler daA1920-160uc";
//     hdrData.sensorType = "IMX392";
//     hdrData.acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");
//     hdrData.samples = capturedImages[0].cols;
//     hdrData.lines = capturedImages[0].rows;
//     hdrData.bands = static_cast<int>(capturedImages.size());
//     hdrData.interleave = "bip";
//     hdrData.dataType = 1; // Например, 1 для 8-битных целых чисел
//     hdrData.byteOrder = 0; // 0 для little endian, 1 для big endian
//     hdrData.defaultBands = "64, 128, 192"; // Пример

//     // Заполнение списка длин волн
//     for(const auto& channel : sortedChannels) {
//         hdrData.wavelengths.push_back(channel.wavelength);
//     }

//     // Запись .hdr файла
//     if(!hdrFileWriter->writeHdr(hdrData, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать .hdr файл.");
//         return;
//     }

//     //QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
//     spdlog::info("Hyperspectral image and .hdr file created successfully at {}", savePath.toStdString());
// }
// src/MainWindow.cpp



#define CONFIG_DIR "O:/Projects/Hyperspectral-scanner-application/config"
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
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      serialPortManager(new SerialPortManager(this)),
      imageGrabber(new ImageGrabber(&cameraGUI, this)),
      channelConfig(new ChannelConfig()),
      ledController(new LEDController(serialPortManager, this)),
      rawImageWriter(new RawImageWriter()),
      hdrFileWriter(new HdrFileWriter())
{
    std::string configPath = CONFIG_DIR "/channel_config.json";
    if (!channelConfig->loadFromFile(configPath)) {
        //QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
        spdlog::error("Failed to load channel configuration from {}", configPath);
    }
    sortedChannels = channelConfig->getChannelsSortedByWavelength();
    MainWindow::onUpdateSerialPortsClicked();


    // Инициализация пользовательского интерфейса
    setupUI();
    
    // Загрузка конфигурации каналов
    // Обновление списков камер и последовательных портов
    updateCameraList();
    serialPortManager->populateSerialPortList();
    
    // Подключение сигналов и слотов
    setupConnections();
    
    spdlog::info("MainWindow initialized.");
}

// Деструктор
MainWindow::~MainWindow() {
    // Остановка видеозахвата, если он запущен
    if (imageGrabber->isRunning()) {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }
    
    // Отключение последовательного порта, если он открыт
    if(serialPortManager->isConnected()) {
        serialPortManager->disconnectSerialPort();
    }
    spdlog::info("MainWindow destroyed.");
}

void MainWindow::setupUI() {
    // Создание центрального виджета и макета
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);
    
    // QLabel для отображения изображения
    photoLabel = new QLabel(this);
    photoLabel->setAlignment(Qt::AlignCenter);
    photoLabel->setMinimumSize(800, 600); // Установите минимальные размеры по необходимости
    centralLayout->addWidget(photoLabel);
    
    setCentralWidget(centralWidget);
    
    // Создание меню "View"
    QMenuBar* menuBarPtr = this->menuBar();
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

void MainWindow::setupConnections() {
    // Подключение сигналов кнопок камеры
    connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
    connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
    connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
    connect(captureAllChannelsButton, &QPushButton::clicked, this, &MainWindow::onCaptureAllChannelsButtonClicked);
    
    // Подключение сигналов кнопок последовательного порта
    connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
    connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
    connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
    connect(serialPortManager, &SerialPortManager::serialPortsUpdated, this, &MainWindow::updateSerialPortComboBox);
    connect(serialPortManager, &SerialPortManager::portConnected, this, []() {
        //QMessageBox::information(nullptr, "Serial Port", "Порт успешно подключен.");
    });
    connect(serialPortManager, &SerialPortManager::portDisconnected, this, []() {
        //QMessageBox::information(nullptr, "Serial Port", "Порт отключен.");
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
    
    // Подключение сигналов LEDController для обновления UI
    connect(ledController, &LEDController::channelEnabled, this, [&](int userChannel){
        if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
            // channelRadioButtons[userChannel]->setStyleSheet("background-color:pink;");
        }
    });
    connect(ledController, &LEDController::channelDisabled, this, [&](int userChannel){
        if (userChannel >=0 && userChannel < channelRadioButtons.size()) {
            channelRadioButtons[userChannel]->setStyleSheet("");
        }
    });
}

void MainWindow::createSerialCameraDockWidget() {
    // Создание док-виджета для управления камерой и последовательным портом
    dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
    addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);
    
    QWidget* widgetSerialCamera = new QWidget();
    QVBoxLayout* layoutSerialCamera = new QVBoxLayout();
    
    // Управление камерой
    updateCameraButton = new QPushButton(tr("Find Cameras"));
    cameraComboBox = new QComboBox();
    connectButton = new QPushButton(tr("Connect Camera"));
    disconnectButton = new QPushButton(tr("Disconnect Camera"));
    
    layoutSerialCamera->addWidget(updateCameraButton);
    layoutSerialCamera->addWidget(cameraComboBox);
    layoutSerialCamera->addWidget(connectButton);
    layoutSerialCamera->addWidget(disconnectButton);
    
    layoutSerialCamera->addSpacing(20);
    
    // Управление последовательным портом
    updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
    serialPortComboBox = new QComboBox();
    connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
    disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));
    
    layoutSerialCamera->addWidget(updateSerialPortsButton);
    layoutSerialCamera->addWidget(serialPortComboBox);
    layoutSerialCamera->addWidget(connectSerialPortButton);
    layoutSerialCamera->addWidget(disconnectSerialPortButton);
    
    layoutSerialCamera->addSpacing(20);
    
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
    
    layoutSerialCamera->addWidget(exposureLabel);
    layoutSerialCamera->addWidget(exposureSlider);
    layoutSerialCamera->addWidget(gainLabel);
    layoutSerialCamera->addWidget(gainSlider);
    
    layoutSerialCamera->addSpacing(20);
    
    // Кнопки захвата
    captureButton = new QPushButton(tr("Capture One Frame"));
    captureAllChannelsButton = new QPushButton(tr("Capture Images on All Channels"));
    startVideoButton = new QPushButton(tr("Start Video"));
    stopButton = new QPushButton(tr("Stop"));
    
    layoutSerialCamera->addWidget(captureButton);
    layoutSerialCamera->addWidget(captureAllChannelsButton);
    layoutSerialCamera->addWidget(startVideoButton);
    layoutSerialCamera->addWidget(stopButton);
    
    widgetSerialCamera->setLayout(layoutSerialCamera);
    dockWidget_serialCamera->setWidget(widgetSerialCamera);
}

void MainWindow::createLEDControlDockWidget() {
    // Создание док-виджета для управления LED
    dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
    addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);
    
    QWidget* widgetLEDControl = new QWidget();
    QVBoxLayout* layoutLEDControl = new QVBoxLayout();
    
    // Радио-кнопки для выбора каналов
    for(const auto& channel : sortedChannels) {
        QRadioButton* radioButton = new QRadioButton(tr("Channel %1 - %2 nm")
            .arg(channel.channel_number).arg(channel.wavelength));
        layoutLEDControl->addWidget(radioButton);
        channelRadioButtons.append(radioButton);
    }
    
    // Кнопки включения и выключения
    turnOnButton = new QPushButton(tr("Turn On"));
    turnOffButton = new QPushButton(tr("Turn Off"));
    layoutLEDControl->addWidget(turnOnButton);
    layoutLEDControl->addWidget(turnOffButton);
    
    // Слайдер яркости
    QLabel* brightnessLabel = new QLabel(tr("Brightness"));
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(0, 4095);
    brightnessSlider->setValue(4095); // Максимальная яркость по умолчанию
    layoutLEDControl->addWidget(brightnessLabel);
    layoutLEDControl->addWidget(brightnessSlider);
    
    widgetLEDControl->setLayout(layoutLEDControl);
    dockWidget_LEDControl->setWidget(widgetLEDControl);
}

void MainWindow::createHistogramDockWidget() {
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
    for(int i = 0; i < 256; ++i)
        barSet->append(0);
    
    barSeries = new QBarSeries();
    barSeries->append(barSet);
    
    chart->addSeries(barSeries);
    chart->setAnimationOptions(QChart::NoAnimation);
    
    // Настройка осей
    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    QStringList categories;
    for(int i = 0; i < 256; ++i)
        categories << QString::number(i);
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);
    
    QValueAxis* axisY = new QValueAxis();
    axisY->setRange(0, 1000);
    chart->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);
    
    // Создание ChartView и установка его в док-виджет
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    dockWidget_histogram->setWidget(chartView);

dockWidget_histogram->setStyleSheet("background-color: rgb(10, 10, 10); QChart { background-color: white; } QChartView { background-color: white; } QWidget { background-color: white; }");}

void MainWindow::updateCameraList() {
    // Получение списка доступных камер
    auto cameras = cameraGUI.detectCameras();
    cameraComboBox->clear();
    for(const auto& camera : cameras) {
        cameraComboBox->addItem(QString::fromStdString(camera));
    }
    spdlog::info("Camera list updated with {} cameras.", cameras.size());
}

void MainWindow::onConnectButtonClicked() {
    QString selectedCamera = cameraComboBox->currentText();
    if(selectedCamera.isEmpty()) {
        //QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите камеру.");
        return;
    }
    
    if(cameraGUI.connectToCamera(selectedCamera.toStdString())) {
        //QMessageBox::information(this, "Успех", "Камера успешно подключена.");
        spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
    }
    else {
        //QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к камере.");
        spdlog::error("Failed to connect to camera: {}", selectedCamera.toStdString());
    }
}

void MainWindow::onDisconnectButtonClicked() {
    cameraGUI.disconnectCamera();
    //QMessageBox::information(this, "Информация", "Камера отключена.");
    spdlog::info("Camera disconnected.");
}

void MainWindow::onCaptureButtonClicked() {
    // Проверка, не запущен ли видеозахват
    if(imageGrabber->isRunning()) {
        //QMessageBox::warning(this, "Предупреждение", "Видеозахват запущен. Пожалуйста, остановите его перед захватом изображения.");
        return;
    }
    
    // Проверка подключения камеры
    if(!cameraGUI.isConnected()) {
        //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }
    
    // Захват изображения
    cv::Mat capturedImage = cameraGUI.captureImage();
    if(capturedImage.empty()) {
        //QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
        spdlog::error("Image capture failed.");
        return;
    }
    
    // Обновление UI
    updateLabelWithImage(capturedImage);
    updateHistogram(capturedImage);
    spdlog::info("Image captured and displayed.");
}

void MainWindow::onStartVideoButtonClicked() {
    // Проверка, не запущен ли видеозахват
    if(imageGrabber->isRunning()) {
        //QMessageBox::information(this, "Информация", "Видеозахват уже запущен.");
        return;
    }
    
    // Проверка подключения камеры
    if(!cameraGUI.isConnected()) {
        //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }
    
    // Запуск захвата видео
    cameraGUI.startGrabbing();
    imageGrabber->start();
    //QMessageBox::information(this, "Информация", "Видеозахват начат.");
    spdlog::info("Video capture started.");
}

void MainWindow::onStopButtonClicked() {
    // Проверка, запущен ли видеозахват
    if(!imageGrabber->isRunning()) {
        //QMessageBox::information(this, "Информация", "Видеозахват не запущен.");
        return;
    }
    
    // Остановка захвата видео
    imageGrabber->stop();
    imageGrabber->wait();
    cameraGUI.stopGrabbing();
    //QMessageBox::information(this, "Информация", "Видеозахват остановлен.");
    spdlog::info("Video capture stopped.");
}

void MainWindow::handleFrameCaptured(const cv::Mat& frame) {
    if(!frame.empty()) {
        updateLabelWithImage(frame);
        updateHistogram(frame);
        spdlog::info("Frame captured and displayed.");
    }
    else {
        spdlog::warn("Captured frame is empty.");
    }
}

void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
    QPixmap pixmap = MatToPixmap(mat);
    if(!pixmap.isNull()) {
        photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    else {
        //QMessageBox::critical(this, "Ошибка", "Не удалось преобразовать изображение для отображения.");
        spdlog::error("Failed to convert cv::Mat to QPixmap.");
    }
}

QPixmap MainWindow::MatToPixmap(const cv::Mat& src) {
    QImage::Format format = QImage::Format_Grayscale8;
    int channels = src.channels();
    if(channels == 3)
        format = QImage::Format_RGB888;
    
    QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
    if(channels == 3)
        img = img.rgbSwapped();
    
    return QPixmap::fromImage(img.copy());
}

void MainWindow::updateHistogram(const cv::Mat& image) {
    // Конвертация в оттенки серого, если необходимо
    cv::Mat grayImage;
    if(image.channels() == 3)
        cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
    else
        grayImage = image.clone();
    
    // Вычисление гистограммы
    int histSize = 256;
    float range[] = {0, 256};
    const float* histRange = {range};
    cv::Mat hist;
    cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);
    
    // Обновление значений бар-сета
    for(int i = 0; i < histSize; ++i)
        barSet->replace(i, hist.at<float>(i));
    
    // Обновление диапазона оси Y
    double maxVal = 0;
    cv::minMaxLoc(hist, 0, &maxVal);
    QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
    if(axisY) {
        axisY->setRange(0, maxVal * 1.1); // Немного увеличиваем верхнюю границу
    }
}

void MainWindow::onCaptureAllChannelsButtonClicked() {
    // Проверка подключения камеры
    if(!cameraGUI.isConnected()) {
        //QMessageBox::warning(this, "Предупреждение", "Камера не подключена.");
        return;
    }
    
    // Выбор директории для сохранения изображений
    QString savePath = QFileDialog::getExistingDirectory(this, tr("Select Save Directory"), "", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    if(savePath.isEmpty()) {
        //QMessageBox::information(this, "Информация", "Директория не выбрана.");
        return;
    }
    
    // Создание уникальной подпапки на основе текущего времени
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");
     uniqueSavePath = IMAGE_DIR "/images_" + timestamp;
    QDir dir;
    if(!dir.mkpath(uniqueSavePath)) {
        //QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
        spdlog::error("Failed to create directory: {}", uniqueSavePath.toStdString());
        return;
    }
    
    // Очистка ранее захваченных изображений
    capturedImages.clear();
    
    // Последовательный захват изображений по каналам
    for(const auto& channel : sortedChannels) {
        int userChannel = channel.channel_number;
        
        // Выбор соответствующей радио-кнопки
        if(userChannel >=0 && userChannel < channelRadioButtons.size())
            channelRadioButtons[userChannel]->setChecked(true);
        
        // Включение канала с соответствующей экспозицией
        ledController->enableChannel(userChannel, brightnessSlider->value());
        cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
        exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
        QApplication::processEvents(); // Обработка событий Qt
        
        // Ожидание стабилизации освещения
        QThread::msleep(100);
        
        // Захват изображения
        cv::Mat capturedImage = cameraGUI.captureImage();
        if(capturedImage.empty()) {
            //QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
            spdlog::error("Failed to capture image on channel {}", userChannel);
            ledController->disableChannel(userChannel);
            QApplication::processEvents();
            QThread::msleep(200);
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
    QString imageFileName = QString("image_%1").arg(timestamp);
    // Запись RAW-файла гиперспектрального изображения
    QString rawFilePath = uniqueSavePath + "/" + imageFileName;
    if(!rawImageWriter->writeRaw(capturedImages, rawFilePath)) {
        //QMessageBox::critical(this, "Ошибка", "Не удалось создать RAW-файл гиперспектрального изображения.");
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
    hdrData.dataType = 8; // Например, 1 для 8-битных целых чисел
    hdrData.byteOrder = 0; // 0 для little endian, 1 для big endian
    hdrData.defaultBands = "64, 128, 192"; // Пример
    
    // Заполнение списка длин волн
    for(const auto& channel : sortedChannels) {
        hdrData.wavelengths.push_back(channel.wavelength);
    }
    
    // Запись .hdr файла
    if(!hdrFileWriter->writeHdr(hdrData, rawFilePath)) {
        //QMessageBox::critical(this, "Ошибка", "Не удалось создать .hdr файл.");
        return;
    }
    
    //QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
    spdlog::info("Hyperspectral image and .hdr file created successfully at {}", uniqueSavePath.toStdString());
}

void MainWindow::onConnectSerialPortClicked() {
    QString portName = serialPortComboBox->currentText();
    if(portName.isEmpty()) {
        //QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
        return;
    }
    
    if(serialPortManager->connectSerialPort(portName)) {
        //QMessageBox::information(this, "Успех", "Последовательный порт успешно подключен.");
        spdlog::info("Connected to serial port: {}", portName.toStdString());
    }
    else {
        //QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к последовательному порту.");
        spdlog::error("Failed to connect to serial port: {}", portName.toStdString());
    }
}

void MainWindow::onDisconnectSerialPortClicked() {
    if(serialPortManager->isConnected()) {
        serialPortManager->disconnectSerialPort();
        //QMessageBox::information(this, "Информация", "Последовательный порт отключен.");
        spdlog::info("Serial port disconnected.");
    }
    else {
        //QMessageBox::warning(this, "Предупреждение", "Последовательный порт не подключен.");
    }
}

void MainWindow::updateSerialPortComboBox(const QStringList& ports) {
    serialPortComboBox->clear();
    serialPortComboBox->addItems(ports);
    spdlog::info("Serial port list updated with {} ports.", ports.size());
}

void MainWindow::onUpdateSerialPortsClicked() {
    serialPortManager->populateSerialPortList();
}

void MainWindow::onTurnOnButtonClicked() {
    for(int i = 0; i < channelRadioButtons.size(); ++i) {
        if(channelRadioButtons[i]->isChecked()) {
            ledController->enableChannel(i, brightnessSlider->value());
        }
    }
}

void MainWindow::onTurnOffButtonClicked() {
    for(int i = 0; i < channelRadioButtons.size(); ++i) {
        if(channelRadioButtons[i]->isChecked()) {
            ledController->disableChannel(i);
        }
    }
}

void MainWindow::onBrightnessSliderValueChanged(int value) {
    spdlog::info("Brightness set to {}", value);
    // Дополнительные действия при изменении яркости, если необходимо
}

void MainWindow::onExposureSliderValueChanged(int value) {
    double exposure = sliderValueToExposure(value);
    cameraGUI.setExposure(exposure);
    exposureLabel->setText(formatExposure(exposure));
    spdlog::info("Exposure set to {} µs", exposure);
}

void MainWindow::onGainSliderValueChanged(int value) {
    cameraGUI.setGain(static_cast<double>(value));
    gainLabel->setText(QString("Gain: %1").arg(value));
    spdlog::info("Gain set to {}", value);
}

double MainWindow::sliderValueToExposure(int sliderValue) {
    // Логарифмическое преобразование значения слайдера в экспозицию
    double minExposure = 0.02; // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах
    
    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);
    
    double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
    double exposure = std::pow(10.0, logExposure);
    
    return exposure * 1000; // перевод в микросекунды
}

int MainWindow::exposureToSliderValue(double exposureUs) {
    // Обратное логарифмическое преобразование экспозиции в значение слайдера
    double minExposure = 0.02; // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах
    
    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);
    double logExposure = std::log10(exposureUs / 1000.0); // перевод в миллисекунды
    
    double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
    return static_cast<int>(sliderVal);
}

QString MainWindow::formatExposure(double exposureUs) {
    if(exposureUs < 2000.0) { // меньше 2 мс
        return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));
    }
    else if(exposureUs < 1000000.0) { // от 2 мс до 999 мс
        double exposureMs = exposureUs / 1000.0;
        return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
    }
    else { // 1 с и больше
        double exposureS = exposureUs / 1000000.0;
        return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    // Остановка видеозахвата, если он запущен
    if(imageGrabber->isRunning()) {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }
    
    // Отключение последовательного порта, если он открыт
    if(serialPortManager->isConnected()) {
        serialPortManager->disconnectSerialPort();
    }
    
    QMainWindow::closeEvent(event);
}

// void MainWindow::captureImagesOnAllChannels(QString& savePath) {
//     // Проверка наличия доступных каналов
//     if(sortedChannels.empty()) {
//         //QMessageBox::warning(this, "Предупреждение", "Нет доступных каналов для захвата.");
//         return;
//     }

//     // Очистка ранее захваченных изображений
//     capturedImages.clear();

//     // Последовательный захват изображений по каналам
//     for(const auto& channel : sortedChannels) {
//         int userChannel = channel.channel_number;

//         // Выбор соответствующей радио-кнопки
//         if(userChannel >=0 && userChannel < channelRadioButtons.size())
//             channelRadioButtons[userChannel]->setChecked(true);

//         // Включение канала с соответствующей экспозицией
//         ledController->enableChannel(userChannel, brightnessSlider->value());
//         cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
//         exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
//         QApplication::processEvents(); // Обработка событий Qt

//         // Ожидание стабилизации освещения
//         QThread::msleep(100);

//         // Захват изображения
//         cv::Mat capturedImage = cameraGUI.captureImage();
//         if(capturedImage.empty()) {
//             //QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             ledController->disableChannel(userChannel);
//             QApplication::processEvents();
//             QThread::msleep(200);
//             continue;
//         }

//         // Обновление UI
//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);

//         // Добавление изображения в вектор
//         capturedImages.push_back(capturedImage.clone());
//         spdlog::info("Captured image on channel {}", userChannel);

//         // Отключение канала
//         ledController->disableChannel(userChannel);
//         QApplication::processEvents();

//         // Ожидание перед переключением на следующий канал
//         QThread::msleep(100);
//     }

//     // Запись RAW-файла гиперспектрального изображения
//     QString rawFilePath = uniqueSavePath + "/hyperspectral_image1.raw";
//     if(!rawImageWriter->writeRaw(capturedImages, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать RAW-файл гиперспектрального изображения.");
//         return;
//     }

//     // Подготовка данных для .hdr файла
//     HdrData hdrData;
//     hdrData.deviceType = "Basler daA1920-160uc";
//     hdrData.sensorType = "IMX392";
//     hdrData.acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");
//     hdrData.samples = capturedImages[0].cols;
//     hdrData.lines = capturedImages[0].rows;
//     hdrData.bands = static_cast<int>(capturedImages.size());
//     hdrData.interleave = "bip";
//     hdrData.dataType = 1; // Например, 1 для 8-битных целых чисел
//     hdrData.byteOrder = 0; // 0 для little endian, 1 для big endian
//     hdrData.defaultBands = "64, 128, 192"; // Пример
    
//     // Заполнение списка длин волн
//     for(const auto& channel : sortedChannels) {
//         hdrData.wavelengths.push_back(channel.wavelength);
//     }
    
//     // Запись .hdr файла
//     if(!hdrFileWriter->writeHdr(hdrData, rawFilePath)) {
//         //QMessageBox::critical(this, "Ошибка", "Не удалось создать .hdr файл.");
//         return;
//     }
    
//     //QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
//     spdlog::info("Hyperspectral image and .hdr file created successfully at {}", uniqueSavePath.toStdString());
// }

void MainWindow::toggleSerialCameraDock(bool visible) {
    dockWidget_serialCamera->setVisible(visible);
}

void MainWindow::toggleHistogramDock(bool visible) {
    dockWidget_histogram->setVisible(visible);
}

void MainWindow::toggleLEDControlDock(bool visible) {
    dockWidget_LEDControl->setVisible(visible);
}