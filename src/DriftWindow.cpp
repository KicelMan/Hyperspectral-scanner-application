// // // // #include "DriftWindow.h"
// // // // #include <QtCharts/QChart>
// // // // #include <QtCharts/QValueAxis>
// // // // #include <QVBoxLayout>
// // // // #include <QWheelEvent>
// // // // #include <QDialog>

// // // // DriftWindow::DriftWindow(QWidget* parent) : QDialog(parent), drawVectors(true), currentImageIndex(0) {
// // // //     setupUI();
// // // // }

// // // // DriftWindow::~DriftWindow() {}

// // // // void DriftWindow::setupUI() {
// // // //     QVBoxLayout* layout = new QVBoxLayout(this);

// // // //     // Ползунок для переключения изображений
// // // //     imageSlider = new QSlider(Qt::Horizontal, this);
// // // //     imageSlider->setTickPosition(QSlider::TicksBelow);
// // // //     imageSlider->setMinimum(0);
// // // //     layout->addWidget(imageSlider);
// // // //     connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

// // // //     // Чекбокс для включения/выключения векторов
// // // //     toggleVectors = new QCheckBox("Show Vectors", this);
// // // //     toggleVectors->setChecked(true);
// // // //     layout->addWidget(toggleVectors);
// // // //     connect(toggleVectors, &QCheckBox::toggled, this, &DriftWindow::onToggleVectors);

// // // //     // Кнопки для графика и таблицы
// // // //     showGraphButton = new QPushButton("Show Graph", this);
// // // //     layout->addWidget(showGraphButton);
// // // //     connect(showGraphButton, &QPushButton::clicked, this, &DriftWindow::onShowGraph);

// // // //     showTableButton = new QPushButton("Show Table", this);
// // // //     layout->addWidget(showTableButton);
// // // //     connect(showTableButton, &QPushButton::clicked, this, &DriftWindow::onShowTable);

// // // //     // Таблица
// // // //     driftTable = new QTableWidget(this);

// // // //     // График
// // // //     driftSeries = new QLineSeries();
// // // //     QChart* chart = new QChart();
// // // //     chart->addSeries(driftSeries);
// // // //     chart->createDefaultAxes();
// // // //     chart->setTitle("Drift Analysis");
// // // //     chartView = new QChartView(chart);

// // // //     // Визуализация изображения
// // // //     driftScene = new QGraphicsScene(this);
// // // //     driftView = new QGraphicsView(driftScene, this);
// // // //     driftView->setMinimumSize(600, 600);
// // // //     driftView->setDragMode(QGraphicsView::ScrollHandDrag);
// // // //     driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

// // // //     layout->addWidget(driftView);

// // // //     setLayout(layout);
// // // // }

// // // // void DriftWindow::setDriftData(const std::vector<double>& drifts, 
// // // //                                const std::vector<std::vector<double>>& detailedDrifts, 
// // // //                                const std::vector<cv::Mat>& inputImages, 
// // // //                                const cv::Size& inputPatternSize) {
// // // //     images = inputImages;
// // // //     patternSize = inputPatternSize;

// // // //     // Настраиваем ползунок
// // // //     imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

// // // //     // Ищем углы
// // // //     allCorners.clear();
// // // //     for (const auto& image : images) {
// // // //         std::vector<cv::Point2f> corners;
// // // //         cv::findChessboardCorners(image, patternSize, corners);
// // // //         allCorners.push_back(corners);
// // // //     }

// // // //     updateChart(drifts);
// // // //     updateTable(detailedDrifts);
// // // //     visualizeDrift();
// // // // }

// // // // void DriftWindow::onImageSliderChanged(int value) {
// // // //     currentImageIndex = value;
// // // //     visualizeDrift();
// // // // }

// // // // void DriftWindow::onToggleVectors(bool checked) {
// // // //     drawVectors = checked;
// // // //     visualizeDrift();
// // // // }

// // // // void DriftWindow::onShowGraph() {
// // // //     QDialog* graphDialog = new QDialog(this);
// // // //     QVBoxLayout* layout = new QVBoxLayout(graphDialog);
// // // //     layout->addWidget(chartView);
// // // //     graphDialog->setLayout(layout);
// // // //     graphDialog->resize(800, 600);
// // // //     graphDialog->exec();
// // // // }

// // // // void DriftWindow::onShowTable() {
// // // //     QDialog* tableDialog = new QDialog(this);
// // // //     QVBoxLayout* layout = new QVBoxLayout(tableDialog);
// // // //     layout->addWidget(driftTable);
// // // //     tableDialog->setLayout(layout);
// // // //     tableDialog->resize(800, 600);
// // // //     tableDialog->exec();
// // // // }

// // // // void DriftWindow::wheelEvent(QWheelEvent* event) {
// // // //     if (event->modifiers() & Qt::ShiftModifier) {
// // // //         // Используем angleDelta вместо delta
// // // //         double scaleFactor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
// // // //         driftView->scale(scaleFactor, scaleFactor);
// // // //     } else {
// // // //         QDialog::wheelEvent(event);
// // // //     }
// // // // }


// // // // void DriftWindow::updateChart(const std::vector<double>& drifts) {
// // // //     driftSeries->clear();
// // // //     for (size_t i = 0; i < drifts.size(); ++i) {
// // // //         driftSeries->append(i, drifts[i]);
// // // //     }
// // // // }

// // // // void DriftWindow::updateTable(const std::vector<std::vector<double>>& detailedDrifts) {
// // // //     driftTable->clear();
// // // //     driftTable->setRowCount(detailedDrifts.size());
// // // //     driftTable->setColumnCount(detailedDrifts[0].size());

// // // //     for (size_t i = 0; i < detailedDrifts.size(); ++i) {
// // // //         for (size_t j = 0; j < detailedDrifts[i].size(); ++j) {
// // // //             driftTable->setItem(i, j, new QTableWidgetItem(QString::number(detailedDrifts[i][j])));
// // // //         }
// // // //     }
// // // // }

