#ifndef ARDUINOIN_H
#define ARDUINOIN_H

#include <QObject>
#include <QSerialPort>

class Arduinoin : public QObject
{
    Q_OBJECT

public:
    explicit Arduinoin(QObject *parent = nullptr);
    bool openArduino(QString portName = "COM3");
    void closeArduino();

signals:
    void signalDetecte();   // Arduino a envoyé "1"
    void signalLibre();     // Arduino a envoyé "0"

private slots:
    void lireDonnees();

private:
    QSerialPort *serial;
};

#endif // ARDUINOIN_H
