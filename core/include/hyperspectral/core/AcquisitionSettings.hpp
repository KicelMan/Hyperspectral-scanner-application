#ifndef HYPERSPECTRAL_CORE_ACQUISITIONSETTINGS_HPP
#define HYPERSPECTRAL_CORE_ACQUISITIONSETTINGS_HPP

#include <cstdint>
#include <vector>

namespace hyperspectral::core {

struct AcquisitionSettings {
    std::uint32_t width;
    std::uint32_t height;
    std::uint32_t bands;
    double exposureTimeMilliseconds;
    std::vector<std::uint32_t> ledChannelSequence;

    AcquisitionSettings()
        : width(0),
          height(0),
          bands(0),
          exposureTimeMilliseconds(0.0),
          ledChannelSequence() {
    }

    AcquisitionSettings(std::uint32_t imageWidth,
                        std::uint32_t imageHeight,
                        std::uint32_t spectralBands,
                        double exposure,
                        const std::vector<std::uint32_t>& channels)
        : width(imageWidth),
          height(imageHeight),
          bands(spectralBands),
          exposureTimeMilliseconds(exposure),
          ledChannelSequence(channels) {
    }
};

} // namespace hyperspectral::core

#endif
