// // // #include "MainWindow.h"
// // // #include "ui_mainwindow.h"

// // // MainWindow::MainWindow(QWidget* parent)
// // //     : QMainWindow(parent), ui(new Ui::MainWindow),serialPort(new QSerialPort(this)){
// // //     ui->setupUi(this);
// // //     spdlog::info("MainWindow initialized.");

// // //     // Заполняем список доступных камер при запуске
// // //     updateCameraList();

// // // //Получение изображений
// // //     connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
// // //     connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
// // //     connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
// // //     connect(ui->startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
// // //     connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);


// // // //Работа с последовательным портом
// // //      connect(ui->connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
// // //     connect(ui->disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
// // //     connect(ui->turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
// // //     connect(ui->turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
// // //     connect(ui->updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::populateSerialPortList);

// // // channelRadioButtons = {
// // //     ui->radioButton_1,
// // //     ui->radioButton_2,
// // //     ui->radioButton_3,
// // //     ui->radioButton_4,
// // //     ui->radioButton_5,
// // //     ui->radioButton_6,
// // //     ui->radioButton_7,
// // //     ui->radioButton_8,
// // //     ui->radioButton_9,
// // //     ui->radioButton_10,
// // //     ui->radioButton_11,
// // //     ui->radioButton_12,
// // //     ui->radioButton_13,
// // //     ui->radioButton_14,
// // //     ui->radioButton_15,
// // //     ui->radioButton_16,
// // //     ui->radioButton_17,
// // //     ui->radioButton_18,
// // //     ui->radioButton_19,
// // //     ui->radioButton_20
// // // };

// // //     connect(ui->exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
// // //     connect(ui->gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

// // // // Инициализация гистограммы
// // //     chart = new QChart();
// // //     chartView = new QChartView(chart);
// // //     chartView->setRenderHint(QPainter::Antialiasing);
// // //     ui->horizontalLayout->addWidget(chartView);

// // // }

// // // MainWindow::~MainWindow() {
// // //     isCapturingVideo = false;
// // //     if (videoCaptureThread.joinable()) {
// // //         videoCaptureThread.join();
// // //     }

// // //     if (serialPort->isOpen()) {
// // //         serialPort->close();
// // //     }

// // //     delete ui;
// // //     spdlog::info("MainWindow destroyed.");
// // // }

// // // void MainWindow::updateCameraList() {
// // //     auto cameras = cameraGUI.detectCameras();
// // //     ui->cameraComboBox->clear();
// // //     for (const auto& camera : cameras) {
// // //         ui->cameraComboBox->addItem(QString::fromStdString(camera));
// // //     }
// // //     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// // // }

// // // void MainWindow::onConnectButtonClicked() {
// // //     QString selectedCamera = ui->cameraComboBox->currentText();
// // //     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
// // //         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
// // //     } else {
// // //         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
// // //     }
// // // }

// // // void MainWindow::onDisconnectButtonClicked() {
// // //     cameraGUI.disconnectCamera();
// // //     spdlog::info("Camera disconnected.");
// // // }

// // // void MainWindow::onCaptureButtonClicked() {
// // //     if (isCapturingVideo) {
// // //         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
// // //         return;
// // //     }

// // //     spdlog::info("Capturing image...");
// // //     std::thread([this]() {
// // //         if (!cameraGUI.isConnected()) {
// // //             spdlog::warn("Camera is not connected. Capture is not possible.");
// // //             return;
// // //         }

// // //         cv::Mat capturedImage = cameraGUI.captureImage();
// // //         if (capturedImage.empty()) {
// // //             spdlog::error("Error: Image capture failed.");
// // //             return;
// // //         }
// // //         updateLabelWithImage(capturedImage);
// // //         spdlog::info("Image successfully updated in QLabel.");
// // //     }).detach();
// // // }

// // // void MainWindow::onStartVideoButtonClicked() {
// // //     if (isCapturingVideo) {
// // //         spdlog::info("Video capture is already running.");
// // //         return;
// // //     }
// // //     if (!cameraGUI.isConnected()) {
// // //         spdlog::warn("Camera is not connected. Cannot start video capture.");
// // //         return;
// // //     }
// // //     isCapturingVideo = true;
// // //     cameraGUI.startGrabbing();

// // //     videoCaptureThread = std::thread([this]() {
// // //         while (isCapturingVideo) {
// // //             cv::Mat frame = cameraGUI.retrieveImage();
// // //             if (frame.empty()) {
// // //                 spdlog::error("Failed to capture frame.");
// // //                 continue;
// // //             }
// // //             updateLabelWithImage(frame);
// // //             std::this_thread::sleep_for(std::chrono::milliseconds(30));
// // //         }
// // //         cameraGUI.stopGrabbing();
// // //     });
// // // }

// // // void MainWindow::onStopButtonClicked() {
// // //     if (!isCapturingVideo) {
// // //         spdlog::info("Video capture is not running.");
// // //         return;
// // //     }
// // //     isCapturingVideo = false;
// // //     if (videoCaptureThread.joinable()) {
// // //         videoCaptureThread.join();
// // //     }
// // //     spdlog::info("Video capture stopped.");
// // // }

// // // void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
// // //     QPixmap image = MatToPixmap(mat);
// // //     if (!image.isNull()) {
// // //         QMetaObject::invokeMethod(this, [this, image]() {
// // //             int w = ui->photoLabel->width();
// // //             int h = ui->photoLabel->height();
// // //             ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));
// // //         }, Qt::QueuedConnection);
// // //     } else {
// // //         spdlog::error("Error converting image to QPixmap.");
// // //     }
// // // }

