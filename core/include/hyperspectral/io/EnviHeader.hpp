#ifndef HYPERSPECTRAL_IO_ENVI_HEADER_HPP
#define HYPERSPECTRAL_IO_ENVI_HEADER_HPP

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <cstdint>
#include <cstddef>

namespace hyperspectral::io {

class EnviHeader
{
public:
    // Перечисления максимально близки к ENVI-спеку :contentReference[oaicite:1]{index=1}
    enum class Interleave
    {
        BSQ,
        BIL,
        BIP
    };

    enum class DataType
    {
        Int8        = 1,   // byte
        Int16       = 2,   // 16-bit signed
        Int32       = 3,   // 32-bit signed
        Float32     = 4,   // 32-bit float
        Float64     = 5,   // 64-bit float
        Complex32   = 6,   // complex (2x32)
        Complex64   = 9,   // complex (2x64)
        UInt16      = 12,  // 16-bit unsigned
        UInt32      = 13,  // 32-bit unsigned
        Int64       = 14,  // 64-bit signed
        UInt64      = 15   // 64-bit unsigned
    };

    enum class ByteOrder
    {
        LittleEndian = 0,
        BigEndian    = 1
    };

    struct BandInfo
    {
        double      wavelength = 0.0;   // центр полосы
        double      fwhm       = 0.0;   // FWHM той же размерности :contentReference[oaicite:2]{index=2}
        std::string name;              // человекочитаемое имя канала
    };

    EnviHeader();

    // --- Метаданные верхнего уровня ---

    EnviHeader& setDescription(const std::string& text);
    EnviHeader& setDeviceType(const std::string& text);
    EnviHeader& setSensorType(const std::string& text);

    /// Формат можешь выбрать сам (ENVI рекомендует ISO 8601, но это не строго). :contentReference[oaicite:3]{index=3}
    EnviHeader& setAcquisitionTime(const std::string& text);

    // --- Размеры ---

    EnviHeader& setSize(std::int32_t samples,
                        std::int32_t lines,
                        std::int32_t bands);

    EnviHeader& setSamples(std::int32_t samples);
    EnviHeader& setLines(std::int32_t lines);
    EnviHeader& setBands(std::int32_t bands);

    // --- Формат данных / файл ---

    EnviHeader& setHeaderOffset(std::int32_t offsetBytes);
    EnviHeader& setFileType(const std::string& fileType);

    EnviHeader& setInterleave(Interleave interleave);
    EnviHeader& setDataType(DataType type);
    EnviHeader& setByteOrder(ByteOrder order);

    // --- Отображение / band selection ---

    EnviHeader& setDefaultBands(const std::vector<std::int32_t>& bands);
    EnviHeader& setBandNames(const std::vector<std::string>& names);

    // --- Спектральная информация ---

    EnviHeader& setWavelengths(const std::vector<double>& wavelengths);
    EnviHeader& setFwhm(const std::vector<double>& fwhm);
    EnviHeader& setWavelengthUnits(const std::string& units);

    /// Удобный метод: одной структурой задаёшь wavelength + fwhm + имя канала.
    EnviHeader& setBandInfo(const std::vector<BandInfo>& bands);

    // --- Геоинфа и прочие полезные поля ---

    /// map info = { ... } (строку формируешь сам по вкусу / по ENVI). :contentReference[oaicite:4]{index=4}
    EnviHeader& setMapInfo(const std::string& mapInfo);

    /// data ignore value = ...
    EnviHeader& setDataIgnoreValue(double value);

    // --- Комментарии и произвольные поля ---

    /// Добавить произвольную строку-комментарий (будет записана как строка, начинающаяся с ';').
    EnviHeader& addCommentLine(const std::string& line);

    /// Произвольное поле формата "key = value".
    /// Например: setCustomField("led config file", "led_config.json");
    EnviHeader& setCustomField(const std::string& key,
                               const std::string& value);

    /// Записать header в basePath + ".hdr".
    /// Возвращает false при ошибке (например, не заданы обязательные поля).
    bool write(const std::string& basePath) const;

private:
    static std::string interleaveToString(Interleave interleave);

private:
    // Верхний уровень
    std::optional<std::string> m_description;
    std::optional<std::string> m_deviceType;
    std::optional<std::string> m_sensorType;
    std::optional<std::string> m_acquisitionTime;

    // Размеры
    std::optional<std::int32_t> m_samples;
    std::optional<std::int32_t> m_lines;
    std::optional<std::int32_t> m_bands;

    // Формат/файл
    std::int32_t m_headerOffset;
    std::string  m_fileType;
    std::optional<Interleave> m_interleave;
    std::optional<DataType>   m_dataType;
    std::optional<ByteOrder>  m_byteOrder;

    // Отображение
    std::vector<std::int32_t> m_defaultBands;
    std::vector<std::string>  m_bandNames;

    // Спектральные поля
    std::vector<double>       m_wavelengths;
    std::vector<double>       m_fwhm;
    std::optional<std::string> m_wavelengthUnits;

    // Прочее
    std::optional<std::string> m_mapInfo;
    std::optional<double>      m_dataIgnoreValue;

    // Комментарии и произвольные поля
    std::vector<std::string>              m_commentLines;
    std::map<std::string, std::string>    m_customFields;
};

} // namespace hyperspectral::io

#endif // HYPERSPECTRAL_IO_ENVI_HEADER_HPP
