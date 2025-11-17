// #include "hyperspectral/ui/MainWindow.hpp"
// #include "hyperspectral/ui/PlayerOneQtWorker.hpp"


// #include <utility>

// #include <QPushButton>
// #include <QVBoxLayout>
// #include <QWidget>

// namespace hyperspectral::ui {

// MainWindow::MainWindow(
//     QWidget* parent,
//     std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline)
//     : QMainWindow(parent),
//       m_pipeline(std::move(pipeline)) {
//     createSimpleUi();
// }

// void MainWindow::createSimpleUi() {
//     auto* centralWidget = new QWidget(this);
//     auto* layout = new QVBoxLayout(centralWidget);

//     auto* buttonDummy = new QPushButton("Run dummy acquisition", centralWidget);
//     auto* buttonPhoto = new QPushButton("Сделать снимок", centralWidget);

//     layout->addWidget(buttonDummy);
//     layout->addWidget(buttonPhoto);
//     centralWidget->setLayout(layout);

//     setCentralWidget(centralWidget);
//     setWindowTitle("Hyperspectral Scanner");

//     connect(buttonDummy, &QPushButton::clicked, [this]() {
//         runDummyAcquisition();
//     });

//     // ← вот это действие нам нужно
//     connect(buttonPhoto, &QPushButton::clicked, [this]() {
//         if (worker) 
//             worker->requestCapture();
//     });

//     worker = new PlayerOneQtWorker(0);

//     connect(worker, &PlayerOneQtWorker::frameReady,
//             this, &MainWindow::onFrameReady);

//     connect(worker, &PlayerOneQtWorker::errorOccured,
//             this, &MainWindow::onError);
// }


// void MainWindow::runDummyAcquisition() {
//     if (!m_pipeline) {
//         return;
//     }

//     hyperspectral::core::AcquisitionSettings settings;
//     settings.width = 64;
//     settings.height = 48;
//     settings.bands = 8;
//     settings.exposureTimeMilliseconds = 10.0;
//     settings.ledChannelSequence = {0, 1, 2, 3};

//     hyperspectral::core::HyperCube cube =
//         m_pipeline->runSingleAcquisition(settings);

//     if (!cube.isEmpty()) {
//         setWindowTitle("Hyperspectral Scanner - last acquisition succeeded");
//     } else {
//         setWindowTitle("Hyperspectral Scanner - acquisition failed");
//     }
// }


// void MainWindow::onFrameReady(const cv::Mat& frame)
// {
//     qDebug("Frame received: %dx%d", frame.cols, frame.rows);

//     // Используем OpenCV для сохранения
//     std::string filename = "snapshot_" + 
//         std::to_string(std::time(nullptr)) + ".png";

//     if (cv::imwrite(filename, frame)) {
//         qDebug("Saved: %s", filename.c_str());
//         setWindowTitle("Saved snapshot!");
//     } else {
//         setWindowTitle("Failed to save snapshot");
//     }
// }


// void MainWindow::onError(const QString& message)
// {
//     // Пример: вывести ошибку в title окна
//     setWindowTitle("Camera error: " + message);
// }




// } // namespace hyperspectral::ui




#include "hyperspectral/ui/MainWindow.hpp"
#include "hyperspectral/ui/PlayerOneQtWorker.hpp"

#include <utility>
#include <string>
#include <stdexcept>

#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QDateTime>
#include <QMessageBox>

#include <opencv2/imgcodecs.hpp>

namespace hyperspectral::ui {

MainWindow::MainWindow(
    QWidget* parent,
    std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline)
    : QMainWindow(parent),
      m_pipeline(std::move(pipeline)),
      m_worker(nullptr)
{
    createSimpleUi();
}
 

void MainWindow::createSimpleUi()
{
    auto* centralWidget = new QWidget(this);
    auto* layout = new QVBoxLayout(centralWidget);

    auto* dummyButton   = new QPushButton("Run dummy acquisition", centralWidget);
    auto* captureButton = new QPushButton("Capture Player One frame", centralWidget);

    layout->addWidget(dummyButton);
    layout->addWidget(captureButton);

    centralWidget->setLayout(layout);
    setCentralWidget(centralWidget);
    setWindowTitle("Hyperspectral Scanner");

    // Кнопка dummy-пайплайна
    QObject::connect(dummyButton, &QPushButton::clicked, [this]() {
        runDummyAcquisition();
    });

    //
    // --- Пытаемся создать воркер камеры Player One ---
    //
    m_worker = nullptr;

    try {
        const int count = hyperspectral::devices::PlayerOneCameraDevice::getCameraCount();
if (count <= 0) {
    QMessageBox::warning(this,
                         "No cameras",
                         "Player One SDK reports no connected cameras.\n"
                         "Please connect a camera and restart the app.");
    captureButton->setEnabled(false);
    return;
}

auto names = hyperspectral::devices::PlayerOneCameraDevice::getCameraNames();
QString list = "Detected cameras:\n";
for (const auto& n : names) list += " - " + QString::fromStdString(n) + "\n";

QMessageBox::information(this,
                         "Camera detection",
                         list);


                         
        m_worker = new PlayerOneQtWorker(0, this);

        // Если воркер успешно создан — подключаем сигналы/слоты
        QObject::connect(captureButton,
                         &QPushButton::clicked,
                         m_worker,
                         &PlayerOneQtWorker::requestCapture);

        QObject::connect(m_worker,
                         &PlayerOneQtWorker::frameReady,
                         this,
                         &MainWindow::onFrameReady);

        QObject::connect(m_worker,
                         &PlayerOneQtWorker::errorOccured,
                         this,
                         &MainWindow::onError);
    }
    catch (const std::exception& e) {
        // Если камера не инициализировалась — окно всё равно показываем,
        // просто отключаем кнопку и показываем ошибку.
        captureButton->setEnabled(false);

        const QString msg = QStringLiteral("Failed to init Player One camera: ")
                            + QString::fromLocal8Bit(e.what());

        setWindowTitle(msg);

        QMessageBox::warning(this,
                             QStringLiteral("Camera initialization error"),
                             msg);
    }
}

void MainWindow::runDummyAcquisition()
{
    if (!m_pipeline) {
        setWindowTitle("No pipeline available");
        return;
    }

    hyperspectral::core::AcquisitionSettings settings;
    settings.width                     = 64;
    settings.height                    = 48;
    settings.bands                     = 8;
    settings.exposureTimeMilliseconds  = 10.0;
    settings.ledChannelSequence        = {0, 1, 2, 3};

    hyperspectral::core::HyperCube cube =
        m_pipeline->runSingleAcquisition(settings);

    if (!cube.isEmpty()) {
        setWindowTitle("Hyperspectral Scanner - last acquisition succeeded");
    } else {
        setWindowTitle("Hyperspectral Scanner - acquisition failed");
    }
}

void MainWindow::onFrameReady(const cv::Mat& frame)
{
    if (frame.empty()) {
        setWindowTitle("Camera frame is empty");
        return;
    }

    const QDateTime now = QDateTime::currentDateTime();
    const QString   name = QString("playerone_%1.png")
                               .arg(now.toString("yyyyMMdd_hhmmss_zzz"));

    const std::string fileName = name.toStdString();

    const bool ok = cv::imwrite(fileName, frame);

    if (ok) {
        setWindowTitle("Saved: " + name);
    } else {
        setWindowTitle("Failed to save: " + name);
    }
}

void MainWindow::onError(const QString& message)
{
    setWindowTitle("Camera error: " + message);

    QMessageBox::critical(this,
                          QStringLiteral("Camera error"),
                          message);
}

} // namespace hyperspectral::ui
