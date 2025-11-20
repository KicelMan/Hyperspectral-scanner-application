#include "hyperspectral/devices/BoardLedController.hpp"

#include <algorithm> // std::clamp

namespace hyperspectral::devices {

BoardLedController::BoardLedController(std::shared_ptr<ISerialPort> port,
                                       std::uint8_t channelCount)
    : m_port(std::move(port)),
      m_channelCount(channelCount),
      m_connected(false)
{
}

bool BoardLedController::connect()
{
    if (!m_port) {
        // Нет порта — работать не сможем
        m_connected = false;
        return false;
    }

    if (!m_port->isConnected()) {
        // В этой архитектуре "открытием" порта занимается не контроллер,
        // а внешний код (например, UI). Поэтому здесь только проверка.
        m_connected = false;
        return false;
    }

    m_connected = true;
    return true;
}

void BoardLedController::disconnect()
{
    // Порт физически НЕ закрываем — это делает владелец ISerialPort.
    m_connected = false;
}

bool BoardLedController::isConnected() const
{
    return m_connected && m_port && m_port->isConnected();
}

bool BoardLedController::enableChannel(std::uint8_t channel, std::uint16_t pwm)
{
    if (!isConnected()) {
        return false;
    }

    if (channel >= m_channelCount) {
        return false;
    }

    // Ограничим PWM в пределах 0..4095 (12 бит), как в старом проекте.
    std::uint16_t clampedPwm = static_cast<std::uint16_t>(
        std::clamp<std::uint32_t>(pwm, 0u, 4095u));

    return sendPwmValueToChannel(channel, clampedPwm);
}

bool BoardLedController::disableChannel(std::uint8_t channel)
{
    if (!isConnected()) {
        return false;
    }

    if (channel >= m_channelCount) {
        return false;
    }

    return sendPwmValueToChannel(channel, 0);
}

bool BoardLedController::setBrightnessAll(std::uint16_t pwm)
{
    if (!isConnected()) {
        return false;
    }

    bool ok = true;
    for (std::uint8_t ch = 0; ch < m_channelCount; ++ch) {
        if (!enableChannel(ch, pwm)) {
            ok = false;
        }
    }
    return ok;
}

bool BoardLedController::switchOffAll()
{
    if (!isConnected()) {
        return false;
    }

    bool ok = true;
    for (std::uint8_t ch = 0; ch < m_channelCount; ++ch) {
        if (!disableChannel(ch)) {
            ok = false;
        }
    }
    return ok;
}

bool BoardLedController::sendPwmValueToChannel(std::uint8_t channel,
                                               std::uint16_t pwm)
{
    if (!m_port || !m_port->isConnected()) {
        return false;
    }

    // Протокол такой же, как в старом LEDController:
    // [0x01, channel, pwm_hi, pwm_lo]
    std::uint8_t buffer[4];
    buffer[0] = 0x01;
    buffer[1] = channel;
    buffer[2] = static_cast<std::uint8_t>((pwm >> 8) & 0xFF);
    buffer[3] = static_cast<std::uint8_t>(pwm & 0xFF);

    return m_port->send(buffer, 4);
}

} // namespace hyperspectral::devices
