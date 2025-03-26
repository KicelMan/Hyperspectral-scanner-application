// src/RawImageWriter.cpp
#include "RawImageWriter.h"
#include <fstream>
#include <spdlog/spdlog.h>
#include <QMessageBox>

RawImageWriter::RawImageWriter() {
    // Конструктор
}

RawImageWriter::~RawImageWriter() {
    // Деструктор
}

bool RawImageWriter::writeRaw(const std::vector<cv::Mat>& images, const QString& outputPath) {
    if (images.empty()) {
        spdlog::error("Нет изображений для записи RAW-файла.");
        //QMessageBox::critical(nullptr, "Ошибка", "Нет изображений для записи RAW-файла.");
        return false;
    }

    // Проверка, что все изображения имеют одинаковый размер и тип
    cv::Size imageSize = images[0].size();
    int type = images[0].type();

    for (size_t i = 1; i < images.size(); ++i) {
        if (images[i].size() != imageSize || images[i].type() != type) {
            spdlog::error("Изображения имеют разные размеры или типы.");
            //QMessageBox::critical(nullptr, "Ошибка", "Изображения имеют разные размеры или типы.");
            return false;
        }
    }

    // Создание гиперспектрального изображения
    int numberOfChannels = static_cast<int>(images.size());
    cv::Mat hyperspectralImage;
    cv::merge(images, hyperspectralImage);

    // Сохранение RAW-файла
    QString rawFilePath = outputPath + ".raw";
    std::ofstream outFile(rawFilePath.toStdString(), std::ios::binary);
    if (!outFile) {
        spdlog::error("Не удалось открыть файл для записи RAW-файла: {}", rawFilePath.toStdString());
        //QMessageBox::critical(nullptr, "Ошибка", "Не удалось открыть файл для записи RAW-файла.");
        return false;
    }



    outFile.write(reinterpret_cast<const char*>(hyperspectralImage.data), hyperspectralImage.total() * hyperspectralImage.elemSize());
    outFile.close();



    spdlog::info("RAW-файл успешно сохранен по пути {}", rawFilePath.toStdString());




//tif
 QString tiffFilePath = outputPath + ".tif";
    std::vector<int> compression_params = {cv::IMWRITE_TIFF_COMPRESSION, 1}; // Без сжатия

    if (!cv::imwrite(tiffFilePath.toStdString(), hyperspectralImage, compression_params)) {
        spdlog::error("Ошибка при сохранении TIFF-файла: {}", tiffFilePath.toStdString());
        return false;
    }

    spdlog::info("TIFF-файл успешно сохранен: {}", tiffFilePath.toStdString());


    return true;
}