// // // QPixmap MainWindow::MatToPixmap(cv::Mat src) {
// // //     QImage::Format format = QImage::Format_Grayscale8;
// // //     int bpp = src.channels();
// // //     if (bpp == 3)
// // //         format = QImage::Format_RGB888;
// // //     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
// // //     if (bpp == 3)
// // //         return QPixmap::fromImage(img.rgbSwapped());
// // //     return QPixmap::fromImage(img);
// // // }

// // // void MainWindow::closeEvent(QCloseEvent* event) {
// // //     onStopButtonClicked();  // Останавливаем захват видео, если он запущен
// // //     QMainWindow::closeEvent(event);
// // // }





// // // void MainWindow::onUpdateSerialPortsClicked() {
// // //     populateSerialPortList();
// // // }


// // // void MainWindow::populateSerialPortList() {
// // //     ui->serialPortComboBox->clear();
// // //     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
// // //         ui->serialPortComboBox->addItem(info.portName());
// // //     }
// // // }

// // // void MainWindow::onConnectSerialPortClicked() {
// // //     QString portName = ui->serialPortComboBox->currentText();
// // //     if (portName.isEmpty()) {
// // //         spdlog::warn("Выберите последовательный порт.");
// // //         return;
// // //     }
// // //     serialPort->setPortName(portName);
// // //     serialPort->setBaudRate(QSerialPort::Baud115200);
// // //     serialPort->setDataBits(QSerialPort::Data8);
// // //     serialPort->setParity(QSerialPort::NoParity);
// // //     serialPort->setStopBits(QSerialPort::OneStop);
// // //     if (serialPort->open(QIODevice::ReadWrite)) {
// // //         spdlog::info("Последовательный порт открыт.");
// // //     } else {
// // //         spdlog::error("Не удалось открыть последовательный порт.");
// // //     }
// // // }

// // // void MainWindow::onDisconnectSerialPortClicked() {
// // //     if (serialPort->isOpen()) {
// // //         serialPort->close();
// // //         spdlog::info("Последовательный порт закрыт.");
// // //     }
// // // }

// // // void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
// // //     uint8_t pwmLsb = pwmValue & 0xFF;
// // //     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
// // //     QByteArray bytesToSend;
// // //     bytesToSend.append(0x01);  // Команда включения канала
// // //     bytesToSend.append(channelNumber);
// // //     bytesToSend.append(pwmMsb);
// // //     bytesToSend.append(pwmLsb);

// // //     if (serialPort->isOpen()) {
// // //         serialPort->write(bytesToSend);
// // //         serialPort->flush();
// // //     } else {
// // //         spdlog::warn("Последовательный порт не открыт.");
// // //     }
// // // }

// // // void MainWindow::enableChannel(int userChannel) {
// // //     uint8_t realChannel = static_cast<uint8_t>(userChannel);  // Если есть отображение, примените его здесь
// // //     uint16_t pwmValue = ui->brightnessSlider->value();  // Получаем значение яркости из слайдера
// // //     sendPwmValueToChannel(realChannel, pwmValue);
// // // }

// // // void MainWindow::disableChannel(int userChannel) {
// // //     uint8_t realChannel = static_cast<uint8_t>(userChannel);
// // //     uint16_t pwmValue = 0;  // Устанавливаем яркость в 0 для выключения канала
// // //     sendPwmValueToChannel(realChannel, pwmValue);
// // // }

// // // void MainWindow::onTurnOnButtonClicked() {
// // //     for (int i = 0; i < channelRadioButtons.size(); ++i) {
// // //         if (channelRadioButtons[i]->isChecked()) {
// // //             enableChannel(i);
// // //         }
// // //     }
// // // }

// // // void MainWindow::onTurnOffButtonClicked() {
// // //     for (int i = 0; i < channelRadioButtons.size(); ++i) {
// // //         if (channelRadioButtons[i]->isChecked()) {
// // //             disableChannel(i);
// // //         }
// // //     }
// // // }


// // #include "MainWindow.h"
// // #include "ui_mainwindow.h"
// // #include <QSerialPortInfo>
// // #include <QMessageBox>
// // #include <QDebug>
// // #include <QGraphicsScene>
// // #include <QGraphicsView>
// // #include <QChartView>
// // #include <QBarSet>
// // #include <QBarSeries>
// // #include <QValueAxis>
// // #include <QBarCategoryAxis>

// // MainWindow::MainWindow(QWidget* parent)
// //     : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(new QSerialPort(this)) {
// //     ui->setupUi(this);
// //     spdlog::info("MainWindow initialized.");

// //     // Заполняем список доступных камер при запуске
// //     updateCameraList();
// //     //
// //       // Dock widget hitogram
   
// //  dockWidget_histogram = new QDockWidget("Histogram", this);
// //     // dockWidget_histogram->setWindowTitle("Histogram");
// //     dockWidget_histogram->resize(400, 300);
// //     // Инициализация graphics view
// //     graphicsView = new QGraphicsView(dockWidget_histogram);
// //     // graphicsView->setBackgroundBrush(Qt::black); // Устанавливаем белый фон
// //     // Создаем сцену и устанавливаем её в graphics view
// //     QGraphicsScene *scene = new QGraphicsScene(this);
// //     graphicsView->setScene(scene);
// //     // Устанавливаем graphics view как центральный виджет dock widget
// //     dockWidget_histogram->setWidget(graphicsView);
// //     // Добавляем dock widget в главное окно
// //     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);
// //     // Рисуем график
// //     // drawHist();

// //     // Получение изображений
// //     connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
// //     connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
// //     connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
// //     connect(ui->startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
// //     connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);

