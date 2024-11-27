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

    std::vector<double> analyzeDrift(const std::vector<cv::Mat>& images, const cv::Size& patternSize);
    const std::vector<std::vector<double>>& getDetailedDrift() const;

private:
    std::vector<std::vector<double>> detailedDrift; // Подробные отклонения по углам
};

#endif // DRIFTANALYZER_H
