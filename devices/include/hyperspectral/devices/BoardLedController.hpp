#ifndef HYPERSPECTRAL_DEVICES_BOARD_LED_CONTROLLER_HPP
#define HYPERSPECTRAL_DEVICES_BOARD_LED_CONTROLLER_HPP

#include <cstdint>
#include <cstddef>
#include <memory>
#include <vector>

namespace hyperspectral::devices {

/// Простая абстракция "порта", через который мы шлём байты.
/// Тут НЕТ Qt, только чистый интерфейс.
/// В UI-слое можно будет сделать адаптер вокруг QSerialPort.
class ISerialPort
{
public:
    virtual ~ISerialPort() = default;

    /// Порт уже открыт/готов? (открытием/закрытием занимается внешний код).
    [[nodiscard]] virtual bool isConnected() const = 0;

    /// Отправить size байт. true, если получилось.
    virtual bool send(const std::uint8_t* data, std::size_t size) = 0;
};

/// Контроллер светодиодной платы.
/// Логический номер канала == аппаратный номер канала.
/// Никаких Qt, только работа с байтами и протоколом.
class BoardLedController
{
public:
    /// \param port       — внешний порт (реализация ISerialPort, например, через Qt в UI-слое)
    /// \param channelCount — сколько каналов реально есть на плате (0..channelCount-1)
    BoardLedController(std::shared_ptr<ISerialPort> port,
                       std::uint8_t channelCount);

    /// Проверяет, что последовательный порт подключен, и помечает контроллер как "готовый".
    bool connect();

    /// Просто помечает контроллер как "отключённый".
    /// Сам порт НЕ закрывается — этим управляет тот, кто создавал ISerialPort.
    void disconnect();

    [[nodiscard]] bool isConnected() const;

    /// Включить канал с заданным PWM (0..4095).
    /// Возвращает false, если канал вне диапазона или порт не доступен.
    bool enableChannel(std::uint8_t channel, std::uint16_t pwm);

    /// Выключить канал (PWM = 0).
    bool disableChannel(std::uint8_t channel);

    /// Установить одинаковый PWM для всех каналов.
    bool setBrightnessAll(std::uint16_t pwm);

    /// Выключить все каналы (PWM = 0).
    bool switchOffAll();

private:
    /// Формирует и отправляет пакет вида:
    /// [0x01, channel, pwm_hi, pwm_lo]
    bool sendPwmValueToChannel(std::uint8_t channel, std::uint16_t pwm);

private:
    std::shared_ptr<ISerialPort> m_port;
    std::uint8_t                 m_channelCount;
    bool                         m_connected;
};

} // namespace hyperspectral::devices

#endif // HYPERSPECTRAL_DEVICES_BOARD_LED_CONTROLLER_HPP