// //     // Работа с последовательным портом
// //     connect(ui->connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
// //     connect(ui->disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
// //     connect(ui->turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
// //     connect(ui->turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
// //     connect(ui->updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);

// //     // Управление экспозицией и усилением
// //     connect(ui->exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
// //     connect(ui->gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

// //     // Инициализируем список радиокнопок каналов
// //     channelRadioButtons = {
// //         ui->radioButton_1,
// //         ui->radioButton_2,
// //         ui->radioButton_3,
// //         ui->radioButton_4,
// //         ui->radioButton_5,
// //         ui->radioButton_6,
// //         ui->radioButton_7,
// //         ui->radioButton_8,
// //         ui->radioButton_9,
// //         ui->radioButton_10,
// //         ui->radioButton_11,
// //         ui->radioButton_12,
// //         ui->radioButton_13,
// //         ui->radioButton_14,
// //         ui->radioButton_15,
// //         ui->radioButton_16,
// //         ui->radioButton_17,
// //         ui->radioButton_18,
// //         ui->radioButton_19,
// //         ui->radioButton_20
// //     };

// //     // Инициализация гистограммы
// //     // chart = new QChart();
// //     // barSet = new QBarSet("Intensity");
// //     // barSeries = new QBarSeries();
// //     // barSeries->append(barSet);
// //     // chart->addSeries(barSeries);
// //     // chart->setTitle("Гистограмма интенсивности");
// //     // chart->setAnimationOptions(QChart::SeriesAnimations);

// //     // // Настройка осей
// //     // QBarCategoryAxis* axisX = new QBarCategoryAxis();
// //     // QStringList categories;
// //     // for (int i = 0; i < 256; ++i)
// //     //     categories << QString::number(i);
// //     // axisX->append(categories);
// //     // chart->addAxis(axisX, Qt::AlignBottom);
// //     // barSeries->attachAxis(axisX);

// //     // QValueAxis* axisY = new QValueAxis();
// //     // axisY->setRange(0, 1000); // Начальный диапазон, изменяется динамически
// //     // chart->addAxis(axisY, Qt::AlignLeft);
// //     // barSeries->attachAxis(axisY);

// //     // // Создаём QChartView и помещаем его в QGraphicsView
// //     // chartView = new QChartView(chart);
// //     // chartView->setRenderHint(QPainter::Antialiasing);

// //     // QGraphicsScene* scene = new QGraphicsScene(this);
// //     // scene->addWidget(chartView);
// //     // // ui->graphicsView->setScene(scene);
// // }

// // MainWindow::~MainWindow() {
// //     isCapturingVideo = false;
// //     if (videoCaptureThread.joinable()) {
// //         videoCaptureThread.join();
// //     }

// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //     }

// //     delete ui;
// //     spdlog::info("MainWindow destroyed.");
// // }


// // void MainWindow::drawHist() {
// //     using namespace Qt;

// //     QLineSeries *series = new QLineSeries();
// //     series->append(0, 0);
// //     series->append(1, 1);
// //     series->append(2, 4);
// //     series->append(3, 9);
// //     series->append(4, 16);

// //     QChart *chart = new QChart();
// //     chart->addSeries(series);
// //     chart->createDefaultAxes();
// //     chart->setTitle("Simple Line Chart Example");

// //     QChartView *chartView = new QChartView(chart);
// //     chartView->setRenderHint(QPainter::Antialiasing);

// //     dockWidget_histogram->setWidget(chartView); // Устанавливаем график в dock widget
// // }


// // void MainWindow::updateCameraList() {
// //     auto cameras = cameraGUI.detectCameras();
// //     ui->cameraComboBox->clear();
// //     for (const auto& camera : cameras) {
// //         ui->cameraComboBox->addItem(QString::fromStdString(camera));
// //     }
// //     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// // }

// // void MainWindow::onConnectButtonClicked() {
// //     QString selectedCamera = ui->cameraComboBox->currentText();
// //     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
// //         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
// //     } else {
// //         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
// //     }
// // }

// // void MainWindow::onDisconnectButtonClicked() {
// //     cameraGUI.disconnectCamera();
// //     spdlog::info("Camera disconnected.");
// // }

// // void MainWindow::onCaptureButtonClicked() {
// //     if (isCapturingVideo) {
// //         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
// //         return;
// //     }

// //     spdlog::info("Capturing image...");
// //     std::thread([this]() {
// //         if (!cameraGUI.isConnected()) {
// //             spdlog::warn("Camera is not connected. Capture is not possible.");
// //             return;
// //         }

// //         cv::Mat capturedImage = cameraGUI.captureImage();
// //         if (capturedImage.empty()) {
// //             spdlog::error("Error: Image capture failed.");
// //             return;
// //         }
// //         updateLabelWithImage(capturedImage);
// //         // updateHistogram(capturedImage);
// //         spdlog::info("Image successfully updated in QLabel.");
// //     }).detach();
// // }

// // void MainWindow::onStartVideoButtonClicked() {
// //     if (isCapturingVideo) {
// //         spdlog::info("Video capture is already running.");
// //         return;
// //     }
// //     if (!cameraGUI.isConnected()) {
// //         spdlog::warn("Camera is not connected. Cannot start video capture.");
// //         return;
// //     }
// //     isCapturingVideo = true;
// //     cameraGUI.startGrabbing();

// //     videoCaptureThread = std::thread([this]() {
// //         while (isCapturingVideo) {
// //             cv::Mat frame = cameraGUI.retrieveImage();
// //             if (frame.empty()) {
// //                 spdlog::error("Failed to capture frame.");
// //                 continue;
// //             }
// //             updateLabelWithImage(frame);
// //             // updateHistogram(frame);
// //             std::this_thread::sleep_for(std::chrono::milliseconds(30));
// //         }
// //         cameraGUI.stopGrabbing();
// //     });
// // }

