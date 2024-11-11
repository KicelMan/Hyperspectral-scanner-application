// // #include "mainwindow.h"
// // #include "ui_mainwindow.h"
// // #include <QSerialPortInfo>
// // #include <QMessageBox>
// // #include <QDebug>
// // #include <QGraphicsScene>
// // #include <QMenuBar>
// // #include <QVBoxLayout>
// // #include <QHBoxLayout>
// // #include <QPushButton>
// // #include <QComboBox>

// // MainWindow::MainWindow(QWidget* parent)
// //     : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(new QSerialPort(this)), videoTimer(new QTimer(this)) {
// //     ui->setupUi(this);
// //     spdlog::info("MainWindow initialized.");

// //     // Initialize channel mapping
// //     channelMapping = {
// //         {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
// //         {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
// //         {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
// //         {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
// //     };

// //     // Create menu bar
// //     QMenuBar* menuBar = this->menuBar();

// //     // Create the "View" menu
// //     viewMenu = menuBar->addMenu(tr("View"));

// //     // Create actions to toggle dock widgets
// //     toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
// //     toggleSerialCameraDockAction->setCheckable(true);
// //     toggleSerialCameraDockAction->setChecked(true);

// //     toggleHistogramDockAction = new QAction(tr("Histogram"), this);
// //     toggleHistogramDockAction->setCheckable(true);
// //     toggleHistogramDockAction->setChecked(true);

// //     toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
// //     toggleLEDControlDockAction->setCheckable(true);
// //     toggleLEDControlDockAction->setChecked(true);

// //     // Add actions to the "View" menu
// //     viewMenu->addAction(toggleSerialCameraDockAction);
// //     viewMenu->addAction(toggleHistogramDockAction);
// //     viewMenu->addAction(toggleLEDControlDockAction);

// //     // Connect the actions to slots
// //     connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
// //     connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
// //     connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

// //     // Create dock widgets
// //     // 1. Serial Port and Camera Dock Widget
// //     dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
// //     addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

// //     QWidget* widgetSerialCamera = new QWidget();
// //     QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

// //     // Camera controls
// //     updateCameraButton = new QPushButton(tr("Find Cameras"));
// //     cameraComboBox = new QComboBox();
// //     connectButton = new QPushButton(tr("Connect Camera"));
// //     disconnectButton = new QPushButton(tr("Disconnect Camera"));

// //     // Serial port controls
// //     QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
// //     serialPortComboBox = new QComboBox();
// //     connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
// //     disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

// //     // Exposure and gain sliders
// //     exposureSlider = new QSlider(Qt::Horizontal);
// //     exposureSlider->setTickPosition(QSlider::TicksBelow);
// //     exposureSlider->setTickInterval(1000); // Можно настроить в зависимости от масштаба
// //     exposureSlider->setMinimum(0.1);
// //     exposureSlider->setMaximum(1000);
// //     exposureSlider->setValue(0.1); // Default value
// //     exposureLabel = new QLabel(tr("Exposure: %1 us").arg(QString::number(20)));
    

// //     gainSlider = new QSlider(Qt::Horizontal);
// //     gainSlider->setMinimum(0);
// //     gainSlider->setMaximum(48);
// //     gainSlider->setValue(0); // Default value
// //     gainLabel = new QLabel(tr("Gain: 0"));

// //     // Frame Capture Buttons
// //     QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
// //     QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
// //     QPushButton* stopButton = new QPushButton(tr("Stop"));

// //     // Add controls to the layout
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
// //     layoutSerialCamera->addWidget(startVideoButton);
// //     layoutSerialCamera->addWidget(stopButton);

// //     widgetSerialCamera->setLayout(layoutSerialCamera);
// //     dockWidget_serialCamera->setWidget(widgetSerialCamera);

// //     // 2. LED Control Dock Widget
// //     dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
// //     addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

// //     QWidget* widgetLEDControl = new QWidget();
// //     QVBoxLayout* layoutLEDControl = new QVBoxLayout();

// //     QRadioButton* radioButton_1;
// //     radioButton_1 = new QRadioButton();
// //     QRadioButton* radioButton_2;
// //     radioButton_2 = new QRadioButton();
// //     QRadioButton* radioButton_3;
// //     radioButton_3 = new QRadioButton();
// //     QRadioButton* radioButton_4;
// //     radioButton_4 = new QRadioButton();
// //     QRadioButton* radioButton_5;
// //     radioButton_5 = new QRadioButton();
// //     QRadioButton* radioButton_6;
// //     radioButton_6 = new QRadioButton();
// //     QRadioButton* radioButton_7;
// //     radioButton_7 = new QRadioButton();
// //     QRadioButton* radioButton_8;
// //     radioButton_8 = new QRadioButton();
// //     QRadioButton* radioButton_9;
// //     radioButton_9 = new QRadioButton();
// //     QRadioButton* radioButton_10;
// //     radioButton_10 = new QRadioButton();
// //     QRadioButton* radioButton_11;
// //     radioButton_11 = new QRadioButton();
// //     QRadioButton* radioButton_12;
// //     radioButton_12 = new QRadioButton();
// //     QRadioButton* radioButton_13;
// //     radioButton_13 = new QRadioButton();
// //     QRadioButton* radioButton_14;
// //     radioButton_14 = new QRadioButton();
// //     QRadioButton* radioButton_15;
// //     radioButton_15 = new QRadioButton();
// //     QRadioButton* radioButton_16;
// //     radioButton_16 = new QRadioButton();
// //     QRadioButton* radioButton_17;
// //     radioButton_17 = new QRadioButton();
// //     QRadioButton* radioButton_18;
// //     radioButton_18 = new QRadioButton();
// //     QRadioButton* radioButton_19;
// //     radioButton_19 = new QRadioButton();
// //     QRadioButton* radioButton_20;
// //     radioButton_20 = new QRadioButton();

// //     // Create the radio buttons for the channels
// //     channelRadioButtons = {
// //         radioButton_1,
// //         radioButton_2,
// //         radioButton_3,
// //         radioButton_4,
// //         radioButton_5,
// //         radioButton_6,
// //         radioButton_7,
// //         radioButton_8,
// //         radioButton_9,
// //         radioButton_10,
// //         radioButton_11,
// //         radioButton_12,
// //         radioButton_13,
// //         radioButton_14,
// //         radioButton_15,
// //         radioButton_16,
// //         radioButton_17,
// //         radioButton_18,
// //         radioButton_19,
// //         radioButton_20
// //     };

// //     // Add radio buttons to the layout
// //     for(auto& radioButton : channelRadioButtons) {
// //         layoutLEDControl->addWidget(radioButton);
// //     }

// //     // Add turn on and turn off buttons
// //     QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
// //     QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
// //     layoutLEDControl->addWidget(turnOnButton);
// //     layoutLEDControl->addWidget(turnOffButton);

// //     // Brightness slider
// //     brightnessSlider = new QSlider(Qt::Horizontal);
// //     brightnessSlider->setRange(0, 1000);
// //     brightnessSlider->setValue(500); // Default brightness
// //     QLabel* brightnessLabel = new QLabel(tr("Brightness"));
// //     layoutLEDControl->addWidget(brightnessLabel);
// //     layoutLEDControl->addWidget(brightnessSlider);

// //     widgetLEDControl->setLayout(layoutLEDControl);
// //     dockWidget_LEDControl->setWidget(widgetLEDControl);

// //     // 3. Histogram Dock Widget
// //     dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
// //     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

// //     // Initialize histogram components
// //     chart = new QChart();
// //     chart->setTitle("Histogram");

// //     barSet = new QBarSet("Intensity");
// //     for (int i = 0; i < 256; ++i)
// //         barSet->append(0);

// //     barSeries = new QBarSeries();
// //     barSeries->append(barSet);

// //     chart->addSeries(barSeries);
// //     chart->setAnimationOptions(QChart::NoAnimation);

// //     // Set up axes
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

// //     // Create chart view and set it in the dock widget
// //     chartView = new QChartView(chart);
// //     chartView ->chart()->setTheme(QChart::ChartThemeDark);
// //     chartView->setRenderHint(QPainter::Antialiasing);
// //     dockWidget_histogram->setWidget(chartView);

// //     // Setup central widget (e.g., image display)
// //     ui->photoLabel->setAlignment(Qt::AlignCenter);

// //     // Connect signals and slots
// //     // Image acquisition
// //     connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
// //     connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
// //     connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
// //     connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
// //     connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
// //     connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);

// //     // Serial port
// //     connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
// //     connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
// //     connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);

// //     // LED control
// //     connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
// //     connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
// //     connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);

// //     // Exposure and gain
// //     connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
// //     connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

// //     // Initialize camera and serial port lists
// //     updateCameraList();
// //     populateSerialPortList();

// //     // Initialize and connect the video timer
// //     connect(videoTimer, &QTimer::timeout, this, &MainWindow::captureFrame);
// // }

// // MainWindow::~MainWindow() {
// //     // Stop video capture if running
// //     if (videoTimer->isActive()) {
// //         videoTimer->stop();
// //         cameraGUI.stopGrabbing();
// //     }

