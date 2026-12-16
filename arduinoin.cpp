#include "arduinoin.h"
#include <QDebug>

Arduinoin::Arduinoin(QObject *parent)
    : QObject(parent)
{
    serial = new QSerialPort(this);
}

bool Arduinoin::openArduino(QString portName)
{
    serial->setPortName(portName);
    serial->setBaudRate(QSerialPort::Baud9600);

    if (!serial->open(QIODevice::ReadOnly)) {
        qDebug() << "Erreur d'ouverture du port" << portName;
        return false;
    }

    connect(serial, &QSerialPort::readyRead,
            this, &Arduinoin::lireDonnees);

    qDebug() << "Arduino connecté sur" << portName;
    return true;
}

void Arduinoin::closeArduino()
{
    if (serial->isOpen())
        serial->close();
}

void Arduinoin::lireDonnees()
{
    QByteArray data = serial->readAll();
    QString msg = QString::fromUtf8(data).trimmed();

    if (msg == "1") {
        emit signalDetecte();
    }
    else if (msg == "0") {
        emit signalLibre();
    }
}
