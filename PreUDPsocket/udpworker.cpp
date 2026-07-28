 #include "udpworker.h"

UDPworker::UDPworker(QObject *parent) : QObject(parent)
{



}


/*!
 * @brief Метод инициализирует UDP сервер
 */
void UDPworker::InitSocket()
{

    serviceUdpSocket = new QUdpSocket(this);
    /*
     * Соединяем присваиваем адрес и порт серверу и соединяем функцию
     * обраотчик принятых пакетов с сокетом
     */
    serviceUdpSocket->bind(QHostAddress::LocalHost, BIND_PORT);

    connect(serviceUdpSocket, &QUdpSocket::readyRead, this, &UDPworker::readPendingDatagrams);

    textUdpSocket = new QUdpSocket(this);
    textUdpSocket->bind(QHostAddress::LocalHost, TEXT_PORT);
    connect(textUdpSocket, &QUdpSocket::readyRead, this, &UDPworker::readTextDatagrams);

}

/*!
 * @brief Метод осуществляет обработку принятой датаграммы
 */
void UDPworker::ReadDatagram(QNetworkDatagram datagram)
{

    QByteArray data;
    data = datagram.data();


    QDataStream inStr(&data, QIODevice::ReadOnly);
    QDateTime dateTime;
    inStr >> dateTime;

    emit sig_sendTimeToGUI(dateTime);
}
/*!
 * @brief Метод осуществляет опередачу датаграммы
 */
void UDPworker::SendDatagram(QByteArray data)
{
    /*
     *  Отправляем данные на localhost и задефайненный порт
     */
    serviceUdpSocket->writeDatagram(data, QHostAddress::LocalHost, BIND_PORT);
}

/*!
 * @brief Метод осуществляет чтение датаграм из сокета
 */
void UDPworker::readPendingDatagrams( void )
{
    /*
     *  Производим чтение принятых датаграмм
     */
    while(serviceUdpSocket->hasPendingDatagrams()){
            QNetworkDatagram datagram = serviceUdpSocket->receiveDatagram();
            ReadDatagram(datagram);
    }

}

void UDPworker::readTextDatagrams( void )
{
    while(textUdpSocket->hasPendingDatagrams()){
        QNetworkDatagram datagram = textUdpSocket->receiveDatagram();
        QString senderAddress = datagram.senderAddress().toString();
        int dataSize = datagram.data().size();
        emit sig_sendTextToGUI(senderAddress, dataSize);
    }
}

void UDPworker::SendTextDatagram(QString text)
{
    QByteArray data = text.toUtf8();
    textUdpSocket->writeDatagram(data, QHostAddress::LocalHost, TEXT_PORT);
}