// //     // Close serial port if open
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //     }

// //     delete ui;
// //     spdlog::info("MainWindow destroyed.");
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
// //         updateHistogram(frame);

// // }


// // void MainWindow::updateCameraList() {
// //     auto cameras = cameraGUI.detectCameras();
// // cameraComboBox->clear();
// //     for (const auto& camera : cameras) {
// //         cameraComboBox->addItem(QString::fromStdString(camera));
// //     }
// //     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// // }

// // void MainWindow::onStartVideoButtonClicked() {
// //     if (videoTimer->isActive()) {
// //         spdlog::info("Video capture is already running.");
// //         QMessageBox::information(this, "Информация", "Видео захват уже запущен.");
// //         return;
// //     }

// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Cannot start video capture.");
// //         QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно начать видео захват.");
// //         return;
// //     }

// //     cameraGUI.startGrabbing();
// //     videoTimer->start(50); // ~33 FPS
// //     spdlog::info("Video capture started using QTimer.");
// //     QMessageBox::information(this, "Информация", "Видео захват начат.");
// // }

// // void MainWindow::onStopButtonClicked() {
// //     if (!videoTimer->isActive()) {
// //         spdlog::info("Video capture is not running.");
// //         QMessageBox::information(this, "Информация", "Видео захват не запущен.");
// //         return;
// //     }

// //     videoTimer->stop();
// //     cameraGUI.stopGrabbing();
// //     spdlog::info("Video capture stopped.");
// //     QMessageBox::information(this, "Информация", "Видео захват остановлен.");
// // }

// // void MainWindow::onCaptureButtonClicked() {
// //     if (videoTimer->isActive()) {
// //         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
// //         QMessageBox::warning(this, "Предупреждение", "Видео захват запущен. Пожалуйста, остановите его перед захватом изображения.");
// //         return;
// //     }

// //     spdlog::info("Capturing image...");
// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Capture is not possible.");
// //         QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Захват изображения невозможен.");
// //         return;
// //     }

// //     cv::Mat capturedImage = cameraGUI.captureImage();
// //     if (capturedImage.empty()) {
// //         spdlog::error("Error: Image capture failed.");
// //         QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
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
// //         ui->photoLabel->setPixmap(image.scaled(ui->photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
// //     } else {
// //         spdlog::error("Error converting image to QPixmap.");
// //         QMessageBox::critical(this, "Ошибка", "Ошибка преобразования изображения.");
// //     }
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
// //     // Stop video capture if running
// //     if (videoTimer->isActive()) {
// //         videoTimer->stop();
// //         cameraGUI.stopGrabbing();
// //     }

// //     // Close serial port if open
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //     }

// //     QMainWindow::closeEvent(event);
// // }

// // void MainWindow::populateSerialPortList() {
// //     serialPortComboBox->clear();
// //     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
// //         serialPortComboBox->addItem(info.portName());
// //     }
// // }
// // void MainWindow::onDisconnectButtonClicked() {
// //     cameraGUI.disconnectCamera();
// //     spdlog::info("Camera disconnected.");
// // }
// // void MainWindow::onConnectSerialPortClicked() {
// //     QString portName = serialPortComboBox->currentText();
// //     if (portName.isEmpty()) {
// //         spdlog::warn("Select a serial port.");
// //         QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
// //         return;
// //     }
// //     serialPort->setPortName(portName);
// //     serialPort->setBaudRate(QSerialPort::Baud115200);
// //     serialPort->setDataBits(QSerialPort::Data8);
// //     serialPort->setParity(QSerialPort::NoParity);
// //     serialPort->setStopBits(QSerialPort::OneStop);
// //     if (serialPort->open(QIODevice::ReadWrite)) {
// //         spdlog::info("Serial port opened.");
// //         QMessageBox::information(this, "Успех", "Последовательный порт успешно открыт.");
// //     } else {
// //         spdlog::error("Failed to open serial port.");
// //         QMessageBox::critical(this, "Ошибка", "Не удалось открыть последовательный порт.");
// //     }
// // }

// // void MainWindow::onDisconnectSerialPortClicked() {
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //         spdlog::info("Serial port closed.");
// //         QMessageBox::information(this, "Информация", "Последовательный порт закрыт.");
// //     } else {
// //         spdlog::warn("Serial port not open.");
// //         QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
// //     }
// // }

// // void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
// //     uint8_t pwmLsb = pwmValue & 0xFF;
// //     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
// //     QByteArray bytesToSend;
// //     bytesToSend.append(0x01);  // Command to turn on channel
// //     bytesToSend.append(channelNumber);
// //     bytesToSend.append(pwmMsb);
// //     bytesToSend.append(pwmLsb);

// //     if (serialPort->isOpen()) {
// //         serialPort->write(bytesToSend);
// //         serialPort->flush();
// //         spdlog::info("Sent command: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
// //     } else {
// //         spdlog::warn("Serial port not open.");
// //         QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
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
// //         QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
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


// // void MainWindow::disableChannel(int userChannel) {
// //     if (channelMapping.contains(userChannel)) {
// //         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
// //         uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
// //         sendPwmValueToChannel(realChannel, pwmValue);

// //         // Update UI, e.g., reset radio button color
// //         channelRadioButtons[userChannel]->setStyleSheet("");
// //     } else {
// //         spdlog::warn("Invalid user channel number: {}", userChannel);
// //         QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
// //     }
// // }

// // void MainWindow::onTurnOnButtonClicked() {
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

// // void MainWindow::onUpdateSerialPortsClicked() {
// //     populateSerialPortList();
// // }

// // // void MainWindow::onExposureSliderValueChanged(int value) {
// // //     cameraGUI.setExposure(static_cast<double>(value));
// // //     exposureLabel->setText(QString("Exposure: %1").arg(value));
// // //     spdlog::info("Exposure set to {}", value);
// // // }



// // // void MainWindow::onExposureSliderValueChanged(int value) {
// // //     double exposure = sliderValueToExposure(value);
// // //     cameraGUI.setExposure(exposure);
// // //     exposureLabel->setText(QString("Exposure: %1 ms").arg(QString::number(exposure, 'f', 2)));
// // //     spdlog::info("Exposure set to {} ms", exposure);
// // // }
// // void MainWindow::onExposureSliderValueChanged(int value) {
// //     double exposure = sliderValueToExposure(value);
// //     cameraGUI.setExposure(exposure);
// //     exposureLabel->setText(formatExposure(exposure));
// //     spdlog::info("Exposure set to {} ms", exposure);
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



// // double MainWindow::sliderValueToExposure(int sliderValue) {
// //     // Логарифмическое маппирование: sliderValue от 0 до 1000
// //     // Экспозиция от 50 микросекунд (0.05 ms) до 5000 миллисекунд (5 s)
// //     double minExposure = 0.02; // в миллисекундах
// //     double maxExposure = 10000.0; // в миллисекундах

// //     double logMin = std::log10(minExposure);
// //     double logMax = std::log10(maxExposure);

// //     double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
// //     double exposure = std::pow(10.0, logExposure);

// //     return exposure*1000; // в миллисекундах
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
// #include "mainwindow.h"
// #include <QSerialPortInfo>
// #include <QMessageBox>
// #include <QDebug>
// #include <QVBoxLayout>
// #include <QHBoxLayout>
// #include <QPushButton>
// #include <QComboBox>

// MainWindow::MainWindow(QWidget* parent)
//     : QMainWindow(parent), 
//       serialPort(new QSerialPort(this)), 
//       videoTimer(new QTimer(this)),
//       imageGrabber(new ImageGrabber(&cameraGUI, this))

// {
//     // Инициализация канальной маппинга
//     channelMapping = {
//         {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
//         {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
//         {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
//         {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
//     };

//     // Создание меню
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

//     // Подключение сигналов к слотам
//     connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
//     connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
//     connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

//     // Создание док-виджетов
//     // 1. Serial Port and Camera Dock Widget
//     dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
//     addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

//     QWidget* widgetSerialCamera = new QWidget();
//     QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

//     // Камера управление
//     updateCameraButton = new QPushButton(tr("Find Cameras"));
//     cameraComboBox = new QComboBox();
//     connectButton = new QPushButton(tr("Connect Camera"));
//     disconnectButton = new QPushButton(tr("Disconnect Camera"));

//     // Serial port управление
//     QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
//     serialPortComboBox = new QComboBox();
//     connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
//     disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

//     // Sliders для экспозиции и усиления
//     exposureSlider = new QSlider(Qt::Horizontal);
//     exposureSlider->setTickPosition(QSlider::TicksBelow);
//     exposureSlider->setTickInterval(1000); // Настройте в зависимости от масштаба
//     exposureSlider->setMinimum(0); // Логарифмическая шкала будет обрабатывать значения
//     exposureSlider->setMaximum(1000);
//     exposureSlider->setValue(0); // Начальное значение (пример)
//     exposureLabel = new QLabel(tr("Exposure: %1 us").arg(QString::number(20)));

