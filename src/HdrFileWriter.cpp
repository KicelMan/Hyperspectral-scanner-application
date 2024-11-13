// src/HdrFileWriter.cpp
#include "HdrFileWriter.h"
#include <QFile>
#include <QTextStream>
#include <spdlog/spdlog.h>
#include <QMessageBox>

HdrFileWriter::HdrFileWriter() {
    // Конструктор
}

HdrFileWriter::~HdrFileWriter() {
    // Деструктор
}

bool HdrFileWriter::writeHdr(const HdrData& hdrData, const QString& outputPath) {
    QString hdrFilePath = outputPath + ".hdr";
    QFile hdrFile(hdrFilePath);
    if (!hdrFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        spdlog::error("Не удалось открыть .hdr файл для записи: {}", hdrFilePath.toStdString());
        //QMessageBox::critical(nullptr, "Ошибка", "Не удалось открыть .hdr файл для записи.");
        return false;
    }

    QTextStream out(&hdrFile);
    out << "ENVI\n";
    out << "description = { Created by Hyperspectral Scanner Application }\n";
    out << "file type = ENVI\n\n";

    out << "Device type: " << hdrData.deviceType << "\n";
    out << "Sensor type: " << hdrData.sensorType << "\n";
    out << "Acquisition time = " << hdrData.acquisitionTime << "\n\n";

    out << "samples = " << hdrData.samples << "\n";
    out << "lines = " << hdrData.lines << "\n";
    out << "bands = " << hdrData.bands << "\n\n";

    out << "interleave = " << hdrData.interleave << "\n";
    out << "data type = " << hdrData.dataType << "\n";
    out << "byte order = " << hdrData.byteOrder << "\n";
    out << "default bands = {" << hdrData.defaultBands << "}\n\n";

    out << "Wavelength = {\n";
    for (size_t i = 0; i < hdrData.wavelengths.size(); ++i) {
        out << hdrData.wavelengths[i];
        if (i != hdrData.wavelengths.size() - 1)
            out << ",\n";
        else
            out << "\n";
    }
    out << "}\n";

    hdrFile.close();
    spdlog::info(".hdr файл успешно сохранен по пути {}", hdrFilePath.toStdString());
    return true;
}
