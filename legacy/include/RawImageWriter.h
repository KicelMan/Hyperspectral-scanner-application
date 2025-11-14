// include/RawImageWriter.h
#ifndef RAWIMAGEWRITER_H
#define RAWIMAGEWRITER_H

#include <vector>
#include <opencv2/opencv.hpp>
#include <QString>

class RawImageWriter {
public:
    RawImageWriter();
    ~RawImageWriter();

    /**
     * @brief Записывает вектор изображений в RAW-файл.
     * @param images Вектор изображений (cv::Mat).
     * @param outputPath Путь к файлу без расширения (например, "path/to/image").
     * @return Возвращает true при успешной записи, иначе false.
     */
    bool writeRaw(const std::vector<cv::Mat>& images, const QString& outputPath);
};

#endif // RAWIMAGEWRITER_H