// // // // void DriftWindow::visualizeDrift() {
// // // //     driftScene->clear();
// // // //     if (images.empty() || allCorners.empty()) return;

// // // //     cv::Mat baseImage = images[currentImageIndex].clone();
// // // //     cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

// // // //     if (drawVectors && !allCorners[0].empty() && !allCorners[currentImageIndex].empty()) {
// // // //         const auto& referenceCorners = allCorners[0];
// // // //         const auto& corners = allCorners[currentImageIndex];

// // // //         for (size_t i = 0; i < referenceCorners.size(); ++i) {
// // // //             cv::arrowedLine(baseImage, referenceCorners[i], corners[i], cv::Scalar(0, 0, 255), 2, cv::LINE_AA, 0, 0.1);
// // // //         }
// // // //     }

// // // //     QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
// // // //     QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
// // // //     driftScene->addPixmap(pixmap);
// // // //     driftScene->setSceneRect(pixmap.rect());
// // // // }
// // // #include "DriftWindow.h"
// // // #include <QtCharts/QChart>
// // // #include <QtCharts/QValueAxis>
// // // #include <QtCharts/QScatterSeries>
// // // #include <QVBoxLayout>
// // // #include <QWheelEvent>
// // // #include <QDialog>

// // // DriftWindow::DriftWindow(QWidget* parent) : QDialog(parent), drawVectors(true), currentImageIndex(0) {
// // //     setupUI();
// // // }

// // // DriftWindow::~DriftWindow() {}

// // // void DriftWindow::setupUI() {
// // //     QVBoxLayout* layout = new QVBoxLayout(this);

// // //     // Ползунок для переключения изображений
// // //     imageSlider = new QSlider(Qt::Horizontal, this);
// // //     imageSlider->setTickPosition(QSlider::TicksBelow);
// // //     imageSlider->setMinimum(0);
// // //     layout->addWidget(imageSlider);
// // //     connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

// // //     // Чекбокс для включения/выключения векторов
// // //     toggleVectors = new QCheckBox("Show Vectors", this);
// // //     toggleVectors->setChecked(true);
// // //     layout->addWidget(toggleVectors);
// // //     connect(toggleVectors, &QCheckBox::toggled, this, &DriftWindow::onToggleVectors);

// // //     // Кнопки для графика и таблицы
// // //     showGraphButton = new QPushButton("Show Graph", this);
// // //     layout->addWidget(showGraphButton);
// // //     connect(showGraphButton, &QPushButton::clicked, this, &DriftWindow::onShowGraph);

// // //     showTableButton = new QPushButton("Show Table", this);
// // //     layout->addWidget(showTableButton);
// // //     connect(showTableButton, &QPushButton::clicked, this, &DriftWindow::onShowTable);

// // //     // Таблица
// // //     driftTable = new QTableWidget(this);

// // //     // График
// // //     driftSeries = new QLineSeries();
// // //     QChart* chart = new QChart();
// // //     chart->addSeries(driftSeries);
// // //     chart->createDefaultAxes();
// // //     chart->setTitle("Drift Analysis");
// // //     chartView = new QChartView(chart);

// // //     // Визуализация изображения
// // //     driftScene = new QGraphicsScene(this);
// // //     driftView = new QGraphicsView(driftScene, this);
// // //     driftView->setMinimumSize(600, 600);
// // //     driftView->setDragMode(QGraphicsView::ScrollHandDrag);
// // //     driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

// // //     layout->addWidget(driftView);

// // //     setLayout(layout);
// // // }

// // // void DriftWindow::setDriftData(const std::vector<double>& drifts, 
// // //                                const std::vector<std::vector<double>>& detailedDrifts, 
// // //                                const std::vector<cv::Mat>& inputImages, 
// // //                                const cv::Size& inputPatternSize) {
// // //     images = inputImages;
// // //     patternSize = inputPatternSize;

// // //     // Настраиваем ползунок
// // //     imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

// // //     // Ищем углы
// // //     allCorners.clear();
// // //     for (const auto& image : images) {
// // //         std::vector<cv::Point2f> corners;
// // //         cv::findChessboardCorners(image, patternSize, corners);
// // //         allCorners.push_back(corners);
// // //     }

// // //     updateChart(drifts);
// // //     updateTable(detailedDrifts);
// // //     visualizeDrift();
// // // }

// // // void DriftWindow::onImageSliderChanged(int value) {
// // //     currentImageIndex = value;
// // //     visualizeDrift();
// // // }

// // // void DriftWindow::onToggleVectors(bool checked) {
// // //     drawVectors = checked;
// // //     visualizeDrift();
// // // }

// // // void DriftWindow::onShowGraph() {
// // //     QDialog* graphDialog = new QDialog(this);
// // //     QVBoxLayout* layout = new QVBoxLayout(graphDialog);
// // //     layout->addWidget(chartView);
// // //     graphDialog->setLayout(layout);
// // //     graphDialog->resize(800, 600);
// // //     graphDialog->exec();
// // // }

// // // void DriftWindow::onShowTable() {
// // //     QDialog* tableDialog = new QDialog(this);
// // //     QVBoxLayout* layout = new QVBoxLayout(tableDialog);
// // //     layout->addWidget(driftTable);
// // //     tableDialog->setLayout(layout);
// // //     tableDialog->resize(800, 600);
// // //     tableDialog->exec();
// // // }

// // // void DriftWindow::wheelEvent(QWheelEvent* event) {
// // //     if (event->modifiers() & Qt::ShiftModifier) {
// // //         // Используем angleDelta вместо delta
// // //         double scaleFactor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
// // //         driftView->scale(scaleFactor, scaleFactor);
// // //     } else {
// // //         event->ignore(); // Не предотвращаем стандартный скроллинг
// // //     }
// // // }

