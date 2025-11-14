#ifndef HYPERSPECTRAL_DEVICES_DUMMYLEDCONTROLLER_HPP
#define HYPERSPECTRAL_DEVICES_DUMMYLEDCONTROLLER_HPP

#include "hyperspectral/devices/ILedController.hpp"

namespace hyperspectral::devices {

class DummyLedController : public ILedController {
public:
    DummyLedController();

    bool connect() override;
    void disconnect() override;
    [[nodiscard]] bool isConnected() const override;

    bool setChannelIntensity(std::size_t channelIndex,
                             double intensity) override;

    bool switchOffAll() override;

private:
    bool m_isConnected;
};

} // namespace hyperspectral::devices

#endif