// // void MainWindow::onStopButtonClicked() {
// //     if (!isCapturingVideo) {
// //         spdlog::info("Video capture is not running.");
// //         return;
// //     }
// //     isCapturingVideo = false;
// //     if (videoCaptureThread.joinable()) {
// //         videoCaptureThread.join();
// //     }
// //     spdlog::info("Video capture stopped.");
// // }

// // void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
// //     QPixmap image = MatToPixmap(mat);
// //     if (!image.isNull()) {
// //         QMetaObject::invokeMethod(this, [this, image]() {
// //             int w = ui->photoLabel->width();
// //             int h = ui->photoLabel->height();
// //             ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));
// //         }, Qt::QueuedConnection);
// //     } else {
// //         spdlog::error("Error converting image to QPixmap.");
// //     }
// // }

// // QPixmap MainWindow::MatToPixmap(cv::Mat src) {
// //     QImage::Format format = QImage::Format_Grayscale8;
// //     int bpp = src.channels();
// //     if (bpp == 3)
// //         format = QImage::Format_RGB888;
// //     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
// //     if (bpp == 3)
// //         return QPixmap::fromImage(img.rgbSwapped());
// //     return QPixmap::fromImage(img);
// // }

// // void MainWindow::closeEvent(QCloseEvent* event) {
// //     onStopButtonClicked();  // Останавливаем захват видео, если он запущен
// //     QMainWindow::closeEvent(event);
// // }

// // void MainWindow::populateSerialPortList() {
// //     ui->serialPortComboBox->clear();
// //     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
// //         ui->serialPortComboBox->addItem(info.portName());
// //     }
// // }

// // void MainWindow::onConnectSerialPortClicked() {
// //     QString portName = ui->serialPortComboBox->currentText();
// //     if (portName.isEmpty()) {
// //         spdlog::warn("Выберите последовательный порт.");
// //         return;
// //     }
// //     serialPort->setPortName(portName);
// //     serialPort->setBaudRate(QSerialPort::Baud115200);
// //     serialPort->setDataBits(QSerialPort::Data8);
// //     serialPort->setParity(QSerialPort::NoParity);
// //     serialPort->setStopBits(QSerialPort::OneStop);
// //     if (serialPort->open(QIODevice::ReadWrite)) {
// //         spdlog::info("Последовательный порт открыт.");
// //     } else {
// //         spdlog::error("Не удалось открыть последовательный порт.");
// //     }
// // }

// // void MainWindow::onDisconnectSerialPortClicked() {
// //     if (serialPort->isOpen()) {
// //         serialPort->close();
// //         spdlog::info("Последовательный порт закрыт.");
// //     }
// // }

// // void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
// //     uint8_t pwmLsb = pwmValue & 0xFF;
// //     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
// //     QByteArray bytesToSend;
// //     bytesToSend.append(0x01);  // Команда включения канала
// //     bytesToSend.append(channelNumber);
// //     bytesToSend.append(pwmMsb);
// //     bytesToSend.append(pwmLsb);

// //     if (serialPort->isOpen()) {
// //         serialPort->write(bytesToSend);
// //         serialPort->flush();
// //         spdlog::info("Отправлена команда: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
// //     } else {
// //         spdlog::warn("Последовательный порт не открыт.");
// //     }
// // }

// // void MainWindow::enableChannel(int userChannel) {
// //     if (channelMapping.contains(userChannel)) {
// //         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
// //         uint16_t pwmValue = ui->brightnessSlider->value();  // Получаем значение яркости из слайдера
// //         sendPwmValueToChannel(realChannel, pwmValue);
// //     } else {
// //         spdlog::warn("Неверный номер пользовательского канала: {}", userChannel);
// //     }
// // }

// // void MainWindow::disableChannel(int userChannel) {
// //     if (channelMapping.contains(userChannel)) {
// //         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
// //         uint16_t pwmValue = 0;  // Устанавливаем яркость в 0 для выключения канала
// //         sendPwmValueToChannel(realChannel, pwmValue);
// //     } else {
// //         spdlog::warn("Неверный номер пользовательского канала: {}", userChannel);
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

// // void MainWindow::onExposureSliderValueChanged(int value) {
// //     cameraGUI.setExposure(static_cast<double>(value));
// //     ui->exposureLabel->setText(QString("Экспозиция: %1").arg(value));
// //     spdlog::info("Установлено значение экспозиции: {}", value);
// // }

// // void MainWindow::onGainSliderValueChanged(int value) {
// //     cameraGUI.setGain(static_cast<double>(value));
// //     ui->gainLabel->setText(QString("Усиление: %1").arg(value));
// //     spdlog::info("Установлено значение усиления: {}", value);
// // }

// // // void MainWindow::updateHistogram(const cv::Mat& image) {
// // //     // Преобразуем изображение в формат Grayscale, если оно цветное
// // //     cv::Mat grayImage;
// // //     if (image.channels() == 3) {
// // //         cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
// // //     } else {
// // //         grayImage = image.clone();
// // //     }

// // //     // Вычисляем гистограмму
// // //     int histSize = 256;
// // //     float range[] = { 0, 256 };
// // //     const float* histRange = { range };
// // //     cv::Mat hist;
// // //     cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

// // //     // Обновляем данные в barSet
// // // for (int i = 0; i < barSet->count(); ++i) {
// // //     barSet->replace(i, 0);  // or another default value
// // // }
// // //     for (int i = 0; i < histSize; ++i) {
// // //         barSet->append(hist.at<float>(i));
// // //     }