// // // void DriftWindow::updateChart(const std::vector<double>& drifts) {
// // //     driftSeries->clear();
// // //     for (size_t i = 0; i < drifts.size(); ++i) {
// // //         driftSeries->append(i, drifts[i]);
// // //     }

// // //     QScatterSeries* scatterSeries = new QScatterSeries();
// // //     scatterSeries->setMarkerSize(10.0);
// // //     for (size_t i = 0; i < drifts.size(); ++i) {
// // //         scatterSeries->append(i, drifts[i]);
// // //     }

// // //     QChart* chart = chartView->chart();
// // //     chart->addSeries(scatterSeries);
// // //     chart->createDefaultAxes();
// // // }

// // // void DriftWindow::updateTable(const std::vector<std::vector<double>>& detailedDrifts) {
// // //     driftTable->clear();
// // //     driftTable->setRowCount(detailedDrifts.size());
// // //     driftTable->setColumnCount(detailedDrifts[0].size());

// // //     for (size_t i = 0; i < detailedDrifts.size(); ++i) {
// // //         for (size_t j = 0; j < detailedDrifts[i].size(); ++j) {
// // //             driftTable->setItem(i, j, new QTableWidgetItem(QString::number(detailedDrifts[i][j])));
// // //         }
// // //     }
// // // }

// // // void DriftWindow::visualizeDrift() {
// // //     driftScene->clear();
// // //     if (images.empty() || allCorners.empty()) return;

// // //     cv::Mat baseImage = images[currentImageIndex].clone();
// // //     cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

// // //     if (drawVectors && !allCorners[0].empty() && !allCorners[currentImageIndex].empty()) {
// // //         const auto& referenceCorners = allCorners[0];
// // //         const auto& corners = allCorners[currentImageIndex];

// // //         for (size_t i = 0; i < referenceCorners.size(); ++i) {
// // //             cv::arrowedLine(baseImage, referenceCorners[i], corners[i], cv::Scalar(0, 0, 255), 2, cv::LINE_AA, 0, 0.1);
// // //         }
// // //     }

// // //     QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
// // //     QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
// // //     driftScene->addPixmap(pixmap);
// // //     driftScene->setSceneRect(pixmap.rect());
// // // }
// // #include "DriftWindow.h"
// // #include <QtCharts/QChart>
// // #include <QtCharts/QValueAxis>
// // #include <QtCharts/QScatterSeries>
// // #include <QVBoxLayout>
// // #include <QWheelEvent>
// // #include <QPointF>
// // #include <QDebug>

// // DriftWindow::DriftWindow(QWidget* parent) : QDialog(parent), drawVectors(true), currentImageIndex(0) {
// //     setupUI();
// // }

// // DriftWindow::~DriftWindow() {}

// // void DriftWindow::setupUI() {
// //     QVBoxLayout* layout = new QVBoxLayout(this);

// //     // Ползунок для переключения изображений
// //     imageSlider = new QSlider(Qt::Horizontal, this);
// //     imageSlider->setTickPosition(QSlider::TicksBelow);
// //     imageSlider->setMinimum(0);
// //     layout->addWidget(imageSlider);
// //     connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

// //     // Чекбокс для включения/выключения векторов
// //     toggleVectors = new QCheckBox("Show Vectors", this);
// //     toggleVectors->setChecked(true);
// //     layout->addWidget(toggleVectors);
// //     connect(toggleVectors, &QCheckBox::toggled, this, &DriftWindow::onToggleVectors);

// //     // Кнопки для графика и таблицы
// //     showGraphButton = new QPushButton("Show Graph", this);
// //     layout->addWidget(showGraphButton);
// //     connect(showGraphButton, &QPushButton::clicked, this, &DriftWindow::onShowGraph);

// //     showTableButton = new QPushButton("Show Table", this);
// //     layout->addWidget(showTableButton);
// //     connect(showTableButton, &QPushButton::clicked, this, &DriftWindow::onShowTable);

// //     // Таблица
// //     driftTable = new QTableWidget(this);

// //     // График
// //     driftSeries = new QLineSeries();
// //     QChart* chart = new QChart();
// //     chart->addSeries(driftSeries);
// //     chart->createDefaultAxes();
// //     chart->setTitle("Drift Analysis");
// //     chartView = new QChartView(chart);

// //     // Визуализация изображения
// //     driftScene = new QGraphicsScene(this);
// //     driftView = new QGraphicsView(driftScene, this);
// //     driftView->setMinimumSize(600, 600);
// //     driftView->setDragMode(QGraphicsView::ScrollHandDrag);
// //     driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

// //     layout->addWidget(driftView);

// //     setLayout(layout);
// // }

// // void DriftWindow::setDriftData(const std::vector<double>& drifts, 
// //                                const std::vector<std::vector<double>>& detailedDrifts, 
// //                                const std::vector<cv::Mat>& inputImages, 
// //                                const cv::Size& inputPatternSize) {
// //     images = inputImages;
// //     patternSize = inputPatternSize;

// //     // Настраиваем ползунок
// //     imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

// //     // Ищем углы
// //     allCorners.clear();
// //     for (const auto& image : images) {
// //         std::vector<cv::Point2f> corners;
// //         cv::findChessboardCorners(image, patternSize, corners);
// //         allCorners.push_back(corners);
// //     }

// //     updateChart(drifts);
// //     updateTable(detailedDrifts);
// //     visualizeDrift();
// // }

// // void DriftWindow::onImageSliderChanged(int value) {
// //     currentImageIndex = value;
// //     visualizeDrift();
// // }

// // void DriftWindow::onToggleVectors(bool checked) {
// //     drawVectors = checked;
// //     visualizeDrift();
// // }

