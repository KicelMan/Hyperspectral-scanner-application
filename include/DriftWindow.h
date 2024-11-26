#ifndef DRIFTWINDOW_H
#define DRIFTWINDOW_H

#include <QDialog>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QTableWidget>
#include <opencv2/opencv.hpp>

class DriftWindow : public QDialog {
    Q_OBJECT

public:
    explicit DriftWindow(QWidget* parent = nullptr);
    ~DriftWindow();

    /**
     * @brief Устанавливает данные для отображения.
     * @param drifts Средние отклонения по каналам.
     * @param detailedDrifts Подробные отклонения.
     */

public:
    void setupUI(); // Метод для ручной настройки интерфейса
    void updateChart(const std::vector<double>& drifts);
    void updateTable(const std::vector<std::vector<double>>& detailedDrifts);
    void setDriftData(const std::vector<double>& drifts, 
                     const std::vector<std::vector<double>>& detailedDrifts, 
                     const std::vector<cv::Mat>& images, 
                     const cv::Size& patternSize);
    
    void visualizeDrift(const std::vector<cv::Mat>& images, 
                                 const std::vector<std::vector<double>>& detailedDrifts, 
                                 const cv::Size& patternSize);
    // Элементы интерфейса
    QChartView* chartView;
    QLineSeries* driftSeries;
    QTableWidget* driftTable;
    QGraphicsScene* driftScene;
    QGraphicsView* driftView;
};

#endif // DRIFTWINDOW_H
