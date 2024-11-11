// Histogram3DPlotter.h

#ifndef HISTOGRAM3DPLOTTER_H
#define HISTOGRAM3DPLOTTER_H

#include <QObject>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>
#include <QtDataVisualization/Q3DSurface>
#include <QtDataVisualization/QSurfaceDataProxy>
#include <QtDataVisualization/QSurface3DSeries>
#include <QtDataVisualization/QValue3DAxis>



// Структура для хранения данных гистограммы
struct HistogramData {
    double exposureLog; // Log10(Exposure in microseconds)
    std::vector<int> histogram; // Pixel counts for brightness 0-255
};

class Histogram3DPlotter : public QObject
{
    Q_OBJECT
public:
    explicit Histogram3DPlotter(QObject* parent = nullptr);
    ~Histogram3DPlotter();

    // Функция для построения 3D-гистограммы
    void plot3DHistogram(const std::vector<HistogramData>& histograms);

    // Метод для получения указателя на Q3DSurface
    Q3DSurface* getSurfaceGraph() const;

private:
    Q3DSurface *surfaceGraph;           // 3D-сцена
    QSurfaceDataProxy *proxy;           // Прокси для данных
    QSurface3DSeries *series;           // Серия данных
};

#endif // HISTOGRAM3DPLOTTER_H