// // void DriftWindow::onShowGraph() {
// //     QDialog* graphDialog = new QDialog(this);
// //     QVBoxLayout* layout = new QVBoxLayout(graphDialog);
// //     layout->addWidget(chartView);
// //     graphDialog->setLayout(layout);
// //     graphDialog->resize(800, 600);
// //     graphDialog->exec();
// // }

// // void DriftWindow::onShowTable() {
// //     QDialog* tableDialog = new QDialog(this);
// //     QVBoxLayout* layout = new QVBoxLayout(tableDialog);
// //     layout->addWidget(driftTable);
// //     tableDialog->setLayout(layout);
// //     tableDialog->resize(800, 600);
// //     tableDialog->exec();
// // }

// // void DriftWindow::wheelEvent(QWheelEvent* event) {
// //     // Масштабируем при удержании Shift или Ctrl
// //     if (event->modifiers() & Qt::ShiftModifier) {
// //         double scaleFactor = 1.1;
// //         if (event->angleDelta().y() < 0) scaleFactor = 1 / scaleFactor;

// //         driftView->scale(scaleFactor, scaleFactor);
// //         event->accept();
// //     } else if (event->modifiers() & Qt::ControlModifier) {
// //         double scaleFactor = 0.9;
// //         if (event->angleDelta().y() > 0) scaleFactor = 1 / scaleFactor;

// //         driftView->scale(scaleFactor, scaleFactor);
// //         event->accept();
// //     } else {
// //         event->ignore();
// //     }
// // }

// // void DriftWindow::updateChart(const std::vector<double>& drifts) {
// //     driftSeries->clear();

// //     // Заполняем данные
// //     for (size_t i = 0; i < drifts.size(); ++i) {
// //         driftSeries->append(i, drifts[i]);
// //     }

// //     QChart* chart = chartView->chart();
// //     chart->axisX()->setRange(0, drifts.size() - 1); // Пределы оси X
// //     chart->axisY()->setRange(0, *std::max_element(drifts.begin(), drifts.end())); // Пределы оси Y
// // }
// #include "DriftWindow.h"
// #include <QtCharts/QChart>
// #include <QtCharts/QValueAxis>
// #include <QVBoxLayout>
// #include <QWheelEvent>
// #include <QDebug>
// #include <QFile>
// #include <QTextStream>
// #include <QStandardPaths>
// #include <QMessageBox>

// DriftWindow::DriftWindow(QWidget* parent) : QDialog(parent), drawVectors(true), currentImageIndex(0) {
//     setupUI();
// }

// DriftWindow::~DriftWindow() {}

// void DriftWindow::setupUI() {
//     QVBoxLayout* layout = new QVBoxLayout(this);

//     // Ползунок для переключения изображений
//     imageSlider = new QSlider(Qt::Horizontal, this);
//     imageSlider->setTickPosition(QSlider::TicksBelow);
//     imageSlider->setMinimum(0);
//     layout->addWidget(imageSlider);
//     connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

//     // Чекбокс для включения/выключения векторов
//     toggleVectors = new QCheckBox("Show Vectors", this);
//     toggleVectors->setChecked(true);
//     layout->addWidget(toggleVectors);
//     connect(toggleVectors, &QCheckBox::toggled, this, &DriftWindow::onToggleVectors);

//     // Кнопки для графика и таблицы
//     showGraphButton = new QPushButton("Show Graph", this);
//     layout->addWidget(showGraphButton);
//     connect(showGraphButton, &QPushButton::clicked, this, &DriftWindow::onShowGraph);

//     showTableButton = new QPushButton("Show Table", this);
//     layout->addWidget(showTableButton);
//     connect(showTableButton, &QPushButton::clicked, this, &DriftWindow::onShowTable);

// exportButton = new QPushButton("Export to CSV", this);
// layout->addWidget(exportButton);
// connect(exportButton, &QPushButton::clicked, this, &DriftWindow::onExportToExcel);
//     // Таблица
//     driftTable = new QTableWidget(this);

//     // График
//     driftSeries = new QLineSeries();
//     scatterSeries = new QScatterSeries();
//     scatterSeries->setMarkerSize(10.0);
//     QChart* chart = new QChart();
//     chart->addSeries(driftSeries);
//     chart->addSeries(scatterSeries);
//     chart->createDefaultAxes();
//     chart->setTitle("Drift Analysis");
//     chartView = new QChartView(chart);

//     // Визуализация изображения
//     driftScene = new QGraphicsScene(this);
//     driftView = new QGraphicsView(driftScene, this);
//     driftView->setMinimumSize(600, 600);
//     driftView->setDragMode(QGraphicsView::ScrollHandDrag);
//     driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);




//     layout->addWidget(driftView);

//     setLayout(layout);
// }

// void DriftWindow::setDriftData(const std::vector<double>& drifts, 
//                                const std::vector<std::vector<double>>& detailedDrifts, 
//                                const std::vector<cv::Mat>& inputImages, 
//                                const cv::Size& inputPatternSize) {
//     images = inputImages;
//     patternSize = inputPatternSize;

//     // Настраиваем ползунок
//     imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

//     // Ищем углы
//     allCorners.clear();
//     for (const auto& image : images) {
//         std::vector<cv::Point2f> corners;
//         cv::findChessboardCorners(image, patternSize, corners);
//         allCorners.push_back(corners);
//     }

//     updateChart(drifts);
//     updateTable(detailedDrifts);
//     highlightMaxDriftInTable(detailedDrifts);
//     visualizeDrift();
// }

// void DriftWindow::onImageSliderChanged(int value) {
//     currentImageIndex = value;
//     visualizeDrift();
// }

// void DriftWindow::onToggleVectors(bool checked) {
//     drawVectors = checked;
//     visualizeDrift();
// }