// // //     // Обновляем диапазон Y-оси, если необходимо
// // //     float maxVal = hist.at<float>(0);
// // //     for (int i = 1; i < histSize; ++i) {
// // //         if (hist.at<float>(i) > maxVal)
// // //             maxVal = hist.at<float>(i);
// // //     }

// // //     QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
// // //     if (axisY) {
// // //         axisY->setRange(0, maxVal * 1.1);  // Немного увеличиваем верхнюю границу
// // //     }
// // // }
// #include "mainwindow.h"
//  #include "ui_mainwindow.h"
// #include <QSerialPortInfo>
// #include <QMessageBox>
// #include <QDebug>
// #include <QGraphicsScene>
// #include <QMenuBar>
// #include <QVBoxLayout>
// #include <QHBoxLayout>
// #include <QPushButton>
// #include <QComboBox>


// MainWindow::MainWindow(QWidget* parent)
//     : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(new QSerialPort(this)) {
//     ui->setupUi(this);
//     spdlog::info("MainWindow initialized.");

//     // Initialize channel mapping
//     channelMapping = {
//         {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
//         {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
//         {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
//         {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
//     };

//     // Create menu bar
//     QMenuBar* menuBar = this->menuBar();

//     // Create the "View" menu
//     viewMenu = menuBar->addMenu(tr("View"));

//     // Create actions to toggle dock widgets
//     toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
//     toggleSerialCameraDockAction->setCheckable(true);
//     toggleSerialCameraDockAction->setChecked(true);

//     toggleHistogramDockAction = new QAction(tr("Histogram"), this);
//     toggleHistogramDockAction->setCheckable(true);
//     toggleHistogramDockAction->setChecked(true);

//     toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
//     toggleLEDControlDockAction->setCheckable(true);
//     toggleLEDControlDockAction->setChecked(true);

//     // Add actions to the "View" menu
//     viewMenu->addAction(toggleSerialCameraDockAction);
//     viewMenu->addAction(toggleHistogramDockAction);
//     viewMenu->addAction(toggleLEDControlDockAction);

//     // Connect the actions to slots
//     connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
//     connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
//     connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

//     // Create dock widgets
//     // 1. Serial Port and Camera Dock Widget
//     dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
//     addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

//     QWidget* widgetSerialCamera = new QWidget();
//     QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

//     // Camera controls
//     QPushButton* updateCameraButton = new QPushButton(tr("Find Cameras"));
//     QComboBox* cameraComboBox = new QComboBox();
//     QPushButton* connectButton = new QPushButton(tr("Connect Camera"));
//     QPushButton* disconnectButton = new QPushButton(tr("Disconnect Camera"));

//     // Serial port controls
//     QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
//     QComboBox* serialPortComboBox = new QComboBox();
//     QPushButton* connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
//     QPushButton* disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

//     // Exposure and gain sliders
//     QSlider* exposureSlider = new QSlider(Qt::Horizontal);
//     exposureSlider->setMinimum(10);
//     exposureSlider->setMaximum(10000000);
//     exposureSlider->setValue(10000); // Default value
//     QLabel* exposureLabel = new QLabel(tr("Exposure: 10000"));

//     QSlider* gainSlider = new QSlider(Qt::Horizontal);
//     gainSlider->setMinimum(0);
//     gainSlider->setMaximum(100);
//     gainSlider->setValue(0); // Default value
//     QLabel* gainLabel = new QLabel(tr("Gain: 0"));
//     //Frame Capture Buttons
//      QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
//      QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
//      QPushButton* stopButton = new QPushButton(tr("Stop"));

//     // Add controls to the layout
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
//     // layoutSerialCamera->addWidget(exposureLabel);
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

//     // Create the radio buttons for the channels
//     for (int i = 0; i < 20; ++i) {
//         QRadioButton* radioButton = new QRadioButton(tr("Channel %1").arg(i + 1));
//         layoutLEDControl->addWidget(radioButton);
//         channelRadioButtons.append(radioButton);
//     }

//     // Add turn on and turn off buttons
//     QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
//     QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
//     layoutLEDControl->addWidget(turnOnButton);
//     layoutLEDControl->addWidget(turnOffButton);

//     // Brightness slider
//     QSlider* brightnessSlider = new QSlider(Qt::Horizontal);
//     brightnessSlider->setRange(0, 1000);
//     brightnessSlider->setValue(500); // Default brightness
//     layoutLEDControl->addWidget(new QLabel(tr("Brightness")));
//     layoutLEDControl->addWidget(brightnessSlider);

//     widgetLEDControl->setLayout(layoutLEDControl);
//     dockWidget_LEDControl->setWidget(widgetLEDControl);

//     // 3. Histogram Dock Widget
//     dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
//     addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

//     // Initialize histogram components
//     chart = new QChart();
//     chart->setTitle("Histogram");

//     barSet = new QBarSet("Intensity");
//     for (int i = 0; i < 256; ++i)
//         barSet->append(0);

//     barSeries = new QBarSeries();
//     barSeries->append(barSet);

//     chart->addSeries(barSeries);
//     chart->setAnimationOptions(QChart::NoAnimation);

//     // Set up axes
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

//     // Create chart view and set it in the dock widget
//     chartView = new QChartView(chart);
//     chartView->setRenderHint(QPainter::Antialiasing);
//     dockWidget_histogram->setWidget(chartView);

//     // Setup central widget (e.g., image display)
//     ui->photoLabel->setAlignment(Qt::AlignCenter);

//     // Connect signals and slots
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

//     // Store pointers to controls for later use
//     // this->updateCameraButton = updateCameraButton;
//     // this->cameraComboBox = cameraComboBox;
//     // this->connectButton = connectButton;
//     // this->disconnectButton = disconnectButton;

