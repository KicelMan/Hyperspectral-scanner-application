#include "hyperspectral/io/EnviHeader.hpp"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

#include <spdlog/spdlog.h>

namespace hyperspectral::io {

EnviHeader::EnviHeader()
    : m_headerOffset(0),
      m_fileType("ENVI") // по умолчанию как в твоём старом .hdr
{
    // interleave и byte order можем по умолчанию оставить неустановленными,
    // а в write() подставить разумные значения, если пользователь их не задавал.
}

EnviHeader& EnviHeader::setDescription(const std::string& text)
{
    m_description = text;
    return *this;
}

EnviHeader& EnviHeader::setDeviceType(const std::string& text)
{
    m_deviceType = text;
    return *this;
}

EnviHeader& EnviHeader::setSensorType(const std::string& text)
{
    m_sensorType = text;
    return *this;
}

EnviHeader& EnviHeader::setAcquisitionTime(const std::string& text)
{
    m_acquisitionTime = text;
    return *this;
}

EnviHeader& EnviHeader::setSize(std::int32_t samples,
                                std::int32_t lines,
                                std::int32_t bands)
{
    m_samples = samples;
    m_lines   = lines;
    m_bands   = bands;
    return *this;
}

EnviHeader& EnviHeader::setSamples(std::int32_t samples)
{
    m_samples = samples;
    return *this;
}

EnviHeader& EnviHeader::setLines(std::int32_t lines)
{
    m_lines = lines;
    return *this;
}

EnviHeader& EnviHeader::setBands(std::int32_t bands)
{
    m_bands = bands;
    return *this;
}

EnviHeader& EnviHeader::setHeaderOffset(std::int32_t offsetBytes)
{
    m_headerOffset = offsetBytes;
    return *this;
}

EnviHeader& EnviHeader::setFileType(const std::string& fileType)
{
    m_fileType = fileType;
    return *this;
}

EnviHeader& EnviHeader::setInterleave(Interleave interleave)
{
    m_interleave = interleave;
    return *this;
}

EnviHeader& EnviHeader::setDataType(DataType type)
{
    m_dataType = type;
    return *this;
}

EnviHeader& EnviHeader::setByteOrder(ByteOrder order)
{
    m_byteOrder = order;
    return *this;
}

EnviHeader& EnviHeader::setDefaultBands(const std::vector<std::int32_t>& bands)
{
    m_defaultBands = bands;
    return *this;
}

EnviHeader& EnviHeader::setBandNames(const std::vector<std::string>& names)
{
    m_bandNames = names;
    return *this;
}

EnviHeader& EnviHeader::setWavelengths(const std::vector<double>& wavelengths)
{
    m_wavelengths = wavelengths;
    return *this;
}

EnviHeader& EnviHeader::setFwhm(const std::vector<double>& fwhm)
{
    m_fwhm = fwhm;
    return *this;
}

EnviHeader& EnviHeader::setWavelengthUnits(const std::string& units)
{
    m_wavelengthUnits = units;
    return *this;
}

EnviHeader& EnviHeader::setBandInfo(const std::vector<BandInfo>& bands)
{
    m_wavelengths.clear();
    m_fwhm.clear();
    m_bandNames.clear();

    m_wavelengths.reserve(bands.size());
    m_fwhm.reserve(bands.size());
    m_bandNames.reserve(bands.size());

    for (const auto& b : bands) {
        m_wavelengths.push_back(b.wavelength);
        m_fwhm.push_back(b.fwhm);
        m_bandNames.push_back(b.name);
    }

    // Если размер не был задан, можно задать bands автоматически
    if (!m_bands) {
        m_bands = static_cast<std::int32_t>(bands.size());
    }

    return *this;
}

EnviHeader& EnviHeader::setMapInfo(const std::string& mapInfo)
{
    m_mapInfo = mapInfo;
    return *this;
}

EnviHeader& EnviHeader::setDataIgnoreValue(double value)
{
    m_dataIgnoreValue = value;
    return *this;
}

EnviHeader& EnviHeader::addCommentLine(const std::string& line)
{
    m_commentLines.push_back(line);
    return *this;
}

EnviHeader& EnviHeader::setCustomField(const std::string& key,
                                       const std::string& value)
{
    m_customFields[key] = value;
    return *this;
}

std::string EnviHeader::interleaveToString(Interleave interleave)
{
    switch (interleave) {
    case Interleave::BSQ: return "bsq";
    case Interleave::BIL: return "bil";
    case Interleave::BIP: return "bip";
    default:              return "bip";
    }
}

bool EnviHeader::write(const std::string& basePath) const
{
    const std::string hdrPath = basePath + ".hdr";

    std::ofstream file(hdrPath, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        spdlog::error("EnviHeader: failed to open .hdr file for writing: {}", hdrPath);
        return false;
    }

    // --- Проверка обязательных полей (по ENVI-спеку) :contentReference[oaicite:5]{index=5} ---
    if (!m_samples || !m_lines || !m_bands || !m_dataType) {
        spdlog::error("EnviHeader: missing required fields (samples/lines/bands/data type)");
        return false;
    }

    // --- ENVI заголовок ---

    file << "ENVI\n";

    if (m_description && !m_description->empty()) {
        file << "description = { " << *m_description << " }\n";
    } else {
        file << "description = { Created by Hyperspectral Scanner Application }\n";
    }

    file << "file type = " << m_fileType << "\n\n";

    // Дополнительные строки в стиле старого проекта
    if (m_deviceType && !m_deviceType->empty()) {
        file << "Device type: " << *m_deviceType << "\n";
    }
    if (m_sensorType && !m_sensorType->empty()) {
        file << "Sensor type: " << *m_sensorType << "\n";
    }
    if (m_acquisitionTime && !m_acquisitionTime->empty()) {
        file << "Acquisition time = " << *m_acquisitionTime << "\n";
    }

    if (!m_commentLines.empty()) {
        for (const auto& c : m_commentLines) {
            file << "; " << c << "\n";
        }
    }

    if (m_deviceType || m_sensorType || m_acquisitionTime || !m_commentLines.empty()) {
        file << "\n";
    }

    // Размеры
    file << "samples = " << *m_samples << "\n";
    file << "lines   = " << *m_lines   << "\n";
    file << "bands   = " << *m_bands   << "\n";

    // Сдвиг (header offset)
    file << "header offset = " << m_headerOffset << "\n";

    // Тип файла
    file << "file type = " << m_fileType << "\n";

    // Data type — печатаем как номер ENVI типа.
    const auto dataTypeInt = static_cast<int>(*m_dataType);
    file << "data type = " << dataTypeInt << "\n";

    // Interleave
    const auto interleave = m_interleave.value_or(Interleave::BIP);
    file << "interleave = " << interleaveToString(interleave) << "\n";

    // Byte order
    const auto byteOrder = m_byteOrder.value_or(ByteOrder::LittleEndian);
    const int byteOrderInt = static_cast<int>(byteOrder);
    file << "byte order = " << byteOrderInt << "\n";

    // Wavelength units, data ignore value, map info — если заданы
    if (m_wavelengthUnits && !m_wavelengthUnits->empty()) {
        file << "wavelength units = " << *m_wavelengthUnits << "\n";
    }

    if (m_dataIgnoreValue) {
        file << "data ignore value = "
             << std::setprecision(16) << *m_dataIgnoreValue << "\n";
    }

    if (m_mapInfo && !m_mapInfo->empty()) {
        file << "map info = " << *m_mapInfo << "\n";
    }

    // Default bands (если есть)
    if (!m_defaultBands.empty()) {
        file << "default bands = {";
        for (std::size_t i = 0; i < m_defaultBands.size(); ++i) {
            file << m_defaultBands[i];
            if (i + 1 < m_defaultBands.size()) {
                file << ", ";
            }
        }
        file << "}\n";
    }

    // band names (если есть)
    if (!m_bandNames.empty()) {
        file << "band names = {\n";
        for (std::size_t i = 0; i < m_bandNames.size(); ++i) {
            file << "  " << m_bandNames[i];
            if (i + 1 < m_bandNames.size()) {
                file << ",\n";
            } else {
                file << "\n";
            }
        }
        file << "}\n";
    }

    // wavelength
    if (!m_wavelengths.empty()) {
        file << "wavelength = {\n";
        for (std::size_t i = 0; i < m_wavelengths.size(); ++i) {
            file << "  " << std::fixed << std::setprecision(4)
                 << m_wavelengths[i];
            if (i + 1 < m_wavelengths.size()) {
                file << ",\n";
            } else {
                file << "\n";
            }
        }
        file << "}\n";
    }

    // fwhm
    if (!m_fwhm.empty()) {
        file << "fwhm = {\n";
        for (std::size_t i = 0; i < m_fwhm.size(); ++i) {
            file << "  " << std::fixed << std::setprecision(4)
                 << m_fwhm[i];
            if (i + 1 < m_fwhm.size()) {
                file << ",\n";
            } else {
                file << "\n";
            }
        }
        file << "}\n";
    }

    // Произвольные поля "key = value"
    if (!m_customFields.empty()) {
        file << "\n";
        for (const auto& kv : m_customFields) {
            file << kv.first << " = " << kv.second << "\n";
        }
    }

    file.close();
    spdlog::info("EnviHeader: .hdr file written to {}", hdrPath);
    return true;
}

} // namespace hyperspectral::io