// void DriftWindow::onShowGraph() {
//     QDialog* graphDialog = new QDialog(this);
//     QVBoxLayout* layout = new QVBoxLayout(graphDialog);
//     layout->addWidget(chartView);
//     graphDialog->setLayout(layout);
//     graphDialog->resize(800, 600);
//     graphDialog->exec();
// }

// void DriftWindow::onShowTable() {
//     QDialog* tableDialog = new QDialog(this);
//     QVBoxLayout* layout = new QVBoxLayout(tableDialog);
//     layout->addWidget(driftTable);
//     tableDialog->setLayout(layout);
//     tableDialog->resize(800, 600);
//     tableDialog->exec();
// }

// void DriftWindow::wheelEvent(QWheelEvent* event) {
//     // Масштабируем при удержании Shift или Ctrl
//     if (event->modifiers() & Qt::ShiftModifier || event->modifiers() & Qt::ControlModifier) {
//         double scaleFactor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;

//         // Получаем позицию курсора в локальных координатах виджета
//         QPointF cursorPos = driftView->mapToScene(event->position().toPoint());

//         driftView->scale(scaleFactor, scaleFactor);
//         driftView->centerOn(cursorPos);

//         event->accept();
//     } else {
//         event->ignore();
//     }
// }



// void DriftWindow::updateChart(const std::vector<double>& drifts) {
//     driftSeries->clear();
//     scatterSeries->clear();

//     for (size_t i = 0; i < drifts.size(); ++i) {
//         driftSeries->append(i, drifts[i]);
//         scatterSeries->append(i, drifts[i]);
//     }

//     QChart* chart = chartView->chart();
//     chart->axisX()->setRange(0, drifts.size() - 1);
//     chart->axisY()->setRange(0, *std::max_element(drifts.begin(), drifts.end()) * 1.1);
// }

// void DriftWindow::updateTable(const std::vector<std::vector<double>>& detailedDrifts) {
//     driftTable->clear();
//     driftTable->setRowCount(detailedDrifts.size());
//     driftTable->setColumnCount(detailedDrifts[0].size());

//     for (size_t i = 0; i < detailedDrifts.size(); ++i) {
//         for (size_t j = 0; j < detailedDrifts[i].size(); ++j) {
//             driftTable->setItem(i, j, new QTableWidgetItem(QString::number(detailedDrifts[i][j])));
//         }
//     }
// }

// void DriftWindow::highlightMaxDriftInTable(const std::vector<std::vector<double>>& detailedDrifts) {
//     for (int row = 0; row < driftTable->rowCount(); ++row) {
//         double maxDrift = *std::max_element(detailedDrifts[row].begin(), detailedDrifts[row].end());
//         for (int col = 0; col < driftTable->columnCount(); ++col) {
//             if (detailedDrifts[row][col] == maxDrift) {
//                 driftTable->item(row, col)->setBackground(Qt::yellow);
//             }
//         }
//     }
// }

// void DriftWindow::visualizeDrift() {
//     driftScene->clear();
//     if (images.empty() || allCorners.empty()) return;

//     cv::Mat baseImage = images[currentImageIndex].clone();
//     cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

//     if (drawVectors && !allCorners[0].empty() && !allCorners[currentImageIndex].empty()) {
//         const auto& referenceCorners = allCorners[0];
//         const auto& corners = allCorners[currentImageIndex];

//         for (size_t i = 0; i < referenceCorners.size(); ++i) {
//             cv::arrowedLine(baseImage, referenceCorners[i], corners[i], cv::Scalar(0, 0, 255), 2, cv::LINE_AA, 0, 0.1);
//         }
//     }

//     QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
//     QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
//     driftScene->addPixmap(pixmap);
//     driftScene->setSceneRect(pixmap.rect());
// }



// void DriftWindow::onExportToExcel() {
//     if (!driftTable || driftTable->rowCount() == 0 || driftTable->columnCount() == 0) {
//         QMessageBox::warning(this, "Export Failed", "No data to export!");
//         return;
//     }

//     // Путь к рабочему столу
//     QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
//     QString filePath = desktopPath + "/DriftData.csv";

//     QFile file(filePath);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         QMessageBox::warning(this, "Export Failed", "Unable to create file!");
//         return;
//     }

//     QTextStream out(&file);

//     // Запись данных таблицы в файл CSV
//     for (int row = 0; row < driftTable->rowCount(); ++row) {
//         QStringList rowValues;
//         for (int col = 0; col < driftTable->columnCount(); ++col) {
//             QTableWidgetItem* item = driftTable->item(row, col);
//             if (item) {
//                 rowValues << item->text();
//             } else {
//                 rowValues << ""; // Пустая ячейка
//             }
//         }
//         out << rowValues.join(",") << "\n";
//     }

//     file.close();

//     QMessageBox::information(this, "Export Success", "File saved to Desktop: DriftData.csv");
// }

#include "DriftWindow.h"
#include "ChannelConfig.h" // Для работы с конфигурацией каналов

#include <QVBoxLayout>
#include <QWheelEvent>
#include <QMessageBox>
#include <numeric>
#include <cmath>
#include <algorithm>


#define CONFIG_DIR "O:/Projects/Hyperspectral-scanner-application/config"

    std::string configPath = CONFIG_DIR "/channel_config.json";


DriftWindow::DriftWindow(QWidget* parent) 
    : QDialog(parent), currentImageIndex(0) {
    setupUI();
}

DriftWindow::~DriftWindow() {}

void DriftWindow::setupUI() {
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Ползунок для переключения изображений
    imageSlider = new QSlider(Qt::Horizontal, this);
    imageSlider->setTickPosition(QSlider::TicksBelow);
    layout->addWidget(imageSlider);
    connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

    // Кнопка для экспорта в CSV
    exportButton = new QPushButton("Export to CSV", this);
    layout->addWidget(exportButton);
    connect(exportButton, &QPushButton::clicked, this, &DriftWindow::onExportToCSV);

    // Сцена и вид для визуализации изображения
    driftScene = new QGraphicsScene(this);
    driftView = new QGraphicsView(driftScene, this);
    driftView->setMinimumSize(600, 600);
    driftView->setDragMode(QGraphicsView::ScrollHandDrag);
    driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

    layout->addWidget(driftView);
    setLayout(layout);
}

