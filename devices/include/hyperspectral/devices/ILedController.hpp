#ifndef HYPERSPECTRAL_DEVICES_ILEDCONTROLLER_HPP
#define HYPERSPECTRAL_DEVICES_ILEDCONTROLLER_HPP

#include <cstddef>

namespace hyperspectral::devices {

class ILedController {
public:
    virtual ~ILedController() = default;

    virtual bool connect() = 0;
    virtual void disconnect() = 0;
    [[nodiscard]] virtual bool isConnected() const = 0;

    virtual bool setChannelIntensity(std::size_t channelIndex,
                                     double intensity) = 0;

    virtual bool switchOffAll() = 0;
};

} // namespace hyperspectral::devices

#endif