//     // this->updateSerialPortsButton = updateSerialPortsButton;
//     // this->serialPortComboBox = serialPortComboBox;
//     // this->connectSerialPortButton = connectSerialPortButton;
//     // this->disconnectSerialPortButton = disconnectSerialPortButton;

//     // this->exposureSlider = exposureSlider;
//     // this->gainSlider = gainSlider;
//     // this->exposureLabel = exposureLabel;
//     // this->gainLabel = gainLabel;
//     // this->brightnessSlider = brightnessSlider;

//     // Initialize camera and serial port lists
//     updateCameraList();
//     populateSerialPortList();
// }

// MainWindow::~MainWindow() {
//     isCapturingVideo = false;
//     if (videoCaptureThread.joinable()) {
//         videoCaptureThread.join();
//     }

//     if (serialPort->isOpen()) {
//         serialPort->close();
//     }

//     delete ui;
//     spdlog::info("MainWindow destroyed.");
// }

// void MainWindow::updateCameraList() {
//     auto cameras = cameraGUI.detectCameras();
//     // cameraComboBox->clear();
//     for (const auto& camera : cameras) {
//         cameraComboBox->addItem(QString::fromStdString(camera));
//     }
//     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// }

// void MainWindow::onConnectButtonClicked() {
//     QString selectedCamera = cameraComboBox->currentText();
//     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
//         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
//     } else {
//         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
//     }
// }

// void MainWindow::onDisconnectButtonClicked() {
//     cameraGUI.disconnectCamera();
//     spdlog::info("Camera disconnected.");
// }

// void MainWindow::onCaptureButtonClicked() {
//     if (isCapturingVideo) {
//         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
//         return;
//     }

//     spdlog::info("Capturing image...");
//     std::thread([this]() {
//         if (!cameraGUI.isConnected()) {
//             spdlog::warn("Camera is not connected. Capture is not possible.");
//             return;
//         }

//         cv::Mat capturedImage = cameraGUI.captureImage();
//         if (capturedImage.empty()) {
//             spdlog::error("Error: Image capture failed.");
//             return;
//         }
//         updateLabelWithImage(capturedImage);
//         spdlog::info("Image successfully updated in QLabel.");
//     }).detach();
// }

// void MainWindow::onStartVideoButtonClicked() {
//     if (isCapturingVideo) {
//         spdlog::info("Video capture is already running.");
//         return;
//     }
//     if (!cameraGUI.isConnected()) {
//         spdlog::warn("Camera is not connected. Cannot start video capture.");
//         return;
//     }
//     isCapturingVideo = true;
//     cameraGUI.startGrabbing();

//     videoCaptureThread = std::thread([this]() {
//         while (isCapturingVideo) {
//             cv::Mat frame = cameraGUI.retrieveImage();
//             if (frame.empty()) {
//                 spdlog::error("Failed to capture frame.");
//                 continue;
//             }
//             updateLabelWithImage(frame);
//             std::this_thread::sleep_for(std::chrono::milliseconds(30));
//         }
//         cameraGUI.stopGrabbing();
//     });
// }

// void MainWindow::onStopButtonClicked() {
//     if (!isCapturingVideo) {
//         spdlog::info("Video capture is not running.");
//         return;
//     }
//     isCapturingVideo = false;
//     if (videoCaptureThread.joinable()) {
//         videoCaptureThread.join();
//     }
//     spdlog::info("Video capture stopped.");
// }

// void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
//     QPixmap image = MatToPixmap(mat);
//     if (!image.isNull()) {
//         QMetaObject::invokeMethod(this, [this, image, mat]() {
//             int w = ui->photoLabel->width();
//             int h = ui->photoLabel->height();
//             ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));

//             // Update the histogram
//             updateHistogram(mat);
//         }, Qt::QueuedConnection);
//     } else {
//         spdlog::error("Error converting image to QPixmap.");
//     }
// }

// QPixmap MainWindow::MatToPixmap(cv::Mat src) {
//     QImage::Format format = QImage::Format_Grayscale8;
//     int bpp = src.channels();
//     if (bpp == 3)
//         format = QImage::Format_RGB888;
//     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
//     if (bpp == 3)
//         return QPixmap::fromImage(img.rgbSwapped());
//     return QPixmap::fromImage(img);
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
//     onStopButtonClicked();  // Stop video capture if running
//     QMainWindow::closeEvent(event);
// }

// void MainWindow::populateSerialPortList() {
//     serialPortComboBox->clear();
//     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
//         serialPortComboBox->addItem(info.portName());
//     }
// }

// void MainWindow::onConnectSerialPortClicked() {
//     QString portName = serialPortComboBox->currentText();
//     if (portName.isEmpty()) {
//         spdlog::warn("Select a serial port.");
//         return;
//     }
//     serialPort->setPortName(portName);
//     serialPort->setBaudRate(QSerialPort::Baud115200);
//     serialPort->setDataBits(QSerialPort::Data8);
//     serialPort->setParity(QSerialPort::NoParity);
//     serialPort->setStopBits(QSerialPort::OneStop);
//     if (serialPort->open(QIODevice::ReadWrite)) {
//         spdlog::info("Serial port opened.");
//     } else {
//         spdlog::error("Failed to open serial port.");
//     }
// }

// void MainWindow::onDisconnectSerialPortClicked() {
//     if (serialPort->isOpen()) {
//         serialPort->close();
//         spdlog::info("Serial port closed.");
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
//     }
// }

// void MainWindow::enableChannel(int userChannel) {
//     if (channelMapping.contains(userChannel)) {
//         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
//         uint16_t pwmValue = brightnessSlider->value();  // Get brightness from slider
//         sendPwmValueToChannel(realChannel, pwmValue);
//     } else {
//         spdlog::warn("Invalid user channel number: {}", userChannel);
//     }
// }