//     gainSlider = new QSlider(Qt::Horizontal);
//     gainSlider->setMinimum(0);
//     gainSlider->setMaximum(48);
//     gainSlider->setValue(0); // Default value
//     gainLabel = new QLabel(tr("Gain: 0"));

//     // Кнопки захвата кадров
//     QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
//     QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
//     QPushButton* stopButton = new QPushButton(tr("Stop"));

//     // Добавление элементов в макет
//     layoutSerialCamera->addWidget(updateCameraButton);
//     layoutSerialCamera->addWidget(cameraComboBox);
//     layoutSerialCamera->addWidget(connectButton);
//     layoutSerialCamera->addWidget(disconnectButton);
//     layoutSerialCamera->addSpacing(20);
//     layoutSerialCamera->addWidget(updateSerialPortsButton);
//     layoutSerialCamera->addWidget(serialPortComboBox);
//     layoutSerialCamera->addWidget(connectSerialPortButton);
//     layoutSerialCamera->addWidget(disconnectSerialPortButton);
//     layoutSerialCamera->addSpacing(20);
//     layoutSerialCamera->addWidget(exposureLabel);
//     layoutSerialCamera->addWidget(exposureSlider);
//     layoutSerialCamera->addWidget(gainLabel);
//     layoutSerialCamera->addWidget(gainSlider);
//     layoutSerialCamera->addWidget(captureButton);
//     layoutSerialCamera->addWidget(startVideoButton);
//     layoutSerialCamera->addWidget(stopButton);

//     widgetSerialCamera->setLayout(layoutSerialCamera);
//     dockWidget_serialCamera->setWidget(widgetSerialCamera);

//     // 2. LED Control Dock Widget
//     dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
//     addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

//     QWidget* widgetLEDControl = new QWidget();
//     QVBoxLayout* layoutLEDControl = new QVBoxLayout();

//     // Создание радио-кнопок для каналов
//     for(int i = 1; i <= 20; ++i) {
//         QRadioButton* radioButton = new QRadioButton(tr("Channel %1").arg(i));
//         layoutLEDControl->addWidget(radioButton);
//         channelRadioButtons.append(radioButton);
//     }

//     // Кнопки включения и выключения
//     QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
//     QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
//     layoutLEDControl->addWidget(turnOnButton);
//     layoutLEDControl->addWidget(turnOffButton);

//     // Слайдер яркости
//     brightnessSlider = new QSlider(Qt::Horizontal);
//     brightnessSlider->setRange(0, 1000);
//     brightnessSlider->setValue(500); // Default brightness
//     QLabel* brightnessLabel = new QLabel(tr("Brightness"));
//     layoutLEDControl->addWidget(brightnessLabel);
//     layoutLEDControl->addWidget(brightnessSlider);

//     widgetLEDControl->setLayout(layoutLEDControl);
//     dockWidget_LEDControl->setWidget(widgetLEDControl);

//     // 3. Histogram Dock Widget
//     dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
//     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

//     // Инициализация компонентов гистограммы
//     chart = new QChart();
//     chart->setTitle("Histogram");

//     barSet = new QBarSet("Intensity");
//     for (int i = 0; i < 256; ++i)
//         barSet->append(0);

//     barSeries = new QBarSeries();
//     barSeries->append(barSet);

//     chart->addSeries(barSeries);
//     chart->setAnimationOptions(QChart::NoAnimation);

//     // Настройка осей
//     QBarCategoryAxis* axisX = new QBarCategoryAxis();
//     QStringList categories;
//     for (int i = 0; i < 256; ++i)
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

//     // Создание центрального виджета и photoLabel
//     QWidget* centralWidget = new QWidget(this);
//     QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);

//     // Создание photoLabel
//     photoLabel = new QLabel(this);
//     photoLabel->setAlignment(Qt::AlignCenter);
//     photoLabel->setMinimumSize(400, 300); // Установите минимальные размеры по необходимости

//     // Добавление photoLabel в центральный макет
//     centralLayout->addWidget(photoLabel);

//     // Установка центрального виджета
//     setCentralWidget(centralWidget);

//     // Подключение сигналов и слотов
//     // Image acquisition
//     connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
//     connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
//     connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
//     connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
//     connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
//     connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
//     // Serial port
//     connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
//     connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
//     connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);

//     // LED control
//     connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
//     connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
//     connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);

//     // Exposure and gain
//     connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
//     connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

//     // Инициализация списков камер и последовательных портов
//     updateCameraList();
//     populateSerialPortList();

//     // Инициализация и подключение таймера для видеозахвата
//     connect(videoTimer, &QTimer::timeout, this, &MainWindow::captureFrame);
//     connect(imageGrabber, &ImageGrabber::frameCaptured, this, &MainWindow::updateLabelWithImage);

// }

// MainWindow::~MainWindow() {
//     // Остановка видеозахвата, если он запущен
//     if (videoTimer->isActive()) {
//         videoTimer->stop();
//         cameraGUI.stopGrabbing();
//     }

//     // Закрытие последовательного порта, если открыт
//     if (serialPort->isOpen()) {
//         serialPort->close();
//     }

//     delete chartView;
//     delete chart;
//     delete barSeries;
//     delete barSet;
//     delete dockWidget_histogram;
//     delete dockWidget_serialCamera;
//     delete dockWidget_LEDControl;

//     delete photoLabel;

//     spdlog::info("MainWindow destroyed.");
// }
// void MainWindow::onConnectButtonClicked() {
//     QString selectedCamera = cameraComboBox->currentText();
//     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
//         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
//     } else {
//         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
//     }
// }
// void MainWindow::captureFrame() {
//     if (!cameraGUI.isConnected() || !cameraGUI.isGrabbing()) {
//         spdlog::warn("Camera not connected or not grabbing.");
//         videoTimer->stop();
//         return;
//     }

//     cv::Mat frame = cameraGUI.retrieveImage();
//     if (frame.empty()) {
//         spdlog::error("Failed to capture frame.");
//         return;
//     }

//     updateLabelWithImage(frame);
//     updateHistogram(frame);
// }

// void MainWindow::updateCameraList() {
//     auto cameras = cameraGUI.detectCameras();
//     cameraComboBox->clear();
//     for (const auto& camera : cameras) {
//         cameraComboBox->addItem(QString::fromStdString(camera));
//     }
//     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// }

// // void MainWindow::onStartVideoButtonClicked() {
// //     if (videoTimer->isActive()) {
// //         spdlog::info("Video capture is already running.");
// //         QMessageBox::information(this, "Информация", "Видео захват уже запущен.");
// //         return;
// //     }

// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Cannot start video capture.");
// //         QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно начать видео захват.");
// //         return;
// //     }

// //     cameraGUI.startGrabbing();
// //     videoTimer->start(50);
// //     spdlog::info("Video capture started using QTimer.");
// //     QMessageBox::information(this, "Информация", "Видео захват начат.");
// // }

// void MainWindow::onStartVideoButtonClicked() {
//     if (imageGrabber->isRunning()) {
//         spdlog::info("Video capture is already running.");
//         QMessageBox::information(this, "Информация", "Видео захват уже запущен.");
//         return;
//     }

//     if (!cameraGUI.isConnected()) {
//         spdlog::warn("Camera is not connected. Cannot start video capture.");
//         QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно начать видео захват.");
//         return;
//     }

//     cameraGUI.startGrabbing();
//     imageGrabber->start();
    
//     spdlog::info("Video capture started in separate thread.");
//     QMessageBox::information(this, "Информация", "Видео захват начат.");
// }


// // void MainWindow::onStopButtonClicked() {
// //     if (!videoTimer->isActive()) {
// //         spdlog::info("Video capture is not running.");
// //         QMessageBox::information(this, "Информация", "Видео захват не запущен.");
// //         return;
// //     }

// //     videoTimer->stop();
// //     cameraGUI.stopGrabbing();
// //     spdlog::info("Video capture stopped.");
// //     QMessageBox::information(this, "Информация", "Видео захват остановлен.");
// // }

// void MainWindow::onStopButtonClicked() {
//     if (!imageGrabber->isRunning()) {
//         spdlog::info("Video capture is not running.");
//         QMessageBox::information(this, "Информация", "Видео захват не запущен.");
//         return;
//     }

//     imageGrabber->stop();
//     imageGrabber->wait(); // Ждем завершения потока
//     cameraGUI.stopGrabbing();
    
//     spdlog::info("Video capture stopped.");
//     QMessageBox::information(this, "Информация", "Видео захват остановлен.");
// }



// void MainWindow::onCaptureButtonClicked() {
//     if (videoTimer->isActive()) {
//         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
//         QMessageBox::warning(this, "Предупреждение", "Видео захват запущен. Пожалуйста, остановите его перед захватом изображения.");
//         return;
//     }

//     spdlog::info("Capturing image...");
//     if (!cameraGUI.isConnected()) {
//         spdlog::warn("Camera is not connected. Capture is not possible.");
//         QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Захват изображения невозможен.");
//         return;
//     }

//     cv::Mat capturedImage = cameraGUI.captureImage();
//     if (capturedImage.empty()) {
//         spdlog::error("Error: Image capture failed.");
//         QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
//         return;
//     }

