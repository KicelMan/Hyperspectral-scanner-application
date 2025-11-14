#ifndef HYPERSPECTRAL_DEVICES_ICAMERA_HPP
#define HYPERSPECTRAL_DEVICES_ICAMERA_HPP

#include "hyperspectral/core/AcquisitionSettings.hpp"
#include "hyperspectral/core/HyperCube.hpp"

namespace hyperspectral::devices {

class ICamera {
public:
    virtual ~ICamera() = default;

    virtual bool open() = 0;
    virtual void close() = 0;
    [[nodiscard]] virtual bool isOpen() const = 0;

    virtual bool startAcquisition() = 0;
    virtual void stopAcquisition() = 0;

    [[nodiscard]] virtual hyperspectral::core::HyperCube capture(
        const hyperspectral::core::AcquisitionSettings& settings) = 0;
};

} // namespace hyperspectral::devices

#endif