// void MainWindow::disableChannel(int userChannel) {
//     if (channelMapping.contains(userChannel)) {
//         uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
//         uint16_t pwmValue = 0;  // Set brightness to 0 to turn off channel
//         sendPwmValueToChannel(realChannel, pwmValue);
//     } else {
//         spdlog::warn("Invalid user channel number: {}", userChannel);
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

// void MainWindow::onExposureSliderValueChanged(int value) {
//     cameraGUI.setExposure(static_cast<double>(value));
//     exposureLabel->setText(QString("Exposure: %1").arg(value));
//     spdlog::info("Exposure set to {}", value);
// }

// void MainWindow::onGainSliderValueChanged(int value) {
//     cameraGUI.setGain(static_cast<double>(value));
//    gainLabel->setText(QString("Gain: %1").arg(value));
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
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QDebug>
#include <QGraphicsScene>
#include <QMenuBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(new QSerialPort(this)), videoTimer(new QTimer(this)) {
    ui->setupUi(this);
    spdlog::info("MainWindow initialized.");

    // Initialize channel mapping
    channelMapping = {
        {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
        {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
        {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
        {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
    };

    // Create menu bar
    QMenuBar* menuBar = this->menuBar();

    // Create the "View" menu
    viewMenu = menuBar->addMenu(tr("View"));

    // Create actions to toggle dock widgets
    toggleSerialCameraDockAction = new QAction(tr("Serial Port and Camera"), this);
    toggleSerialCameraDockAction->setCheckable(true);
    toggleSerialCameraDockAction->setChecked(true);

    toggleHistogramDockAction = new QAction(tr("Histogram"), this);
    toggleHistogramDockAction->setCheckable(true);
    toggleHistogramDockAction->setChecked(true);

    toggleLEDControlDockAction = new QAction(tr("LED Control Panel"), this);
    toggleLEDControlDockAction->setCheckable(true);
    toggleLEDControlDockAction->setChecked(true);

    // Add actions to the "View" menu
    viewMenu->addAction(toggleSerialCameraDockAction);
    viewMenu->addAction(toggleHistogramDockAction);
    viewMenu->addAction(toggleLEDControlDockAction);

    // Connect the actions to slots
    connect(toggleSerialCameraDockAction, &QAction::toggled, this, &MainWindow::toggleSerialCameraDock);
    connect(toggleHistogramDockAction, &QAction::toggled, this, &MainWindow::toggleHistogramDock);
    connect(toggleLEDControlDockAction, &QAction::toggled, this, &MainWindow::toggleLEDControlDock);

    // Create dock widgets
    // 1. Serial Port and Camera Dock Widget
    dockWidget_serialCamera = new QDockWidget(tr("Serial Port and Camera"), this);
    addDockWidget(Qt::LeftDockWidgetArea, dockWidget_serialCamera);

    QWidget* widgetSerialCamera = new QWidget();
    QVBoxLayout* layoutSerialCamera = new QVBoxLayout();

    // Camera controls
    updateCameraButton = new QPushButton(tr("Find Cameras"));
    cameraComboBox = new QComboBox();
    connectButton = new QPushButton(tr("Connect Camera"));
    disconnectButton = new QPushButton(tr("Disconnect Camera"));

    // Serial port controls
    QPushButton* updateSerialPortsButton = new QPushButton(tr("Find Serial Ports"));
    serialPortComboBox = new QComboBox();
    connectSerialPortButton = new QPushButton(tr("Connect Serial Port"));
    disconnectSerialPortButton = new QPushButton(tr("Disconnect Serial Port"));

    // Exposure and gain sliders
    exposureSlider = new QSlider(Qt::Horizontal);
    exposureSlider->setMinimum(10);
    exposureSlider->setMaximum(10000000);
    exposureSlider->setValue(10000); // Default value
    exposureLabel = new QLabel(tr("Exposure: 10000"));

    gainSlider = new QSlider(Qt::Horizontal);
    gainSlider->setMinimum(0);
    gainSlider->setMaximum(100);
    gainSlider->setValue(0); // Default value
    gainLabel = new QLabel(tr("Gain: 0"));

    // Frame Capture Buttons
    QPushButton* captureButton = new QPushButton(tr("Capture One Frame"));
    QPushButton* startVideoButton = new QPushButton(tr("Start Video"));
    QPushButton* stopButton = new QPushButton(tr("Stop"));

    // Add controls to the layout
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
    layoutSerialCamera->addWidget(startVideoButton);
    layoutSerialCamera->addWidget(stopButton);

    widgetSerialCamera->setLayout(layoutSerialCamera);
    dockWidget_serialCamera->setWidget(widgetSerialCamera);

    // 2. LED Control Dock Widget
    dockWidget_LEDControl = new QDockWidget(tr("LED Control Panel"), this);
    addDockWidget(Qt::RightDockWidgetArea, dockWidget_LEDControl);

    QWidget* widgetLEDControl = new QWidget();
    QVBoxLayout* layoutLEDControl = new QVBoxLayout();

    QRadioButton* radioButton_1;
    radioButton_1 = new QRadioButton();
    QRadioButton* radioButton_2;
    radioButton_2 = new QRadioButton();
    QRadioButton* radioButton_3;
    radioButton_3 = new QRadioButton();
    QRadioButton* radioButton_4;
    radioButton_4 = new QRadioButton();
    QRadioButton* radioButton_5;
    radioButton_5 = new QRadioButton();
    QRadioButton* radioButton_6;
    radioButton_6 = new QRadioButton();
    QRadioButton* radioButton_7;
    radioButton_7 = new QRadioButton();
    QRadioButton* radioButton_8;
    radioButton_8 = new QRadioButton();
    QRadioButton* radioButton_9;
    radioButton_9 = new QRadioButton();
    QRadioButton* radioButton_10;
    radioButton_10 = new QRadioButton();
    QRadioButton* radioButton_11;
    radioButton_11 = new QRadioButton();
    QRadioButton* radioButton_12;
    radioButton_12 = new QRadioButton();
    QRadioButton* radioButton_13;
    radioButton_13 = new QRadioButton();
    QRadioButton* radioButton_14;
    radioButton_14 = new QRadioButton();
    QRadioButton* radioButton_15;
    radioButton_15 = new QRadioButton();
    QRadioButton* radioButton_16;
    radioButton_16 = new QRadioButton();
    QRadioButton* radioButton_17;
    radioButton_17 = new QRadioButton();
    QRadioButton* radioButton_18;
    radioButton_18 = new QRadioButton();
    QRadioButton* radioButton_19;
    radioButton_19 = new QRadioButton();
    QRadioButton* radioButton_20;
    radioButton_20 = new QRadioButton();

    // Create the radio buttons for the channels
    channelRadioButtons = {
        radioButton_1,
        radioButton_2,
        radioButton_3,
        radioButton_4,
        radioButton_5,
        radioButton_6,
        radioButton_7,
        radioButton_8,
        radioButton_9,
        radioButton_10,
        radioButton_11,
        radioButton_12,
        radioButton_13,
        radioButton_14,
        radioButton_15,
        radioButton_16,
        radioButton_17,
        radioButton_18,
        radioButton_19,
        radioButton_20
    };

    // Add radio buttons to the layout
    for(auto& radioButton : channelRadioButtons) {
        layoutLEDControl->addWidget(radioButton);
    }

    // Add turn on and turn off buttons
    QPushButton* turnOnButton = new QPushButton(tr("Turn On"));
    QPushButton* turnOffButton = new QPushButton(tr("Turn Off"));
    layoutLEDControl->addWidget(turnOnButton);
    layoutLEDControl->addWidget(turnOffButton);

    // Brightness slider
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(0, 1000);
    brightnessSlider->setValue(500); // Default brightness
    QLabel* brightnessLabel = new QLabel(tr("Brightness"));
    layoutLEDControl->addWidget(brightnessLabel);
    layoutLEDControl->addWidget(brightnessSlider);

    widgetLEDControl->setLayout(layoutLEDControl);
    dockWidget_LEDControl->setWidget(widgetLEDControl);

    // 3. Histogram Dock Widget
    dockWidget_histogram = new QDockWidget(tr("Histogram"), this);
    addDockWidget(Qt::BottomDockWidgetArea, dockWidget_histogram);

    // Initialize histogram components
    chart = new QChart();
    chart->setTitle("Histogram");

    barSet = new QBarSet("Intensity");
    for (int i = 0; i < 256; ++i)
        barSet->append(0);

    barSeries = new QBarSeries();
    barSeries->append(barSet);

    chart->addSeries(barSeries);
    chart->setAnimationOptions(QChart::NoAnimation);

    // Set up axes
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

    // Create chart view and set it in the dock widget
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    dockWidget_histogram->setWidget(chartView);

    // Setup central widget (e.g., image display)
    ui->photoLabel->setAlignment(Qt::AlignCenter);

    // Connect signals and slots
    // Image acquisition
    connect(updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
    connect(connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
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

    // Initialize camera and serial port lists
    updateCameraList();
    populateSerialPortList();

    // Initialize and connect the video timer
    connect(videoTimer, &QTimer::timeout, this, &MainWindow::captureFrame);
}

MainWindow::~MainWindow() {
    // Stop video capture if running
    if (videoTimer->isActive()) {
        videoTimer->stop();
        cameraGUI.stopGrabbing();
    }

    // Close serial port if open
    if (serialPort->isOpen()) {
        serialPort->close();
    }

    delete ui;
    spdlog::info("MainWindow destroyed.");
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
    if (videoTimer->isActive()) {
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
    videoTimer->start(30); // ~33 FPS
    spdlog::info("Video capture started using QTimer.");
    QMessageBox::information(this, "Информация", "Видео захват начат.");
}

void MainWindow::onStopButtonClicked() {
    if (!videoTimer->isActive()) {
        spdlog::info("Video capture is not running.");
        QMessageBox::information(this, "Информация", "Видео захват не запущен.");
        return;
    }

    videoTimer->stop();
    cameraGUI.stopGrabbing();
    spdlog::info("Video capture stopped.");
    QMessageBox::information(this, "Информация", "Видео захват остановлен.");
}

void MainWindow::onCaptureButtonClicked() {
    if (videoTimer->isActive()) {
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
        ui->photoLabel->setPixmap(image.scaled(ui->photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        spdlog::error("Error converting image to QPixmap.");
        QMessageBox::critical(this, "Ошибка", "Ошибка преобразования изображения.");
    }
}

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
    // Stop video capture if running
    if (videoTimer->isActive()) {
        videoTimer->stop();
        cameraGUI.stopGrabbing();
    }

    // Close serial port if open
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

void MainWindow::onConnectButtonClicked() {
    QString selectedCamera = cameraComboBox->currentText();
    if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
        spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
    } else {
        spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
    }
}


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

void MainWindow::onExposureSliderValueChanged(int value) {
    cameraGUI.setExposure(static_cast<double>(value));
    exposureLabel->setText(QString("Exposure: %1").arg(value));
    spdlog::info("Exposure set to {}", value);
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
