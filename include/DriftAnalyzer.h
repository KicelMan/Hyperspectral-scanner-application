#ifndef DRIFTANALYZER_H
#define DRIFTANALYZER_H

#include <QObject>
#include <opencv2/opencv.hpp>
#include <vector>

class DriftAnalyzer : public QObject {
    Q_OBJECT

public:
    explicit DriftAnalyzer(QObject* parent = nullptr);
    ~DriftAnalyzer();

    /**
     * @brief Анализирует дрейф углов на всех каналах изображения.
     * @param images Вектор cv::Mat, представляющий каналы гиперспектрального изображения.
     * @param patternSize Размер шахматной доски (внутренние углы).
     * @return Вектор средних отклонений для каждого канала.
     */
    std::vector<double> analyzeDrift(const std::vector<cv::Mat>& images, const cv::Size& patternSize);

    /**
     * @brief Возвращает подробные отклонения по углам.
     * @return Матрица отклонений.
     */
    const std::vector<std::vector<double>>& getDetailedDrift() const;

private:
    std::vector<std::vector<double>> detailedDrift; // Подробные отклонения по углам
};

#endif // DRIFTANALYZER_H
