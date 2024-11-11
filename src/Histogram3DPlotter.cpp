// Histogram3DPlotter.cpp

#include "Histogram3DPlotter.h"
#include <QMessageBox>
#include <algorithm>
#include <cmath>
#include <spdlog/spdlog.h>

// Конструктор
Histogram3DPlotter::Histogram3DPlotter(QObject* parent)
    : QObject(parent),
      surfaceGraph(new Q3DSurface()),
      proxy(new QSurfaceDataProxy()),
      series(new QSurface3DSeries(proxy))
{
    // Настройка серии данных
    series->setDrawMode(QSurface3DSeries::DrawSurface);
    series->setFlatShadingEnabled(false);
    surfaceGraph->addSeries(series);

    // Настройка осей
    QValue3DAxis *axisX = new QValue3DAxis;
    axisX->setTitle("Log10(Exposure)");
    axisX->setLabelFormat("%.2f");
    surfaceGraph->setAxisX(axisX);

    QValue3DAxis *axisY = new QValue3DAxis;
    axisY->setTitle("Pixel Brightness");
    axisY->setLabelFormat("%i");
    surfaceGraph->setAxisY(axisY);

    QValue3DAxis *axisZ = new QValue3DAxis;
    axisZ->setTitle("Pixel Count");
    axisZ->setLabelFormat("%i");
    surfaceGraph->setAxisZ(axisZ);

    // Настройка визуальных параметров
    surfaceGraph->activeTheme()->setType(Q3DTheme::ThemeQt);
    surfaceGraph->activeTheme()->setBackgroundEnabled(true);
    surfaceGraph->activeTheme()->setGridEnabled(true);
    surfaceGraph->activeTheme()->setLabelBackgroundEnabled(false);
    surfaceGraph->setShadowQuality(QAbstract3DGraph::ShadowQualityNone);
}

// Деструктор
Histogram3DPlotter::~Histogram3DPlotter()
{
    delete surfaceGraph;
    // Прокси и серия данных будут удалены автоматически
}

// Метод для построения 3D-гистограммы
void Histogram3DPlotter::plot3DHistogram(const std::vector<HistogramData>& histograms)
{
    if (histograms.empty()) {
        QMessageBox::warning(nullptr, "Предупреждение", "Нет данных для построения графика.");
        return;
    }

    // Создание данных для графика
    QSurfaceDataArray *dataArray = new QSurfaceDataArray;
    dataArray->reserve(histograms.size());

    for (const auto& histData : histograms) {
        QSurfaceDataRow *newRow = new QSurfaceDataRow(histData.histogram.size());
        for (size_t i = 0; i < histData.histogram.size(); ++i) {
            (*newRow)[i].setPosition(QVector3D(histData.exposureLog, static_cast<float>(i), static_cast<float>(histData.histogram[i])));
        }
        *dataArray << newRow;
    }

    proxy->resetArray(dataArray);

    // Настройка осей
    QValue3DAxis *axisX = qobject_cast<QValue3DAxis*>(surfaceGraph->axisX());
    QValue3DAxis *axisY = qobject_cast<QValue3DAxis*>(surfaceGraph->axisY());
    QValue3DAxis *axisZ = qobject_cast<QValue3DAxis*>(surfaceGraph->axisZ());

    if (axisX && !histograms.empty()) {
        double minExposure = histograms.front().exposureLog;
        double maxExposure = histograms.back().exposureLog;
        axisX->setRange(minExposure, maxExposure);
    }

    if (axisZ) {
        // Определение максимального значения для оси Z
        int maxCount = 0;
        for (const auto& histData : histograms) {
            int currentMax = *std::max_element(histData.histogram.begin(), histData.histogram.end());
            if (currentMax > maxCount)
                maxCount = currentMax;
        }
        axisZ->setRange(0, maxCount * 1.1); // Немного больше максимального значения
    }

    // Обновление визуальных параметров (если необходимо)
    surfaceGraph->activeTheme()->setType(Q3DTheme::ThemeQt);
    surfaceGraph->activeTheme()->setBackgroundEnabled(true);
    surfaceGraph->activeTheme()->setGridEnabled(true);
    surfaceGraph->activeTheme()->setLabelBackgroundEnabled(false);

    surfaceGraph->setShadowQuality(QAbstract3DGraph::ShadowQualityNone);
}

// Метод для получения Q3DSurface
Q3DSurface* Histogram3DPlotter::getSurfaceGraph() const
{
    return surfaceGraph;
}
