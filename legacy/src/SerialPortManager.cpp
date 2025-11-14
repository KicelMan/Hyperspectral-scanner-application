// SerialPortManager.cpp
#include "SerialPortManager.h"
#include <QMessageBox>
#include <spdlog/spdlog.h>

SerialPortManager::SerialPortManager(QObject* parent) : QObject(parent), serialPort(new QSerialPort(this)) {}

SerialPortManager::~SerialPortManager() {
    if (serialPort->isOpen()) {
        serialPort->close();
    }
}

void SerialPortManager::populateSerialPortList() {
    QStringList portNames;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        portNames << info.portName();
        spdlog::info("Available port: {}", info.portName().toStdString());
    }
    emit serialPortsUpdated(portNames); // Отправляем сигнал с обновленным списком
}

bool SerialPortManager::connectSerialPort(const QString& portName) {
    serialPort->setPortName(portName);
    serialPort->setBaudRate(QSerialPort::Baud115200);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);

    if (serialPort->open(QIODevice::ReadWrite)) {
        emit portConnected();
        spdlog::info("Connected to port: {}", portName.toStdString());
        return true;
    } else {
        spdlog::error("Failed to open port: {}", portName.toStdString());
        return false;
    }
}

void SerialPortManager::disconnectSerialPort() {
    if (serialPort->isOpen()) {
        serialPort->close();
        emit portDisconnected();
        spdlog::info("Port disconnected.");
    }
}

bool SerialPortManager::isConnected() const {
    return serialPort->isOpen();
}

void SerialPortManager::sendSerialData(const QByteArray& data) {
    if (serialPort->isOpen()) {
        serialPort->write(data);
        serialPort->flush();
        // spdlog::info("Data sent: {}", data.toStdString());
        QString hex = data.toHex(' ').toUpper();
        spdlog::info("Data sent ({} bytes): {}", data.size(), hex.toStdString());           
    }
}