//     updateLabelWithImage(capturedImage);
//     updateHistogram(capturedImage);
//     spdlog::info("Image successfully updated in QLabel.");
// }

// void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
//     QPixmap image = MatToPixmap(mat);
//     if (!image.isNull()) {
//         // Обновляем QLabel в основном потоке
//         photoLabel->setPixmap(image.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
//     } else {
//         spdlog::error("Error converting image to QPixmap.");
//         QMessageBox::critical(this, "Ошибка", "Ошибка преобразования изображения.");
//     }
// }

// QPixmap MainWindow::MatToPixmap(cv::Mat src) {
//     QImage::Format format = QImage::Format_Grayscale8;
//     int channels = src.channels();
//     if (channels == 3)
//         format = QImage::Format_RGB888;
//     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
//     if (channels == 3)
//         img = img.rgbSwapped();
//     return QPixmap::fromImage(img.copy());
// }

// void MainWindow::updateHistogram(const cv::Mat& image) {
//     // Convert image to grayscale if necessary
//     cv::Mat grayImage;
//     if (image.channels() == 3) {
//         cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
//     } else {
//         grayImage = image.clone();
//     }

//     // Compute histogram
//     int histSize = 256;
//     float range[] = { 0, 256 };
//     const float* histRange = { range };
//     cv::Mat hist;
//     cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

//     // Update barSet values
//     for (int i = 0; i < histSize; ++i) {
//         barSet->replace(i, hist.at<float>(i));
//     }

//     // Update Y-axis range
//     double maxVal = 0;
//     cv::minMaxLoc(hist, 0, &maxVal);
//     QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
//     if (axisY) {
//         axisY->setRange(0, maxVal * 1.1); // Slightly increase the upper bound
//     }
// }

// void MainWindow::closeEvent(QCloseEvent* event) {
//     // Stop video capture if running
//     if (videoTimer->isActive()) {
//         videoTimer->stop();
//         cameraGUI.stopGrabbing();
//     }

//     // Close serial port if open
//     if (serialPort->isOpen()) {
//         serialPort->close();
//     }

//     QMainWindow::closeEvent(event);
// }

// void MainWindow::populateSerialPortList() {
//     serialPortComboBox->clear();
//     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
//         serialPortComboBox->addItem(info.portName());
//     }
// }

// void MainWindow::onDisconnectButtonClicked() {
//     cameraGUI.disconnectCamera();
//     spdlog::info("Camera disconnected.");
// }

// void MainWindow::onConnectSerialPortClicked() {
//     QString portName = serialPortComboBox->currentText();
//     if (portName.isEmpty()) {
//         spdlog::warn("Select a serial port.");
//         QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
//         return;
//     }
//     serialPort->setPortName(portName);
//     serialPort->setBaudRate(QSerialPort::Baud115200);
//     serialPort->setDataBits(QSerialPort::Data8);
//     serialPort->setParity(QSerialPort::NoParity);
//     serialPort->setStopBits(QSerialPort::OneStop);
//     if (serialPort->open(QIODevice::ReadWrite)) {
//         spdlog::info("Serial port opened.");
//         QMessageBox::information(this, "Успех", "Последовательный порт успешно открыт.");
//     } else {
//         spdlog::error("Failed to open serial port.");
//         QMessageBox::critical(this, "Ошибка", "Не удалось открыть последовательный порт.");
//     }
// }

// void MainWindow::onDisconnectSerialPortClicked() {
//     if (serialPort->isOpen()) {
//         serialPort->close();
//         spdlog::info("Serial port closed.");
//         QMessageBox::information(this, "Информация", "Последовательный порт закрыт.");
//     } else {
//         spdlog::warn("Serial port not open.");
//         QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
//     }
// }

// void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
//     uint8_t pwmLsb = pwmValue & 0xFF;
//     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
//     QByteArray bytesToSend;
//     bytesToSend.append(0x01);  // Command to turn on channel
//     bytesToSend.append(channelNumber);
//     bytesToSend.append(pwmMsb);
//     bytesToSend.append(pwmLsb);

//     if (serialPort->isOpen()) {
//         serialPort->write(bytesToSend);
//         serialPort->flush();
//         spdlog::info("Sent command: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
//     } else {
//         spdlog::warn("Serial port not open.");
//         QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
//     }
// }

// void MainWindow::enableChannel(int userChannel) {
//     if (channelMapping.contains(userChannel)) {
//         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
//         uint16_t pwmValue = brightnessSlider->value();  // Get brightness from slider
//         sendPwmValueToChannel(realChannel, pwmValue);

//         // Update UI, e.g., change radio button color
//         channelRadioButtons[userChannel]->setStyleSheet("background-color: green;");
//     } else {
//         spdlog::warn("Invalid user channel number: {}", userChannel);
//         QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
//     }
// }

// void MainWindow::disableChannel(int userChannel) {
//     if (channelMapping.contains(userChannel)) {
//         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
//         uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
//         sendPwmValueToChannel(realChannel, pwmValue);

//         // Update UI, e.g., reset radio button color
//         channelRadioButtons[userChannel]->setStyleSheet("");
//     } else {
//         spdlog::warn("Invalid user channel number: {}", userChannel);
//         QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
//     }
// }

// void MainWindow::onTurnOnButtonClicked() {
//     for (int i = 0; i < channelRadioButtons.size(); ++i) {
//         if (channelRadioButtons[i]->isChecked()) {
//             enableChannel(i);
//         }
//     }
// }

// void MainWindow::onTurnOffButtonClicked() {
//     for (int i = 0; i < channelRadioButtons.size(); ++i) {
//         if (channelRadioButtons[i]->isChecked()) {
//             disableChannel(i);
//         }
//     }
// }

// void MainWindow::onUpdateSerialPortsClicked() {
//     populateSerialPortList();
// }

// // Логарифмическое маппирование слайдера в экспозицию
// double MainWindow::sliderValueToExposure(int sliderValue) {
//     // Логарифмическое маппирование: sliderValue от 0 до 1000
//     // Экспозиция от 50 микросекунд (0.05 ms) до 5000 миллисекунд (5 s)
//     double minExposure = 0.02; // в миллисекундах
//     double maxExposure = 10000.0; // в миллисекундах

//     double logMin = std::log10(minExposure);
//     double logMax = std::log10(maxExposure);

//     double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
//     double exposure = std::pow(10.0, logExposure);

//     return exposure*1000; // в миллисекундах
// }

// int MainWindow::exposureToSliderValue(double exposure) {
//     // Обратное логарифмическое маппирование
//     double minExposure = 0.02; // в миллисекундах
//     double maxExposure = 10000.0; // в миллисекундах

//     double logMin = std::log10(minExposure);
//     double logMax = std::log10(maxExposure);
//     double logExposure = std::log10(exposure);

//     double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
//     return static_cast<int>(sliderVal);
// }

// // Форматирование экспозиции для отображения
// QString MainWindow::formatExposure(double exposureUs) {
//     if (exposureUs < 2000.0) { // меньше 2 мс
//         return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));

//     } else if (exposureUs < 1000000.0) { // от 2 мс до 999 мс
//         double exposureMs = exposureUs/1000; 
//         return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
//     } else { // 1 с и больше
//         double exposureS = exposureUs / 1000000.0;
//         return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
//     }
// }

// void MainWindow::onExposureSliderValueChanged(int value) {
//      double exposure = sliderValueToExposure(value);
//     cameraGUI.setExposure(exposure);
//     exposureLabel->setText(formatExposure(exposure));
//     spdlog::info("Exposure set to {} ms", exposure);
// }

// void MainWindow::onGainSliderValueChanged(int value) {
//     cameraGUI.setGain(static_cast<double>(value));
//     gainLabel->setText(QString("Gain: %1").arg(value));
//     spdlog::info("Gain set to {}", value);
// }

// void MainWindow::onBrightnessSliderValueChanged(int value) {
//     spdlog::info("Brightness set to {}", value);
//     // Optionally, update LED brightness in real-time
// }

// void MainWindow::toggleSerialCameraDock(bool visible) {
//     dockWidget_serialCamera->setVisible(visible);
// }

// void MainWindow::toggleHistogramDock(bool visible) {
//     dockWidget_histogram->setVisible(visible);
// }

// void MainWindow::toggleLEDControlDock(bool visible) {
//     dockWidget_LEDControl->setVisible(visible);
// }


// // В вашем главном окне
// void MainWindow::windowResized(QResizeEvent *event) {
//     QMainWindow::resizeEvent(event);
//     resizeImage();
// }


// void MainWindow::resizeImage() {
//     if (photoLabel) {
//         QPixmap pixmap(photoLabel->size());
//         photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
//     }
// }

#include "mainwindow.h"
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include <QtConcurrent>


MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), 
      serialPort(new QSerialPort(this)), 
      videoTimer(new QTimer(this)),
      imageGrabber(new ImageGrabber(&cameraGUI, this)),
      channelConfig(new ChannelConfig())

