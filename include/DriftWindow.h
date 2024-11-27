// // // // #ifndef DRIFTWINDOW_H
// // // // #define DRIFTWINDOW_H

// // // // #include <QDialog>
// // // // #include <QGraphicsScene>
// // // // #include <QGraphicsView>
// // // // #include <QtCharts/QChartView>
// // // // #include <QtCharts/QLineSeries>
// // // // #include <QTableWidget>
// // // // #include <QSlider>
// // // // #include <QCheckBox>
// // // // #include <QPushButton>
// // // // #include <opencv2/opencv.hpp>

// // // // class DriftWindow : public QDialog {
// // // //     Q_OBJECT

// // // // public:
// // // //     explicit DriftWindow(QWidget* parent = nullptr);
// // // //     ~DriftWindow();

// // // //     void setDriftData(const std::vector<double>& drifts, 
// // // //                       const std::vector<std::vector<double>>& detailedDrifts, 
// // // //                       const std::vector<cv::Mat>& images, 
// // // //                       const cv::Size& patternSize);

// // // // private slots:
// // // //     void onImageSliderChanged(int value);
// // // //     void onToggleVectors(bool checked);
// // // //     void onShowGraph();
// // // //     void onShowTable();

// // // // protected:
// // // //     void wheelEvent(QWheelEvent* event) override;

// // // // private:
// // // //     void setupUI();
// // // //     void updateChart(const std::vector<double>& drifts);
// // // //     void updateTable(const std::vector<std::vector<double>>& detailedDrifts);
// // // //     void visualizeDrift();

// // // //     QChartView* chartView;
// // // //     QLineSeries* driftSeries;
// // // //     QTableWidget* driftTable;
// // // //     QGraphicsScene* driftScene;
// // // //     QGraphicsView* driftView;

// // // //     QSlider* imageSlider;  // Ползунок для переключения изображений
// // // //     QCheckBox* toggleVectors; // Чекбокс для включения/выключения векторов
// // // //     QPushButton* showGraphButton; // Кнопка для выноса графика
// // // //     QPushButton* showTableButton; // Кнопка для выноса таблицы

// // // //     std::vector<cv::Mat> images;  // Гиперспектральные изображения
// // // //     std::vector<std::vector<cv::Point2f>> allCorners; // Углы для каждого изображения
// // // //     cv::Size patternSize;
// // // //     bool drawVectors; // Флаг для отрисовки векторов
// // // //     int currentImageIndex; // Текущий индекс изображения
// // // // };

// // // // #endif // DRIFTWINDOW_H
// // // #ifndef DRIFTWINDOW_H
// // // #define DRIFTWINDOW_H

// // // #include <QDialog>
// // // #include <QGraphicsScene>
// // // #include <QGraphicsView>
// // // #include <QtCharts/QChartView>
// // // #include <QtCharts/QLineSeries>
// // // #include <QTableWidget>
// // // #include <QSlider>
// // // #include <QCheckBox>
// // // #include <QPushButton>
// // // #include <opencv2/opencv.hpp>

// // // class DriftWindow : public QDialog {
// // //     Q_OBJECT

// // // public:
// // //     explicit DriftWindow(QWidget* parent = nullptr);
// // //     ~DriftWindow();

// // //     void setDriftData(const std::vector<double>& drifts, 
// // //                       const std::vector<std::vector<double>>& detailedDrifts, 
// // //                       const std::vector<cv::Mat>& images, 
// // //                       const cv::Size& patternSize);

// // // private slots:
// // //     void onImageSliderChanged(int value);
// // //     void onToggleVectors(bool checked);
// // //     void onShowGraph();
// // //     void onShowTable();

// // // protected:
// // //     void wheelEvent(QWheelEvent* event) override;

// // // private:
// // //     void setupUI();
// // //     void updateChart(const std::vector<double>& drifts);
// // //     void updateTable(const std::vector<std::vector<double>>& detailedDrifts);
// // //     void visualizeDrift();

// // //     QChartView* chartView;
// // //     QLineSeries* driftSeries;
// // //     QTableWidget* driftTable;
// // //     QGraphicsScene* driftScene;
// // //     QGraphicsView* driftView;

// // //     QSlider* imageSlider;  // Ползунок для переключения изображений
// // //     QCheckBox* toggleVectors; // Чекбокс для включения/выключения векторов
// // //     QPushButton* showGraphButton; // Кнопка для выноса графика
// // //     QPushButton* showTableButton; // Кнопка для выноса таблицы

// // //     std::vector<cv::Mat> images;  // Гиперспектральные изображения
// // //     std::vector<std::vector<cv::Point2f>> allCorners; // Углы для каждого изображения
// // //     cv::Size patternSize;
// // //     bool drawVectors; // Флаг для отрисовки векторов
// // //     int currentImageIndex; // Текущий индекс изображения
// // // };

// // // #endif // DRIFTWINDOW_H
// // #ifndef DRIFTWINDOW_H
// // #define DRIFTWINDOW_H

// // #include <QDialog>
// // #include <QGraphicsScene>
// // #include <QGraphicsView>
// // #include <QtCharts/QChartView>
// // #include <QtCharts/QLineSeries>
// // #include <QTableWidget>
// // #include <QSlider>
// // #include <QCheckBox>
// // #include <QPushButton>
// // #include <opencv2/opencv.hpp>

// // class DriftWindow : public QDialog {
// //     Q_OBJECT

// // public:
// //     explicit DriftWindow(QWidget* parent = nullptr);
// //     ~DriftWindow();

