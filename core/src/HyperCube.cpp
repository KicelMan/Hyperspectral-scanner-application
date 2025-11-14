#include "hyperspectral/core/HyperCube.hpp"

#include <stdexcept>

namespace hyperspectral::core {

HyperCube::HyperCube()
    : m_width(0),
      m_height(0),
      m_bands(0),
      m_data() {
}

HyperCube::HyperCube(std::uint32_t width,
                     std::uint32_t height,
                     std::uint32_t bands)
    : m_width(width),
      m_height(height),
      m_bands(bands),
      m_data() {
    const std::size_t totalSize =
        static_cast<std::size_t>(width) *
        static_cast<std::size_t>(height) *
        static_cast<std::size_t>(bands);
    m_data.assign(totalSize, 0.0f);
}

std::uint32_t HyperCube::width() const {
    return m_width;
}

std::uint32_t HyperCube::height() const {
    return m_height;
}

std::uint32_t HyperCube::bands() const {
    return m_bands;
}

bool HyperCube::isEmpty() const {
    return m_data.empty();
}

float HyperCube::at(std::uint32_t x,
                    std::uint32_t y,
                    std::uint32_t band) const {
    const std::size_t idx = index(x, y, band);
    return m_data[idx];
}

void HyperCube::set(std::uint32_t x,
                    std::uint32_t y,
                    std::uint32_t band,
                    float value) {
    const std::size_t idx = index(x, y, band);
    m_data[idx] = value;
}

const std::vector<float>& HyperCube::rawData() const {
    return m_data;
}

std::size_t HyperCube::index(std::uint32_t x,
                             std::uint32_t y,
                             std::uint32_t band) const {
    if (x >= m_width || y >= m_height || band >= m_bands) {
        throw std::out_of_range("HyperCube::index: coordinates out of range");
    }

    const std::size_t planeSize =
        static_cast<std::size_t>(m_width) *
        static_cast<std::size_t>(m_height);
    const std::size_t linearIndex =
        static_cast<std::size_t>(band) * planeSize +
        static_cast<std::size_t>(y) * static_cast<std::size_t>(m_width) +
        static_cast<std::size_t>(x);

    return linearIndex;
}

} // namespace hyperspectral::core
