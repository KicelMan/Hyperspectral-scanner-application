#include "DriftWindow.h"
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>

DriftWindow::DriftWindow(QWidget* parent) : QDialog(parent) {
    setupUI();
}

DriftWindow::~DriftWindow() {
    // Все созданные объекты автоматически удаляются родительским классом
}

void DriftWindow::setupUI() {
    QVBoxLayout* layout = new QVBoxLayout(this);

    // График
    driftSeries = new QLineSeries();
    QChart* chart = new QChart();
    chart->addSeries(driftSeries);
    chart->createDefaultAxes();
    chart->setTitle("Drift Analysis");
    chartView = new QChartView(chart);
    layout->addWidget(chartView);

    // Таблица
    driftTable = new QTableWidget(this);
    layout->addWidget(driftTable);

    // Визуализация смещений
    driftScene = new QGraphicsScene(this);
    driftView = new QGraphicsView(driftScene, this);
    driftView->setMinimumSize(400, 400);
    layout->addWidget(driftView);

    setLayout(layout);
}

void DriftWindow::setDriftData(const std::vector<double>& drifts, 
                               const std::vector<std::vector<double>>& detailedDrifts, 
                               const std::vector<cv::Mat>& images, 
                               const cv::Size& patternSize) {
    updateChart(drifts);
    updateTable(detailedDrifts);

    // Дополнительно добавляем визуализацию
    visualizeDrift(images, detailedDrifts, patternSize);
}


void DriftWindow::updateChart(const std::vector<double>& drifts) {
    driftSeries->clear();
    for (size_t i = 0; i < drifts.size(); ++i) {
        driftSeries->append(i, drifts[i]);
    }
}

void DriftWindow::updateTable(const std::vector<std::vector<double>>& detailedDrifts) {
    driftTable->clear();
    driftTable->setRowCount(detailedDrifts.size());
    driftTable->setColumnCount(detailedDrifts[0].size());

    for (size_t i = 0; i < detailedDrifts.size(); ++i) {
        for (size_t j = 0; j < detailedDrifts[i].size(); ++j) {
            driftTable->setItem(i, j, new QTableWidgetItem(QString::number(detailedDrifts[i][j])));
        }
    }
}


void DriftWindow::visualizeDrift(const std::vector<cv::Mat>& images, 
                                 const std::vector<std::vector<double>>& detailedDrifts, 
                                 const cv::Size& patternSize) {
    driftScene->clear();

    if (images.empty() || detailedDrifts.empty()) return;

    // Используем первое изображение для отображения
    cv::Mat baseImage = images[0].clone();
    cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

    // Ищем углы на всех изображениях
    std::vector<std::vector<cv::Point2f>> allCorners;
    for (const auto& image : images) {
        std::vector<cv::Point2f> corners;
        bool found = cv::findChessboardCorners(image, patternSize, corners);
        allCorners.push_back(found ? corners : std::vector<cv::Point2f>());
    }

    const auto& referenceCorners = allCorners[0];
    for (size_t channel = 1; channel < allCorners.size(); ++channel) {
        if (allCorners[channel].empty()) continue;

        const auto& corners = allCorners[channel];
        for (size_t i = 0; i < referenceCorners.size(); ++i) {
            cv::arrowedLine(baseImage, referenceCorners[i], corners[i], cv::Scalar(0, 0, 255), 2, cv::LINE_AA, 0, 0.1);
        }
    }

    // Конвертируем изображение в QPixmap
    QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
    QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
    driftScene->addPixmap(pixmap);
    driftScene->setSceneRect(pixmap.rect());
}
