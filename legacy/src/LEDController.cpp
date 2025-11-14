// src/LEDController.cpp
#include "LEDController.h"
#include <QMessageBox>
#include <spdlog/spdlog.h>

LEDController::LEDController(SerialPortManager* serialManager, QObject* parent)
    : QObject(parent), serialPortManager(serialManager)
{
    // Инициализация маппинга каналов
    channelMapping = {
        {0, 6}, {1, 5}, {2, 13}, {3, 3}, {4, 11},
        {5, 1}, {6, 2}, {7, 17}, {8, 0}, {9, 12},
        {10,14}, {11,10}, {12,4}, {13,18}, {14,7},
        {15,16}, {16,19}, {17,15}, {18,9}, {19,8}
    };
}

LEDController::~LEDController() {
    // Дополнительная очистка, если необходимо
}

void LEDController::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
    QByteArray bytesToSend;
    bytesToSend.append(0x01);            // Команда: Включить канал
    bytesToSend.append(channelNumber);   // Номер канала
    bytesToSend.append(static_cast<char>((pwmValue >> 8) & 0xFF)); // Старший байт PWM
    bytesToSend.append(static_cast<char>(pwmValue & 0xFF));        // Младший байт PWM

    if (serialPortManager->isConnected()) {
        serialPortManager->sendSerialData(bytesToSend);
        spdlog::info("Отправлена команда включения канала {} с PWM={}", channelNumber, pwmValue);
    } else {
        spdlog::warn("Попытка отправить данные через неоткрытый последовательный порт.");
        //QMessageBox::warning(nullptr, "Предупреждение", "Последовательный порт не открыт.");
    }
}

void LEDController::enableChannel(int userChannel, int brightness) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = static_cast<uint16_t>(brightness);
        sendPwmValueToChannel(realChannel, pwmValue);
        emit channelEnabled(userChannel);
    } else {
        spdlog::warn("Некорректный номер пользовательского канала: {}", userChannel);
        //QMessageBox::warning(nullptr, "Предупреждение", "Неверный номер пользовательского канала.");
    }
}

void LEDController::disableChannel(int userChannel) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = 0; // Выключение канала
        sendPwmValueToChannel(realChannel, pwmValue);
        emit channelDisabled(userChannel);
    } else {
        spdlog::warn("Некорректный номер пользовательского канала: {}", userChannel);
        //QMessageBox::warning(nullptr, "Предупреждение", "Неверный номер пользовательского канала.");
    }
}

void LEDController::setBrightness(int brightness) {
    // Пример: Установка яркости для всех каналов
    for(auto it = channelMapping.begin(); it != channelMapping.end(); ++it) {
        enableChannel(it.key(), brightness);
    }
    spdlog::info("Установлена яркость всех каналов на {}", brightness);
}



void LEDController::enableRaw(uint8_t realChannel, int brightness)
{
    if (brightness < 0)   brightness = 0;
    if (brightness > 4095) brightness = 4095;
    sendPwmValueToChannel(realChannel, static_cast<uint16_t>(brightness));
    emit channelEnabled(static_cast<int>(realChannel));
}

void LEDController::disableRaw(uint8_t realChannel)
{
    sendPwmValueToChannel(realChannel, 0);
    emit channelDisabled(static_cast<int>(realChannel));
}

