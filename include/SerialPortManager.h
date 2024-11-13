//SerialPortManager.h
#ifndef SERIALPORTMANAGER_H
#define SERIALPORTMANAGER_H

#include <QSerialPort>
#include <QSerialPortInfo>
#include <QObject>

class SerialPortManager: public QObject {
    Q_OBJECT
public:
    explicit SerialPortManager(QObject* parent = nullptr);
    ~SerialPortManager();
    void populateSerialPortList();
    bool connectSerialPort(const QString& portName);
    void disconnectSerialPort();
    bool isConnected() const;
    void sendSerialData(const QByteArray& data);

signals:
    void portConnected();
    void portDisconnected();
    void serialPortsUpdated( QStringList& ports);


private:
    QSerialPort* serialPort;
};

#endif // SERIALPORTMANAGER_H