void DriftWindow::setDriftData(const std::vector<cv::Mat>& inputImages, const cv::Size& inputPatternSize) {
    images = inputImages;
    patternSize = inputPatternSize;

    // Настраиваем ползунок
    imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

    // Находим углы шахматной доски для каждого изображения
    allCorners.clear();
    for (const auto& image : images) {
        std::vector<cv::Point2f> corners;
        cv::findChessboardCorners(image, patternSize, corners);
        allCorners.push_back(corners);
    }

    visualizeDrift();
}

void DriftWindow::visualizeDrift() {
    driftScene->clear();
    if (images.empty() || allCorners.empty()) return;

    cv::Mat baseImage = images[currentImageIndex].clone();
    cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

    const auto& corners = allCorners[currentImageIndex];
    for (const auto& corner : corners) {
        cv::circle(baseImage, corner, 5, cv::Scalar(0, 0, 255), -1);
    }

    QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
    QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
    driftScene->addPixmap(pixmap);
    driftScene->setSceneRect(pixmap.rect());
}

void DriftWindow::onImageSliderChanged(int value) {
    currentImageIndex = value;
    visualizeDrift();
}

void DriftWindow::onExportToCSV() {
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString filePath = desktopPath + "/DriftData.csv";

    writeDriftDataToCSV(filePath);

    QMessageBox::information(this, "Export Success", "File saved to Desktop: DriftData.csv");
}

// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     out << "Угол,Смещение_X,Смещение_Y,Канал\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];
//     cv::Point2f center(0, 0);
//     for (const auto& corner : referenceCorners) {
//         center.x += corner.x;
//         center.y += corner.y;
//     }
//     center.x /= referenceCorners.size();
//     center.y /= referenceCorners.size();

//     std::vector<int> sortedIndices(referenceCorners.size());
//     std::iota(sortedIndices.begin(), sortedIndices.end(), 0);
//     std::sort(sortedIndices.begin(), sortedIndices.end(), [&](int i, int j) {
//         double dist1 = std::pow(referenceCorners[i].x - center.x, 2) + std::pow(referenceCorners[i].y - center.y, 2);
//         double dist2 = std::pow(referenceCorners[j].x - center.x, 2) + std::pow(referenceCorners[j].y - center.y, 2);
//         return dist1 < dist2;
//     });

//     // Записываем смещения
//     for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//         const auto& corners = allCorners[channel];
//         if (corners.empty()) continue;

//         for (size_t i = 0; i < sortedIndices.size(); ++i) {
//             int index = sortedIndices[i];
//             double shiftX = corners[index].x - referenceCorners[index].x;
//             double shiftY = corners[index].y - referenceCorners[index].y;

//             out << i + 1 << ";" << shiftX << ";" << shiftY << ";" << channel << "\n";
//         }
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }


// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     // out.setCodec("UTF-8"); // Устанавливаем кодировку UTF-8
//     out << "Номер угла";

//     // Записываем заголовки каналов
//     for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//         out << ";Канал " << channel + 1;
//     }
//     out << "\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];

//     if (referenceCorners.empty()) {
//         qWarning("Reference image corners are empty.");
//         return;
//     }

//     // Получаем размеры шахматной доски
//     int cols = patternSize.width;
//     int rows = patternSize.height;

//     // Углы: угловые, центральные
//     std::vector<int> selectedIndices = {
//         0,                     // Верхний левый
//         cols - 1,              // Верхний правый
//         cols * (rows - 1),     // Нижний левый
//         cols * rows - 1,       // Нижний правый
//         cols / 2 + (rows / 2) * cols,             // Центральный
//         cols / 2 - 1 + (rows / 2) * cols,         // Центральный левый
//         cols / 2 + (rows / 2 - 1) * cols,         // Центральный верхний
//         cols / 2 + 1 + (rows / 2) * cols,         // Центральный правый
//         cols / 2 + (rows / 2 + 1) * cols          // Центральный нижний
//     };

//     // Проверяем, что индексы валидны
//     selectedIndices.erase(
//         std::remove_if(selectedIndices.begin(), selectedIndices.end(), [&](int index) {
//             return index < 0 || index >= static_cast<int>(referenceCorners.size());
//         }),
//         selectedIndices.end()
//     );

//     // Записываем данные для выбранных углов
//     for (size_t i = 0; i < selectedIndices.size(); ++i) {
//         int index = selectedIndices[i];
//         out << "Угол " << i + 1;

//         for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//             const auto& corners = allCorners[channel];

//             if (corners.empty() || index >= static_cast<int>(corners.size())) {
//                 out << ";NaN"; // Если данных нет, записываем NaN
//             } else {
//                 double shiftX = corners[index].x - referenceCorners[index].x;
//                 double shiftY = corners[index].y - referenceCorners[index].y;

//                 out << ";(" << shiftX << ", " << shiftY << ")";
//             }
//         }

//         out << "\n";
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }

void DriftWindow::wheelEvent(QWheelEvent* event) {
    if (event->modifiers() & Qt::ShiftModifier) {
        double scaleFactor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
        QPointF cursorPos = driftView->mapToScene(driftView->mapFromGlobal(event->globalPosition().toPoint()));
        driftView->scale(scaleFactor, scaleFactor);
        driftView->centerOn(cursorPos);
    } else {
        QDialog::wheelEvent(event);
    }
}



// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     // Загружаем конфигурацию каналов
//     ChannelConfig config;
//     if (!config.loadFromFile(configPath)) {
//         qWarning("Failed to load channel configuration.");
//         return;
//     }