{
    // Инициализация канальной маппинга
    channelMapping = {
        {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
        {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
        {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
        {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
    };
    std::string configPath =  "O:/Projects/Hyperspectral-scanner-application/resources/channel_config.json"; // Убедитесь, что путь правильный
    spdlog::info("Loading channel configuration from {}", configPath);
    if (!channelConfig->loadFromFile(configPath)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить конфигурацию каналов.");
        spdlog::error("Failed to load channel configuration.");
        // Вы можете завершить приложение или продолжить без конфигурации
    }
    sortedChannels = channelConfig->getChannelsSortedByWavelength();

    // Создание меню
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

    // Подключение сигналов к слотам
    connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
    connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
    connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

    // Создание док-виджетов
    // 1. Serial Port and Camera Dock Widget
    dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
    addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

    QWidget* widgetSerialCamera = new QWidget();
    QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

    // Камера управление
    updateCameraButton = new QPushButton(tr("Find Cameras"));
    cameraComboBox = new QComboBox();
    connectButton = new QPushButton(tr("Connect Camera"));
    disconnectButton = new QPushButton(tr("Disconnect Camera"));

    // Serial port управление
    QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
    serialPortComboBox = new QComboBox();
    connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
    disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

    // Sliders для экспозиции и усиления
    exposureSlider = new QSlider(Qt::Horizontal);
    exposureSlider->setTickPosition(QSlider::TicksBelow);
    exposureSlider->setTickInterval(1000); // Настройте в зависимости от масштаба
    exposureSlider->setMinimum(0); // Логарифмическая шкала будет обрабатывать значения
    exposureSlider->setMaximum(1000);
    exposureSlider->setValue(0); // Начальное значение (пример)
    exposureLabel = new QLabel(tr("Exposure: 20 µs")); // Начальная метка

    gainSlider = new QSlider(Qt::Horizontal);
    gainSlider->setMinimum(0);
    gainSlider->setMaximum(48);
    gainSlider->setValue(0); // Default value
    gainLabel = new QLabel(tr("Gain: 0"));

    // Кнопки захвата кадров
    QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
    QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
    QPushButton* stopButton = new QPushButton(tr("Stop"));
    QPushButton* captureAllChannelsButton = new QPushButton(tr("Capture Images on All Channels"));


    // Добавление элементов в макет
    
    layoutSerialCamera->addWidget(updateCameraButton);
    layoutSerialCamera->addWidget(cameraComboBox);
    layoutSerialCamera->addWidget(connectButton);
    layoutSerialCamera->addWidget(disconnectButton);
    layoutSerialCamera->addSpacing(20);
    layoutSerialCamera->addWidget(updateSerialPortsButton);
    layoutSerialCamera->addWidget(serialPortComboBox);
    layoutSerialCamera->addWidget(connectSerialPortButton);
    layoutSerialCamera->addWidget(disconnectSerialPortButton);
    layoutSerialCamera->addSpacing(20);
    layoutSerialCamera->addWidget(exposureLabel);
    layoutSerialCamera->addWidget(exposureSlider);
    layoutSerialCamera->addWidget(gainLabel);
    layoutSerialCamera->addWidget(gainSlider);
    layoutSerialCamera->addWidget(captureButton);
    layoutSerialCamera->addWidget(captureAllChannelsButton);
    layoutSerialCamera->addWidget(startVideoButton);
    layoutSerialCamera->addWidget(stopButton);

    widgetSerialCamera->setLayout(layoutSerialCamera);
    dockWidget_serialCamera->setWidget(widgetSerialCamera);

    // 2. LED Control Dock Widget
    dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
    addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

    QWidget* widgetLEDControl = new QWidget();
    QVBoxLayout* layoutLEDControl = new QVBoxLayout();

    // Создание радио-кнопок для каналов
    // for(int i = 1; i <= 20; ++i) {
    //     QRadioButton* radioButton = new QRadioButton(tr("Channel %1").arg(i));
    //     layoutLEDControl->addWidget(radioButton);
    //     channelRadioButtons.append(radioButton);
    // }
for(const auto& channel : sortedChannels) {
        QRadioButton* radioButton = new QRadioButton(tr("Channel %1 - %2 nm").arg(channel.channel_number).arg(channel.wavelength));
        layoutLEDControl->addWidget(radioButton);
        channelRadioButtons.append(radioButton);
    }
    // Кнопки включения и выключения
    QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
    QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
    layoutLEDControl->addWidget(turnOnButton);
    layoutLEDControl->addWidget(turnOffButton);

    // Слайдер яркости
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(0, 4095);
    brightnessSlider->setValue(4095); // Default brightness
    QLabel* brightnessLabel = new QLabel(tr("Brightness"));
    layoutLEDControl->addWidget(brightnessLabel);
    layoutLEDControl->addWidget(brightnessSlider);

    widgetLEDControl->setLayout(layoutLEDControl);
    dockWidget_LEDControl->setWidget(widgetLEDControl);

    // 3. Histogram Dock Widget
    dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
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
    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    QStringList categories;
    for (int i = 0; i < 256; ++i)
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
    chartView->setRenderHint(QPainter::VerticalSubpixelPositioning);
    dockWidget_histogram->setWidget(chartView);

    // Создание центрального виджета и photoLabel
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* centralLayout = new QVBoxLayout(centralWidget);

    // Создание photoLabel
    photoLabel = new QLabel(this);
    photoLabel->setAlignment(Qt::AlignCenter);
    photoLabel->setMinimumSize(400, 300); // Установите минимальные размеры по необходимости

    // Добавление photoLabel в центральный макет
    centralLayout->addWidget(photoLabel);



 // Создание DockWidget для 3D-гистограммы
    

    // Получение отсортированного списка каналов
    sortedChannels = channelConfig->getChannelsSortedByWavelength();

    // Создание радио-кнопок
    QWidget* ledControlWidget = new QWidget();
    QVBoxLayout* ledLayout = new QVBoxLayout();

    for(const auto& channel : sortedChannels) {
        QRadioButton* radio = new QRadioButton(QString("Channel %1 - %2 nm").arg(channel.channel_number).arg(channel.wavelength));
        ledLayout->addWidget(radio);
        channelRadioButtons.push_back(radio);
    }
///
    // Установка центрального виджета
    setCentralWidget(centralWidget);

    // Подключение сигналов и слотов
    // Image acquisition
    connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
    connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
    connect(captureAllChannelsButton, &QPushButton::clicked, this, &MainWindow::onCaptureAllChannelsButtonClicked);
    connect(startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);
    // Serial port
    connect(updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);
    connect(connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
    connect(disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);

    // LED control
    connect(turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
    connect(turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
    connect(brightnessSlider, &QSlider::valueChanged, this, &MainWindow::onBrightnessSliderValueChanged);

    // Exposure and gain
    connect(exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
    connect(gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

    // Подключение сигнала захвата кадра из ImageGrabber к слоту обновления изображения
    connect(imageGrabber, &ImageGrabber::frameCaptured, this, &MainWindow::handleFrameCaptured);

    // Инициализация виджета гистограммы
    // Инициализация списков камер и последовательных портов
    updateCameraList();
    populateSerialPortList();

    // Инициализация и подключение таймера для видеозахвата (можно удалить, если используете ImageGrabber)
    // connect(videoTimer, &QTimer::timeout, this, &MainWindow::captureFrame);



}

MainWindow::~MainWindow() {
    // Остановка видеозахвата, если он запущен
    if (imageGrabber->isRunning()) {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }

    // Закрытие последовательного порта, если открыт
    if (serialPort->isOpen()) {
        serialPort->close();
    }

    delete chartView;
    delete chart;
    delete barSeries;
    delete barSet;
    delete dockWidget_histogram;
    delete dockWidget_serialCamera;
    delete dockWidget_LEDControl;

    delete photoLabel;

    spdlog::info("MainWindow destroyed.");
}

void MainWindow::handleFrameCaptured(const cv::Mat& frame) {
    if (!frame.empty()) {
        updateLabelWithImage(frame);
        updateHistogram(frame);
    }
}



void MainWindow::onConnectButtonClicked() {
    QString selectedCamera = cameraComboBox->currentText();
    if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
        spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
    } else {
        spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
    }
}

void MainWindow::captureFrame() {
    if (!cameraGUI.isConnected() || !cameraGUI.isGrabbing()) {
        spdlog::warn("Camera not connected or not grabbing.");
        videoTimer->stop();
        return;
    }

    cv::Mat frame = cameraGUI.retrieveImage();
    if (frame.empty()) {
        spdlog::error("Failed to capture frame.");
        return;
    }

    updateLabelWithImage(frame);
    updateHistogram(frame);
}

void MainWindow::updateCameraList() {
    auto cameras = cameraGUI.detectCameras();
    cameraComboBox->clear();
    for (const auto& camera : cameras) {
        cameraComboBox->addItem(QString::fromStdString(camera));
    }
    spdlog::info("Camera list updated with {} cameras.", cameras.size());
}

void MainWindow::onStartVideoButtonClicked() {
    if (imageGrabber->isRunning()) {
        spdlog::info("Video capture is already running.");
        QMessageBox::information(this, "Информация", "Видео захват уже запущен.");
        return;
    }

    if (!cameraGUI.isConnected()) {
        spdlog::warn("Camera is not connected. Cannot start video capture.");
        QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно начать видео захват.");
        return;
    }

    cameraGUI.startGrabbing();
    imageGrabber->start();
    
    spdlog::info("Video capture started in separate thread.");
    QMessageBox::information(this, "Информация", "Видео захват начат.");
}

void MainWindow::onStopButtonClicked() {
    if (!imageGrabber->isRunning()) {
        spdlog::info("Video capture is not running.");
        QMessageBox::information(this, "Информация", "Видео захват не запущен.");
        return;
    }

    imageGrabber->stop();
    imageGrabber->wait(); // Ждем завершения потока
    cameraGUI.stopGrabbing();
    
    spdlog::info("Video capture stopped.");
    QMessageBox::information(this, "Информация", "Видео захват остановлен.");
}

void MainWindow::onCaptureButtonClicked() {
    if (imageGrabber->isRunning()) {
        spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
        QMessageBox::warning(this, "Предупреждение", "Видео захват запущен. Пожалуйста, остановите его перед захватом изображения.");
        return;
    }

    spdlog::info("Capturing image...");
    if (!cameraGUI.isConnected()) {
        spdlog::warn("Camera is not connected. Capture is not possible.");
        QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Захват изображения невозможен.");
        return;
    }

    cv::Mat capturedImage = cameraGUI.captureImage();
    if (capturedImage.empty()) {
        spdlog::error("Error: Image capture failed.");
        QMessageBox::critical(this, "Ошибка", "Не удалось захватить изображение.");
        return;
    }

    updateLabelWithImage(capturedImage);
    updateHistogram(capturedImage);
    spdlog::info("Image successfully updated in QLabel.");
}

void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
    QPixmap image = MatToPixmap(mat);
    if (!image.isNull()) {
        // Обновляем QLabel в основном потоке
        photoLabel->setPixmap(image.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        spdlog::error("Error converting image to QPixmap.");
        QMessageBox::critical(this, "Ошибка", "Ошибка преобразования изображения.");
    }
}

void MainWindow::onCaptureAllChannelsButtonClicked() {
    
    // Убедитесь, что камера подключена
    if (!cameraGUI.isConnected()) {
        spdlog::warn("Camera is not connected. Cannot capture images.");
        QMessageBox::warning(this, "Предупреждение", "Камера не подключена. Невозможно захватить изображения.");
        return;
    }

    // Создаем новую папку в папке images
    QString currentDir = QApplication::applicationDirPath();
    QString savePath = currentDir + "/images/";
    QDir dir(savePath);
    if (!dir.exists()) {
        dir.mkpath(savePath);
    }
    // Создаем новую папку
    QString newDirName = QString("images_%1").arg(QDateTime::currentDateTime().toString("ddMMyyyy_hhmmss"));
    savePath += newDirName;
    dir.mkpath(savePath);

    // Захватываем изображения на каждом канале
    captureImagesOnAllChannels(savePath);
}

// void MainWindow::captureImagesOnAllChannels(QString& savePath) {
//     const int numberOfChannels = 20;

//     for (int userChannel = 0; userChannel < numberOfChannels; userChannel++) {
//         // Включаем текущий канал
//         channelRadioButtons[userChannel]->setChecked(true);
//         enableChannel(userChannel);

//         // Обрабатываем события, чтобы команды отправились и GUI обновился
//         QApplication::processEvents();

//         // Ждем некоторое время для стабилизации освещения
//         QThread::msleep(500); // Увеличенная задержка до 500 мс

//         // Захватываем изображение
//         cv::Mat capturedImage = cameraGUI.captureImage();

//         if (capturedImage.empty()) {
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             // Отключаем канал и продолжаем
//             disableChannel(userChannel);
//             QApplication::processEvents();
//             QThread::msleep(200); // Задержка перед следующим каналом
//             continue;
//         }

//         // Обновляем интерфейс
//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);

//         // Сохраняем изображение
//         QString filename = QString("channel_%1.png").arg(userChannel);
//         QString fullPath = QDir(savePath).filePath(filename);
//         cv::imwrite(fullPath.toStdString(), capturedImage);

//         spdlog::info("Captured and saved image on channel {}", userChannel);

//         // Выключаем текущий канал
//         disableChannel(userChannel);

//         // Обрабатываем события и ждем перед следующим каналом
//         QApplication::processEvents();
//         QThread::msleep(200); // Задержка 200 мс перед следующим каналом
//     }

//     // После завершения захвата изображений на всех каналах
//     QString imagesPath = savePath; // Используем заданный путь
//     QString outputPath = "C:/path/to/save/hyperspectral_image.raw"; // Замените на нужный путь
//     createHyperspectralImage(imagesPath, outputPath);

//     QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно сохранены и гиперспектральное изображение создано.");
// }
void MainWindow::captureImagesOnAllChannels(QString& savePath) {
    if (sortedChannels.empty()) {
        QMessageBox::warning(this, "Предупреждение", "Нет доступных каналов для захвата.");
        return;
    }

    // Создаем директорию, если она не существует
    QDir dir(savePath);
    if (!dir.exists()) {
        if (!dir.mkpath(savePath)) {
            QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
            return;
        }
    }

    // Очищаем вектор перед захватом новых изображений
    capturedImages.clear();

    // Последовательный захват изображений по увеличению длины волны
    for (const auto& channel : sortedChannels) {
        int userChannel = channel.channel_number;

        // Выбор соответствующей радио-кнопки
        if (userChannel >= 0 && userChannel < channelRadioButtons.size()) {
            channelRadioButtons[userChannel]->setChecked(true);
        }

        // Включаем канал с соответствующей экспозицией
        enableChannel(userChannel);
        cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
        exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
        QApplication::processEvents(); // Обрабатываем события Qt

        // Ждем некоторое время для стабилизации освещения
        QThread::msleep(100); // Задержка 100 мс (можно настроить)

        // Захватываем изображение
        cv::Mat capturedImage = cameraGUI.captureImage();

        if (capturedImage.empty()) {
            spdlog::error("Failed to capture image on channel {}", userChannel);
            QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
            disableChannel(userChannel);
            QApplication::processEvents();
            QThread::msleep(200); // Задержка перед следующим каналом
            continue;
        }

        // Обновляем интерфейс
        updateLabelWithImage(capturedImage);
        updateHistogram(capturedImage);

        // Добавляем изображение в вектор
        capturedImages.push_back(capturedImage.clone());

        spdlog::info("Captured image on channel {}", userChannel);

        // Выключаем текущий канал
        disableChannel(userChannel);
        QApplication::processEvents();

        // Ждем перед переключением на следующий канал
        QThread::msleep(100); // Задержка 100 мс (можно настроить)
    }

    // Генерируем имя файла гиперспектрального изображения
    QDateTime dateTime = QDateTime::currentDateTime();
    QString filename = QString("object_%1-%2-%3_%4-%5-%6.raw")
        .arg(dateTime.date().year())
        .arg(dateTime.date().month(), 2, 10, QLatin1Char('0'))
        .arg(dateTime.date().day(), 2, 10, QLatin1Char('0'))
        .arg(dateTime.time().hour(), 2, 10, QLatin1Char('0'))
        .arg(dateTime.time().minute(), 2, 10, QLatin1Char('0'))
        .arg(dateTime.time().second(), 2, 10, QLatin1Char('0'));
    QString fullPath = savePath + "/" + filename;

    // Создаем гиперспектральное изображение из вектора Mat
    createHyperspectralImage(capturedImages, fullPath);

    QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно захвачены и гиперспектральное изображение создано.");
}

// Метод для захвата изображений на всех каналах
// void MainWindow::captureImagesOnAllChannels(QString& savePath) {
//         if (sortedChannels.empty()) {
//         QMessageBox::warning(this, "Предупреждение", "Нет доступных каналов для захвата.");
//         return;
//     }

//     // Создаем директорию, если она не существует
//     QDir dir(savePath);
//     if (!dir.exists()) {
//         if (!dir.mkpath(savePath)) {
//             QMessageBox::critical(this, "Ошибка", "Не удалось создать директорию для сохранения изображений.");
//             return;
//         }
//     }

//     // Последовательный захват изображений по увеличению длины волны
//     for (const auto& channel : sortedChannels) {
//         int userChannel = channel.channel_number;

//         // Выбор соответствующей радио-кнопки
//         if (userChannel >= 0 && userChannel < channelRadioButtons.size()) {
//             channelRadioButtons[userChannel]->setChecked(true);
//         }

//         // Включаем канал с соответствующей экспозицией
//         enableChannel(userChannel);
//         cameraGUI.setExposure(static_cast<double>(channel.exposure_us));
//         exposureLabel->setText(QString("Exposure: %1 µs").arg(channel.exposure_us));
//         QApplication::processEvents(); // Обрабатываем события Qt

//         // Ждем некоторое время для стабилизации освещения
//         QThread::msleep(100); // Задержка 500 мс (можно настроить)

//         // Захватываем изображение
//         cv::Mat capturedImage = cameraGUI.captureImage();

//         if (capturedImage.empty()) {
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             disableChannel(userChannel);
//             QApplication::processEvents();
//             QThread::msleep(200); // Задержка перед следующим каналом
//             continue;
//         }

//         // Обновляем интерфейс
//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);

//         // Сохраняем изображение
//         QString filename = QString("channel_%1.png").arg(userChannel);
//         QString fullPath = savePath + "/" + filename;

//         if (!cv::imwrite(fullPath.toStdString(), capturedImage)) {
//             spdlog::error("Failed to save image for channel {}", userChannel);
//             QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить изображение для канала %1").arg(userChannel));
//         } else {
//             spdlog::info("Captured and saved image on channel {}", userChannel);
//         }

//         // Выключаем текущий канал
//         disableChannel(userChannel);
//         QApplication::processEvents();

//         // Ждем перед переключением на следующий канал
//         QThread::msleep(100); // Задержка 100 мс (можно настроить)
//     }
//     // Генерируем имя файла гиперспектрального изображения
//     QDateTime dateTime = QDateTime::currentDateTime();
//     QString filename = QString("object_%1-%2-%3_%4-%5-%6.raw")
//         .arg(dateTime.date().year())
//         .arg(dateTime.date().month(), 2, 10, QLatin1Char('0'))
//         .arg(dateTime.date().day(), 2, 10, QLatin1Char('0'))
//         .arg(dateTime.time().hour(), 2, 10, QLatin1Char('0'))
//         .arg(dateTime.time().minute(), 2, 10, QLatin1Char('0'))
//         .arg(dateTime.time().second(), 2, 10, QLatin1Char('0'));
//     QString fullPath = savePath + "/" + filename;
//     // После завершения захвата изображений на всех каналах
//     // QString imagesPath = savePath;
//     // QString outputPath = "C:/path/to/save/hyperspectral_image.raw"; // Замените на нужный путь
//     createHyperspectralImage(imagesPath, outputPath);

//     QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно сохранены и гиперспектральное изображение создано.");
// }



// void MainWindow::captureImagesOnAllChannels( QString& savePath) {
//     // Предположим, что у вас есть 20 каналов
//      int numberOfChannels = 20;
    
//         // channelRadioButtons[0]->setChecked(true);

//     // Цикл по всем каналам
//     for (int userChannel = 0; userChannel < numberOfChannels; ++userChannel) {
//         // Включаем текущий канал
//         channelRadioButtons[userChannel]->setChecked(true);

//         enableChannel(userChannel);


//         // Ждем некоторое время для стабилизации освещения, если необходимо
//         // QThread::msleep(); // Задержка 100 мс (настройте при необходимости)

//         // Захватываем изображение
//         cv::Mat capturedImage = cameraGUI.captureImage();

//         if (capturedImage.empty()) {
//             spdlog::error("Failed to capture image on channel {}", userChannel);
//             QMessageBox::critical(this, "Ошибка", QString("Не удалось захватить изображение на канале %1").arg(userChannel));
//             // Отключаем канал и продолжаем
//             continue;
//         }
//                     // disableChannel(userChannel);

//         updateLabelWithImage(capturedImage);
//         updateHistogram(capturedImage);
//         // Сохраняем изображение
//         QString filename = QString("channel_%1.png").arg(userChannel);
//         QString fullPath = QDir(savePath).filePath(filename);
//         cv::imwrite(fullPath.toStdString(), capturedImage);

//         spdlog::info("Captured and saved image on channel {}", userChannel);

//         // Отключаем текущий канал

//         // Ждем перед переключением на следующий канал
//         QThread::msleep(50); // Задержка 50 мс (настройте при необходимости)
//     }


// // После завершения захвата изображений на всех каналах
// QString imagesPath = "C:/path/to/save/images/";
// QString outputPath = "C:/path/to/save/hyperspectral_image.raw";
// createHyperspectralImage(imagesPath, outputPath);


// // // После создания гиперспектрального изображения
// // int samples = hyperspectralImage.cols;
// // int lines = hyperspectralImage.rows;
// // int bands = hyperspectralImage.channels();
// // createHdrFile(outputPath, samples, lines, bands);



//     // QMessageBox::information(this, "Информация", "Изображения на всех каналах успешно сохранены.");
// }

QPixmap MainWindow::MatToPixmap(cv::Mat src) {
    QImage::Format format = QImage::Format_Grayscale8;
    int channels = src.channels();
    if (channels == 3)
        format = QImage::Format_RGB888;
    QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
    if (channels == 3)
        img = img.rgbSwapped();
    return QPixmap::fromImage(img.copy());
}

void MainWindow::updateHistogram(const cv::Mat& image) {
    // Convert image to grayscale if necessary
    cv::Mat grayImage;
    if (image.channels() == 3) {
        cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
    } else {
        grayImage = image.clone();
    }

    // Compute histogram
    int histSize = 256;
    float range[] = { 0, 256 };
    const float* histRange = { range };
    cv::Mat hist;
    cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

    // Update barSet values
    for (int i = 0; i < histSize; ++i) {
        barSet->replace(i, hist.at<float>(i));
    }

    // Update Y-axis range
    double maxVal = 0;
    cv::minMaxLoc(hist, 0, &maxVal);
    QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
    if (axisY) {
        axisY->setRange(0, maxVal * 1.1); // Slightly increase the upper bound
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    // Остановка видеозахвата, если он запущен
    if (imageGrabber->isRunning()) {
        imageGrabber->stop();
        imageGrabber->wait();
        cameraGUI.stopGrabbing();
    }

    // Закрытие последовательного порта, если открыт
    if (serialPort->isOpen()) {
        serialPort->close();
    }

    QMainWindow::closeEvent(event);
}

void MainWindow::populateSerialPortList() {
    serialPortComboBox->clear();
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        serialPortComboBox->addItem(info.portName());
    }
}

void MainWindow::onDisconnectButtonClicked() {
    cameraGUI.disconnectCamera();
    spdlog::info("Camera disconnected.");
}

void MainWindow::onConnectSerialPortClicked() {
    QString portName = serialPortComboBox->currentText();
    if (portName.isEmpty()) {
        spdlog::warn("Select a serial port.");
        QMessageBox::warning(this, "Предупреждение", "Пожалуйста, выберите последовательный порт.");
        return;
    }
    serialPort->setPortName(portName);
    serialPort->setBaudRate(QSerialPort::Baud115200);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    if (serialPort->open(QIODevice::ReadWrite)) {
        spdlog::info("Serial port opened.");
        QMessageBox::information(this, "Успех", "Последовательный порт успешно открыт.");
    } else {
        spdlog::error("Failed to open serial port.");
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть последовательный порт.");
    }
}

void MainWindow::onDisconnectSerialPortClicked() {
    if (serialPort->isOpen()) {
        serialPort->close();
        spdlog::info("Serial port closed.");
        QMessageBox::information(this, "Информация", "Последовательный порт закрыт.");
    } else {
        spdlog::warn("Serial port not open.");
        QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
    }
}

void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
    uint8_t pwmLsb = pwmValue & 0xFF;
    uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
    QByteArray bytesToSend;
    bytesToSend.append(0x01);  // Command to turn on channel
    bytesToSend.append(channelNumber);
    bytesToSend.append(pwmMsb);
    bytesToSend.append(pwmLsb);

    if (serialPort->isOpen()) {
        serialPort->write(bytesToSend);
        serialPort->flush();
        spdlog::info("Sent command: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
    } else {
        spdlog::warn("Serial port not open.");
        QMessageBox::warning(this, "Предупреждение", "Последовательный порт не открыт.");
    }
}

void MainWindow::enableChannel(int userChannel) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = brightnessSlider->value();  // Get brightness from slider
        sendPwmValueToChannel(realChannel, pwmValue);

        // Update UI, e.g., change radio button color
        channelRadioButtons[userChannel]->setStyleSheet("background-color: green;");
    } else {
        spdlog::warn("Invalid user channel number: {}", userChannel);
        QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
    }
}

// void MainWindow::disableChannels(int userChannel) {
//     for (int userChannel = 0; userChannel < channelRadioButtons.size(); ++userChannel) {
//         if (channelMapping.contains(userChannel)) {
//             uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
//             uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
//             sendPwmValueToChannel(realChannel, pwmValue);

//             // Update UI, e.g., reset radio button color
//             channelRadioButtons[userChannel]->setStyleSheet("");
//         }
//     }
// }



void MainWindow::disableChannel(int userChannel) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
        sendPwmValueToChannel(realChannel, pwmValue);


    
     // Update UI, e.g., reset radio button color
        channelRadioButtons[userChannel]->setStyleSheet("");
    } else {
        spdlog::warn("Invalid user channel number: {}", userChannel);
        QMessageBox::warning(this, "Предупреждение", "Неверный номер пользовательского канала.");
    }
}

void MainWindow::onTurnOnButtonClicked() {
        // disableChannel();

    for (int i = 0; i < channelRadioButtons.size(); ++i) {
        if (channelRadioButtons[i]->isChecked()) {
            enableChannel(i);
        }
    }
}

void MainWindow::onTurnOffButtonClicked() {
    for (int i = 0; i < channelRadioButtons.size(); ++i) {
        if (channelRadioButtons[i]->isChecked()) {
            disableChannel(i);
        }
    }
}

void MainWindow::onUpdateSerialPortsClicked() {
    populateSerialPortList();
}

// Логарифмическое маппирование слайдера в экспозицию
double MainWindow::sliderValueToExposure(int sliderValue) {
    // Логарифмическое маппирование: sliderValue от 0 до 1000
    // Экспозиция от 50 микросекунд (0.05 ms) до 5000 миллисекунд (5 s)
    double minExposure = 0.02; // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах

    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);

    double logExposure = logMin + (static_cast<double>(sliderValue) / 1000.0) * (logMax - logMin);
    double exposure = std::pow(10.0, logExposure);

    return exposure * 1000; // в миллисекундах
}

int MainWindow::exposureToSliderValue(double exposure) {
    // Обратное логарифмическое маппирование
    double minExposure = 0.02; // в миллисекундах
    double maxExposure = 10000.0; // в миллисекундах

    double logMin = std::log10(minExposure);
    double logMax = std::log10(maxExposure);
    double logExposure = std::log10(exposure);

    double sliderVal = (logExposure - logMin) / (logMax - logMin) * 1000.0;
    return static_cast<int>(sliderVal);
}

// Форматирование экспозиции для отображения
QString MainWindow::formatExposure(double exposureUs) {
    if (exposureUs < 2000.0) { // меньше 2 мс
        return QString("Exposure: %1 µs").arg(QString::number(exposureUs, 'f', 2));

    } else if (exposureUs < 1000000.0) { // от 2 мс до 999 мс
        double exposureMs = exposureUs/1000; 
        return QString("Exposure: %1 ms").arg(QString::number(exposureMs, 'f', 2));
    } else { // 1 с и больше
        double exposureS = exposureUs / 1000000.0;
        return QString("Exposure: %1 s").arg(QString::number(exposureS, 'f', 2));
    }
}

void MainWindow::onExposureSliderValueChanged(int value) {
    double exposure = sliderValueToExposure(value);
    cameraGUI.setExposure(exposure);
    exposureLabel->setText(formatExposure(exposure));
    spdlog::info("Exposure set to {} ms", exposure);
}

void MainWindow::onGainSliderValueChanged(int value) {
    cameraGUI.setGain(static_cast<double>(value));
    gainLabel->setText(QString("Gain: %1").arg(value));
    spdlog::info("Gain set to {}", value);
}

void MainWindow::onBrightnessSliderValueChanged(int value) {
    spdlog::info("Brightness set to {}", value);
    // Optionally, update LED brightness in real-time
}

void MainWindow::toggleSerialCameraDock(bool visible) {
    dockWidget_serialCamera->setVisible(visible);
}

void MainWindow::toggleHistogramDock(bool visible) {
    dockWidget_histogram->setVisible(visible);
}

void MainWindow::toggleLEDControlDock(bool visible) {
    dockWidget_LEDControl->setVisible(visible);
}





void MainWindow::createHyperspectralImage(const std::vector<cv::Mat>& images, const QString& outputPath) {
    if (images.empty()) {
        spdlog::error("No images provided for creating hyperspectral image.");
        QMessageBox::critical(this, "Ошибка", "Нет изображений для создания гиперспектрального изображения.");
        return;
    }

    // Проверяем, что все изображения имеют одинаковый размер и тип
    cv::Size imageSize = images[0].size();
    int type = images[0].type();

    for (size_t i = 1; i < images.size(); ++i) {
        if (images[i].size() != imageSize || images[i].type() != type) {
            spdlog::error("Images have different sizes or types.");
            QMessageBox::critical(this, "Ошибка", "Изображения имеют разные размеры или типы.");
            return;
        }
    }

    // Создаем гиперспектральное изображение
    // Предполагается, что все изображения одноканальные (градации серого)
    // Результат будет иметь тип CV_8UC(numberOfChannels)
    int numberOfChannels = static_cast<int>(images.size());
    cv::Mat hyperspectralImage(imageSize.height, imageSize.width, CV_8UC(numberOfChannels));

    // Заполняем каналы гиперспектрального изображения
    for (int i = 0; i < numberOfChannels; ++i) {
        std::vector<cv::Mat> channels;
        cv::split(hyperspectralImage, channels);
        channels[i] = images[i];
        cv::merge(channels, hyperspectralImage);
    }

    // Сохраняем гиперспектральное изображение в RAW формате
    std::ofstream outFile(outputPath.toStdString(), std::ios::binary);
    if (!outFile) {
        spdlog::error("Failed to open output file for hyperspectral image.");
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи гиперспектрального изображения.");
        return;
    }

    outFile.write(reinterpret_cast<const char*>(hyperspectralImage.data), hyperspectralImage.total() * hyperspectralImage.elemSize());
    outFile.close();

    spdlog::info("Hyperspectral image saved to {}", outputPath.toStdString());
    QMessageBox::information(this, "Информация", "Гиперспектральное изображение успешно создано и сохранено.");
}


// void MainWindow::createHyperspectralImage(const QString& imagesPath, const QString& outputPath) {
//     const int numberOfChannels = 20;
//     std::vector<cv::Mat> channelImages;

//     // Загружаем изображения каналов
//     for (int channel = 0; channel < numberOfChannels; ++channel) {
//         QString filename = QString("channel_%1.png").arg(channel);
//         QString fullPath = QDir(imagesPath).filePath(filename);

//         cv::Mat image = cv::imread(fullPath.toStdString(), cv::IMREAD_GRAYSCALE);
//         if (image.empty()) {
//             spdlog::warn("Failed to load image for channel {}", channel);
//             QMessageBox::warning(this, "Предупреждение", QString("Не удалось загрузить изображение для канала %1").arg(channel));
//             continue;
//         }

//         channelImages.push_back(image);
//     }

//     if (channelImages.empty()) {
//         spdlog::error("No channel images loaded.");
//         QMessageBox::critical(this, "Ошибка", "Не удалось загрузить изображения каналов.");
//         return;
//     }

//     // Проверяем, что все изображения имеют одинаковый размер
//     cv::Size imageSize = channelImages[0].size();
//     for (const auto& img : channelImages) {
//         if (img.size() != imageSize) {
//             spdlog::error("Channel images have different sizes.");
//             QMessageBox::critical(this, "Ошибка", "Изображения каналов имеют разные размеры.");
//             return;
//         }
//     }

//     // Создаем гиперспектральное изображение
//     cv::Mat hyperspectralImage(imageSize.height, imageSize.width, CV_8UC(numberOfChannels));

//     for (int i = 0; i < numberOfChannels; ++i) {
//         cv::Mat channel = channelImages[i];
//         std::vector<cv::Mat> channels(numberOfChannels);
//         cv::split(hyperspectralImage, channels);
//         channels[i] = channel;
//         cv::merge(channels, hyperspectralImage);
//     }

//     // Сохраняем гиперспектральное изображение в RAW формате
//     QFile outputFile(outputPath);
//     if (!outputFile.open(QIODevice::WriteOnly)) {
//         spdlog::error("Failed to open output file for hyperspectral image.");
//         QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи гиперспектрального изображения.");
//         return;
//     }

//     outputFile.write(reinterpret_cast<const char*>(hyperspectralImage.data), hyperspectralImage.total() * hyperspectralImage.elemSize());
//     outputFile.close();

//     spdlog::info("Hyperspectral image saved to {}", outputPath.toStdString());
//     QMessageBox::information(this, "Информация", "Гиперспектральное изображение успешно создано и сохранено.");


// }





void MainWindow::createHdrFile(const QString& outputPath, int samples, int lines, int bands) {
    // Шаблон содержимого .hdr файла
    QString hdrContent = R"(ENVI
description = { Created by Hypech }
file type = ENVI

Device type: Basler daA1920-160uc
Sensor type: IMX392
Acquisition time = %1

samples = %2
lines = %3
bands = %4

interleave = bip
data type = 1
byte order = 0
default bands = {64, 128, 192}

Wavelength = {
395,
400,
420,
458,
475,
500,
590,
610,
645,
680,
700,
730,
750,
780,
800,
830,
860,
880,
920,
975
}
)";

    // Получаем текущее время
    QString acquisitionTime = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss");

    // Заполняем шаблон
    QString hdrFilled = hdrContent.arg(acquisitionTime).arg(samples).arg(lines).arg(bands);

    // Путь для сохранения .hdr файла
    QString hdrFilePath = outputPath + ".hdr";

    // Записываем содержимое в файл
    QFile hdrFile(hdrFilePath);
    if (!hdrFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        spdlog::error("Failed to open .hdr file for writing.");
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть .hdr файл для записи.");
        return;
    }

    QTextStream out(&hdrFile);
    out << hdrFilled;
    hdrFile.close();

    spdlog::info(".hdr file saved to {}", hdrFilePath.toStdString());
    QMessageBox::information(this, "Информация", ".hdr файл успешно создан и сохранен.");
}



