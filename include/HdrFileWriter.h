// include/HdrFileWriter.h
#ifndef HDRFILEWRITER_H
#define HDRFILEWRITER_H

#include <QString>
#include <vector>

/**
 * @brief Структура для хранения данных .hdr файла.
 */
struct HdrData {
    QString deviceType;
    QString sensorType;
    QString acquisitionTime;
    int samples;
    int lines;
    int bands;
    QString interleave;
    int dataType;
    int byteOrder;
    QString defaultBands;
    std::vector<double> wavelengths;
};

class HdrFileWriter {
public:
    HdrFileWriter();
    ~HdrFileWriter();

    /**
     * @brief Записывает данные в .hdr файл.
     * @param hdrData Структура с данными для .hdr файла.
     * @param outputPath Путь к RAW-файлу без расширения (например, "path/to/image.raw").
     * @return Возвращает true при успешной записи, иначе false.
     */
    bool writeHdr(const HdrData& hdrData, const QString& outputPath);
};

#endif // HDRFILEWRITER_H