//     auto channels = config.getChannelsSortedByWavelength();

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     // out.setCodec("UTF-8"); // Устанавливаем кодировку UTF-8.

//     // Заголовок с углами и длинами волн
//     out << "Угол/Канал";
//     for (const auto& channel : channels) {
//         if (channel.enable) {
//             out << ";Канал (длина волны " << channel.wavelength << " нм)";
//         }
//     }
//     out << "\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];

//     if (referenceCorners.empty()) {
//         qWarning("Reference image corners are empty.");
//         return;
//     }

//     // Получаем размеры шахматной доски
//     int cols = patternSize.width;
//     int rows = patternSize.height;

//     // Углы: угловые, центральные
//     std::vector<std::pair<QString, int>> selectedCorners = {
//         {"Верхний левый", 0},                          // Верхний левый
//         {"Верхний правый", cols - 1},                 // Верхний правый
//         {"Нижний левый", cols * (rows - 1)},          // Нижний левый
//         {"Нижний правый", cols * rows - 1},           // Нижний правый
//         {"Центральный", cols / 2 + (rows / 2) * cols},// Центральный
//         {"Центральный верхний", cols / 2 + (rows / 2 - 1) * cols},  // Центральный верхний
//         {"Центральный нижний", cols / 2 + (rows / 2 + 1) * cols},   // Центральный нижний
//         {"Центральный левый", cols / 2 - 1 + (rows / 2) * cols},    // Центральный левый
//         {"Центральный правый", cols / 2 + 1 + (rows / 2) * cols}    // Центральный правый
//     };

//     // Проверяем, что индексы валидны
//     selectedCorners.erase(
//         std::remove_if(selectedCorners.begin(), selectedCorners.end(), [&](const std::pair<QString, int>& corner) {
//             return corner.second < 0 || corner.second >= static_cast<int>(referenceCorners.size());
//         }),
//         selectedCorners.end()
//     );

//     // Записываем данные для выбранных углов
//     for (const auto& [cornerName, index] : selectedCorners) {
//         out << cornerName;

//         for (const auto& channel : channels) {
//             if (!channel.enable) continue;

//             const auto& corners = allCorners[channel.channel_number];
//             if (corners.empty() || index >= static_cast<int>(corners.size())) {
//                 out << ";NaN;NaN"; // Если данных нет, записываем NaN
//             } else {
//                 double shiftX = corners[index].x - referenceCorners[index].x;
//                 double shiftY = corners[index].y - referenceCorners[index].y;

//                 out << ";" << shiftX << ";" << shiftY;
//             }
//         }

//         out << "\n";
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }


#include <spdlog/spdlog.h>

void DriftWindow::writeDriftDataToCSV(const QString& filename) {
    spdlog::info("Starting writeDriftDataToCSV...");

    if (allCorners.empty()) {
        spdlog::warn("No data to export. allCorners is empty.");
        qWarning("No data to export.");
        return;
    }

    // Загружаем конфигурацию каналов
    spdlog::info("Loading channel configuration...");
    ChannelConfig config;
    if (!config.loadFromFile(configPath)) {
        spdlog::error("Failed to load channel configuration from '{}'.", configPath);
        qWarning("Failed to load channel configuration.");
        return;
    }
    spdlog::info("Channel configuration loaded successfully.");

    auto channels = config.getChannelsSortedByWavelength();
    spdlog::info("Sorted {} channels by wavelength.", channels.size());

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        spdlog::error("Failed to open file '{}' for writing.", filename.toStdString());
        qWarning("Unable to create file.");
        return;
    }

    QTextStream out(&file);

    // Формируем заголовок таблицы
    spdlog::info("Writing CSV header...");
    out << "Канал\\Угол";

    // Углы шахматной доски
    std::vector<QString> angleLabels = {
        "Верхний левый", "Верхний правый", "Нижний левый", "Нижний правый",
        "Центральный", "Центральный верхний", "Центральный нижний",
        "Центральный левый", "Центральный правый"
    };

    for (const auto& label : angleLabels) {
        out << ";" << label << " (X);" << label << " (Y)";
    }
    out << "\n";

    // Эталонный канал (первое изображение)
    spdlog::info("Processing reference corners...");
    const auto& referenceCorners = allCorners[0];
    if (referenceCorners.empty()) {
        spdlog::error("Reference image corners are empty.");
        qWarning("Reference image corners are empty.");
        return;
    }

    // Получаем размеры шахматной доски
    int cols = patternSize.width;
    int rows = patternSize.height;
    spdlog::info("Chessboard size: {}x{}", cols, rows);

    // Индексы углов
    std::vector<int> cornerIndices = {
        0,                          // Верхний левый
        cols - 1,                   // Верхний правый
        cols * (rows - 1),          // Нижний левый
        cols * rows - 1,            // Нижний правый
        cols / 2 + (rows / 2) * cols, // Центральный
        cols / 2 + (rows / 2 - 1) * cols, // Центральный верхний
        cols / 2 + (rows / 2 + 1) * cols, // Центральный нижний
        cols / 2 - 1 + (rows / 2) * cols, // Центральный левый
        cols / 2 + 1 + (rows / 2) * cols  // Центральный правый
    };

    // Проверяем, что индексы валидны
    spdlog::info("Validating corner indices...");
    cornerIndices.erase(
        std::remove_if(cornerIndices.begin(), cornerIndices.end(), [&](int index) {
            if (index < 0 || index >= static_cast<int>(referenceCorners.size())) {
                spdlog::warn("Invalid corner index '{}' skipped.", index);
                return true;
            }
            return false;
        }),
        cornerIndices.end()
    );
    spdlog::info("Valid corner indices: {}", cornerIndices.size());

    // Записываем данные для каждого канала
    for (const auto& channel : channels) {
        if (!channel.enable) continue;

        if (channel.channel_number >= allCorners.size()) {
            spdlog::warn("Channel number '{}' is out of bounds. Skipping1.", channel.channel_number);
            continue;
        }

        const auto& corners = allCorners[channel.channel_number];
        if (corners.empty()) {
            spdlog::warn("No corners found for channel '{}'. Skipping2.", channel.wavelength);
            continue;
        }

        out << channel.wavelength;

        for (const auto& index : cornerIndices) {
            if (index >= static_cast<int>(corners.size())) {
                spdlog::warn("Corner index '{}' is out of bounds for channel '{}'.", index, channel.wavelength);
                out << "; ;";
                continue;
            }

            double shiftX = corners[index].x - referenceCorners[index].x;
            double shiftY = corners[index].y - referenceCorners[index].y;

            spdlog::info("Channel {}: Corner {}: ShiftX={}, ShiftY={}", channel.wavelength, index, shiftX, shiftY);
            out << ";" << shiftX << ";" << shiftY;
        }

        out << "\n";
    }

    file.close();
    spdlog::info("Data successfully saved to '{}'.", filename.toStdString());
}


// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     spdlog::info("Starting writeDriftDataToCSV...");

//     if (allCorners.empty()) {
//         spdlog::warn("No data to export. allCorners is empty.");
//         qWarning("No data to export.");
//         return;
//     }

//     // Загружаем конфигурацию каналов
//     spdlog::info("Loading channel configuration...");
//     ChannelConfig config;
//     if (!config.loadFromFile(configPath)) {
//         spdlog::error("Failed to load channel configuration from '{}'.", configPath);
//         qWarning("Failed to load channel configuration.");
//         return;
//     }
//     spdlog::info("Channel configuration loaded successfully.");

//     auto channels = config.getChannelsSortedByWavelength();
//     spdlog::info("Sorted {} channels by wavelength.", channels.size());

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         spdlog::error("Failed to open file '{}' for writing.", filename.toStdString());
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);

//     // Формируем заголовок таблицы
//     spdlog::info("Writing CSV header...");
//     out << "Канал\\Угол";
//     for (const auto& channel : channels) {
//         if (channel.enable) {
//             out << ";Канал (длина волны " << channel.wavelength << " нм);Канал (длина волны " << channel.wavelength << " нм)";
//         }
//     }
//     out << "\n";
//     out << "\tСмещение по х\tСмещение по y";

//     for (size_t i = 1; i < channels.size(); ++i) {
//         out << "\tСмещение по х\tСмещение по y";
//     }
//     out << "\n";

//     // Эталонный канал (первое изображение)
//     spdlog::info("Processing reference corners...");
//     const auto& referenceCorners = allCorners[0];
//     if (referenceCorners.empty()) {
//         spdlog::error("Reference image corners are empty.");
//         qWarning("Reference image corners are empty.");
//         return;
//     }

//     // Получаем размеры шахматной доски
//     int cols = patternSize.width;
//     int rows = patternSize.height;
//     spdlog::info("Chessboard size: {}x{}", cols, rows);

//     // Углы: угловые, центральные
//     std::vector<std::pair<QString, int>> selectedCorners = {
//         {"Верхний левый", 0},                          // Верхний левый
//         {"Верхний правый", cols - 1},                 // Верхний правый
//         {"Нижний левый", cols * (rows - 1)},          // Нижний левый
//         {"Нижний правый", cols * rows - 1},           // Нижний правый
//         {"Центральный", cols / 2 + (rows / 2) * cols},// Центральный
//         {"Центральный верхний", cols / 2 + (rows / 2 - 1) * cols},  // Центральный верхний
//         {"Центральный нижний", cols / 2 + (rows / 2 + 1) * cols},   // Центральный нижний
//         {"Центральный левый", cols / 2 - 1 + (rows / 2) * cols},    // Центральный левый
//         {"Центральный правый", cols / 2 + 1 + (rows / 2) * cols}    // Центральный правый
//     };

//     // Проверяем, что индексы валидны
//     selectedCorners.erase(
//         std::remove_if(selectedCorners.begin(), selectedCorners.end(), [&](const std::pair<QString, int>& corner) {
//             return corner.second < 0 || corner.second >= static_cast<int>(referenceCorners.size());
//         }),
//         selectedCorners.end()
//     );
//     spdlog::info("Selected {} corners for processing.", selectedCorners.size());

//     // Записываем данные для каждого угла
//     for (const auto& [cornerName, index] : selectedCorners) {
//         spdlog::info("Processing corner: '{}' (index {}).", cornerName.toStdString(), index);

//         out << cornerName;

//         for (const auto& channel : channels) {
//             if (!channel.enable) continue;

//             if (channel.channel_number >= allCorners.size()) {
//                 spdlog::warn("Channel number '{}' is out of bounds. Skipping.", channel.channel_number);
//                 out << ";\t;\t";
//                 continue;
//             }

//             const auto& corners = allCorners[channel.channel_number];
//             if (corners.empty()) {
//                 spdlog::warn("No corners found for channel '{}'. Skipping.", channel.wavelength);
//                 out << ";\t;\t";
//                 continue;
//             }

//             if (index >= static_cast<int>(corners.size())) {
//                 spdlog::warn("Corner index '{}' is out of bounds for channel '{}'. Skipping.", index, channel.wavelength);
//                 out << ";\t;\t";
//                 continue;
//             }

//             double shiftX = corners[index].x - referenceCorners[index].x;
//             double shiftY = corners[index].y - referenceCorners[index].y;

//             spdlog::info("Corner '{}' - Channel {}: ShiftX={}, ShiftY={}", cornerName.toStdString(), channel.wavelength, shiftX, shiftY);
//             out << ";" << shiftX << ";" << shiftY;
//         }

//         out << "\n";
//     }

//     file.close();
//     spdlog::info("Data successfully saved to '{}'.", filename.toStdString());
// }
