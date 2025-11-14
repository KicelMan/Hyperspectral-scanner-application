#include "hyperspectral/ui/MainWindow.hpp"

#include <utility>

#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace hyperspectral::ui {

MainWindow::MainWindow(
    QWidget* parent,
    std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline)
    : QMainWindow(parent),
      m_pipeline(std::move(pipeline)) {
    createSimpleUi();
}

void MainWindow::createSimpleUi() {
    auto* centralWidget = new QWidget(this);
    auto* layout = new QVBoxLayout(centralWidget);

    auto* button = new QPushButton("Run dummy acquisition", centralWidget);

    layout->addWidget(button);
    centralWidget->setLayout(layout);

    setCentralWidget(centralWidget);
    setWindowTitle("Hyperspectral Scanner");

    QObject::connect(button, &QPushButton::clicked, [this]() {
        runDummyAcquisition();
    });
}

void MainWindow::runDummyAcquisition() {
    if (!m_pipeline) {
        return;
    }

    hyperspectral::core::AcquisitionSettings settings;
    settings.width = 64;
    settings.height = 48;
    settings.bands = 8;
    settings.exposureTimeMilliseconds = 10.0;
    settings.ledChannelSequence = {0, 1, 2, 3};

    hyperspectral::core::HyperCube cube =
        m_pipeline->runSingleAcquisition(settings);

    if (!cube.isEmpty()) {
        setWindowTitle("Hyperspectral Scanner - last acquisition succeeded");
    } else {
        setWindowTitle("Hyperspectral Scanner - acquisition failed");
    }
}

} // namespace hyperspectral::ui
