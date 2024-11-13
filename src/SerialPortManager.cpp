// SerialPortManager.cpp
#include "SerialPortManager.h"
#include <QMessageBox>
#include <QDebug>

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
        qDebug() << "Available port:" << info.portName();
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
        return true;
    } else {
        qDebug() << "Failed to open port" << portName;
        return false;
    }
}

void SerialPortManager::disconnectSerialPort() {
    if (serialPort->isOpen()) {
        serialPort->close();
        emit portDisconnected();
    }
}

bool SerialPortManager::isConnected() const {
    return serialPort->isOpen();
}

void SerialPortManager::sendSerialData(const QByteArray& data) {
    if (serialPort->isOpen()) {
        serialPort->write(data);
        serialPort->flush();
    }
}
