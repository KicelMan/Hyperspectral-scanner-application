// include/LEDController.h
#ifndef LEDCONTROLLER_H
#define LEDCONTROLLER_H

#include <QObject>
#include <QMap>
#include <QRadioButton>
#include "SerialPortManager.h"

class LEDController : public QObject {
    Q_OBJECT
public:
    explicit LEDController(SerialPortManager* serialManager, QObject* parent = nullptr);
    ~LEDController();

    /**
     * @brief Включает выбранный канал с заданной яркостью.
     * @param userChannel Номер пользовательского канала.
     * @param brightness Значение яркости (например, от 0 до 4095).
     */
    void enableChannel(int userChannel, int brightness);

    /**
     * @brief Выключает выбранный канал.
     * @param userChannel Номер пользовательского канала.
     */
    void disableChannel(int userChannel);

    /**
     * @brief Устанавливает яркость для всех каналов.
     * @param brightness Значение яркости.
     */
    void setBrightness(int brightness);
    void enableRaw(uint8_t realChannel, int brightness);
    void disableRaw(uint8_t realChannel);



signals:
    /**
     * @brief Сигнал, отправляемый при включении канала.
     * @param userChannel Номер пользовательского канала.
     */
    void channelEnabled(int userChannel);

    /**
     * @brief Сигнал, отправляемый при выключении канала.
     * @param userChannel Номер пользовательского канала.
     */
    void channelDisabled(int userChannel);

private:
    /**
     * @brief Отправляет PWM-значение на заданный реальный канал.
     * @param channelNumber Номер реального канала.
     * @param pwmValue PWM-значение (например, от 0 до 4095).
     */
    void sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue);


    SerialPortManager* serialPortManager; ///< Менеджер последовательного порта.
    QMap<int, int> channelMapping;         ///< Маппинг пользовательских каналов на реальные каналы.
};

#endif // LEDCONTROLLER_H