// //     void setDriftData(const std::vector<double>& drifts, 
// //                       const std::vector<std::vector<double>>& detailedDrifts, 
// //                       const std::vector<cv::Mat>& images, 
// //                       const cv::Size& patternSize);

// // private slots:
// //     void onImageSliderChanged(int value);
// //     void onToggleVectors(bool checked);
// //     void onShowGraph();
// //     void onShowTable();

// // protected:
// //     void wheelEvent(QWheelEvent* event) override;

// // private:
// //     void setupUI();
// //     void updateChart(const std::vector<double>& drifts);
// //     void updateTable(const std::vector<std::vector<double>>& detailedDrifts);
// //     void visualizeDrift();

// //     QChartView* chartView;
// //     QLineSeries* driftSeries;
// //     QTableWidget* driftTable;
// //     QGraphicsScene* driftScene;
// //     QGraphicsView* driftView;

// //     QSlider* imageSlider;  // Ползунок для переключения изображений
// //     QCheckBox* toggleVectors; // Чекбокс для включения/выключения векторов
// //     QPushButton* showGraphButton; // Кнопка для выноса графика
// //     QPushButton* showTableButton; // Кнопка для выноса таблицы

// //     std::vector<cv::Mat> images;  // Гиперспектральные изображения
// //     std::vector<std::vector<cv::Point2f>> allCorners; // Углы для каждого изображения
// //     cv::Size patternSize;
// //     bool drawVectors; // Флаг для отрисовки векторов
// //     int currentImageIndex; // Текущий индекс изображения
// // };

// // #endif // DRIFTWINDOW_H
// #ifndef DRIFTWINDOW_H
// #define DRIFTWINDOW_H

// #include <QDialog>
// #include <QGraphicsScene>
// #include <QGraphicsView>
// #include <QtCharts/QChartView>
// #include <QtCharts/QLineSeries>
// #include <QtCharts/QScatterSeries>
// #include <QTableWidget>
// #include <QSlider>
// #include <QCheckBox>
// #include <QPushButton>
// #include <opencv2/opencv.hpp>
// #include <vector>

// class DriftWindow : public QDialog {
//     Q_OBJECT

// public:
//     explicit DriftWindow(QWidget* parent = nullptr);
//     ~DriftWindow();
//     void onExportToExcel();

//     void setDriftData(const std::vector<double>& drifts, 
//                       const std::vector<std::vector<double>>& detailedDrifts, 
//                       const std::vector<cv::Mat>& images, 
//                       const cv::Size& patternSize);

// private slots:
//     void onImageSliderChanged(int value);
//     void onToggleVectors(bool checked);
//     void onShowGraph();
//     void onShowTable();

// protected:
//     void wheelEvent(QWheelEvent* event) override;

// private:
//     void setupUI();
//     void updateChart(const std::vector<double>& drifts);
//     void updateTable(const std::vector<std::vector<double>>& detailedDrifts);
//     void visualizeDrift();
//     void highlightMaxDriftInTable(const std::vector<std::vector<double>>& detailedDrifts);

//     QChartView* chartView;
//     QLineSeries* driftSeries;
//     QScatterSeries* scatterSeries;
//     QTableWidget* driftTable;
//     QGraphicsScene* driftScene;
//     QGraphicsView* driftView;

//     QSlider* imageSlider;  // Ползунок для переключения изображений
//     QCheckBox* toggleVectors; // Чекбокс для включения/выключения векторов
//     QPushButton* showGraphButton; // Кнопка для выноса графика
//     QPushButton* showTableButton; // Кнопка для выноса таблицы
//     QPushButton* exportButton; // Кнопка для выноса таблицы

//     std::vector<cv::Mat> images;  // Гиперспектральные изображения
//     std::vector<std::vector<cv::Point2f>> allCorners; // Углы для каждого изображения
//     cv::Size patternSize;
//     bool drawVectors; // Флаг для отрисовки векторов
//     int currentImageIndex; // Текущий индекс изображения
// };

// #endif // DRIFTWINDOW_H


#ifndef DRIFTWINDOW_H
#define DRIFTWINDOW_H

#include <QDialog>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTableWidget>
#include <QSlider>
#include <QCheckBox>
#include <QPushButton>
#include <QStandardPaths>
#include <QFile>
#include <QTextStream>
#include <opencv2/opencv.hpp>
#include <vector>


#include "ChannelConfig.h" // Для работы с конфигурацией каналов


class DriftWindow : public QDialog {
    Q_OBJECT

public:
    explicit DriftWindow(QWidget* parent = nullptr);
    ~DriftWindow();

    void setDriftData(const std::vector<cv::Mat>& images, const cv::Size& patternSize);

private slots:
    void onImageSliderChanged(int value);
    void onExportToCSV();

protected:
    void wheelEvent(QWheelEvent* event) override;

private:
    void setupUI();
    void visualizeDrift();
    void writeDriftDataToCSV(const QString& filename);

    QGraphicsScene* driftScene;
    QGraphicsView* driftView;

    QSlider* imageSlider;  // Ползунок для переключения изображений
    QPushButton* exportButton; // Кнопка для экспорта таблицы

    std::vector<cv::Mat> images;  // Гиперспектральные изображения
    std::vector<std::vector<cv::Point2f>> allCorners; // Углы для каждого изображения
    cv::Size patternSize;
    int currentImageIndex; // Текущий индекс изображения
};

#endif // DRIFTWINDOW_H
