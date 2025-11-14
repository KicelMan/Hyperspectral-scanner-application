#ifndef HYPERSPECTRAL_CORE_HYPERCUBE_HPP
#define HYPERSPECTRAL_CORE_HYPERCUBE_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace hyperspectral::core {

class HyperCube {
public:
    HyperCube();

    HyperCube(std::uint32_t width,
              std::uint32_t height,
              std::uint32_t bands);

    std::uint32_t width() const;
    std::uint32_t height() const;
    std::uint32_t bands() const;

    bool isEmpty() const;

    float at(std::uint32_t x,
             std::uint32_t y,
             std::uint32_t band) const;

    void set(std::uint32_t x,
             std::uint32_t y,
             std::uint32_t band,
             float value);

    const std::vector<float>& rawData() const;

private:
    std::uint32_t m_width;
    std::uint32_t m_height;
    std::uint32_t m_bands;
    std::vector<float> m_data;

    std::size_t index(std::uint32_t x,
                      std::uint32_t y,
                      std::uint32_t band) const;
};

} // namespace hyperspectral::core

#endif
