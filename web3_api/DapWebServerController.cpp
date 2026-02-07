#include "DapWebServerController.h"

static quint64 port = 8045;

DapWebServerController::DapWebServerController(QTcpServer *parent)
    : QTcpServer{parent}
{
    s_timer_restart = new QTimer(this);
    connect(s_timer_restart, &QTimer::timeout,
            this, &DapWebServerController::startServer,
            Qt::QueuedConnection);

    startServer();
}

DapWebServerController::~DapWebServerController()
{
    this->close();
}

void DapWebServerController::startServer()
{
    if( !listen(QHostAddress::Any, port) )
    {
        s_timer_restart->stop();
        s_timer_restart->start(5000);

        qWarning()<<"Unable start Web3 API server" << errorString();
        emit web3ServerStartError(errorString());
    }
    else{
        s_timer_restart->stop();
        connect(this, &QTcpServer::newConnection,
                this, &DapWebServerController::onNewConnection,
                Qt::QueuedConnection);

        serverStatus = true;
        qInfo()<<"Web3 API server is started";
    }
}

void DapWebServerController::onNewConnection()
{
    qDebug()<<"New connection...";
    QTcpSocket * _socket = nextPendingConnection();

    if(_socket->state() != QAbstractSocket::ConnectedState)
        return;

    s_tcpSocketList[_socket->socketDescriptor()] = _socket;

    connect(_socket, &QTcpSocket::readyRead,
          this, &DapWebServerController::onReadyRead,
          Qt::QueuedConnection);
}

void DapWebServerController::onReadyRead()
{
    QTcpSocket* _socket = dynamic_cast<QTcpSocket*>(sender());
    if ( _socket == nullptr ||
         _socket->state() != QAbstractSocket::ConnectedState) { return; }

//    qDebug()<<_socket->state();

    int idUser = _socket->socketDescriptor();

    QByteArray rawData = s_tcpSocketList[idUser]->readAll();
    
    // Pass raw HTTP request as-is - URL decoding should be done by the parser
    // on query string only, not on the entire HTTP request (headers, etc.)
    QString request = QString::fromUtf8(rawData);

    if(    request.contains("OPTIONS")
        || request.contains("Access-Control-Request-Method")
        || request.contains("Access-Control-Request-Private-Network"))
    {
        qDebug()<<"Preflight web request";

        QTextStream answer(s_tcpSocketList[idUser]);
        answer.setAutoDetectUnicode(true);
        answer
          <<"HTTP/1.1 204 No Content\r\n"
          <<"Connection: keep-alive\r\n"
          <<"Access-Control-Allow-Origin: *\r\n"
          <<"Access-Control-Allow-Methods: POST, GET, OPTIONS, DELETE\r\n"
          <<"Access-Control-Allow-Headers: Content-Type, Authorization, X-Signature\r\n"
          <<"Access-Control-Allow-Private-Network: true\r\n"
          <<"Access-Control-Max-Age: 86400\r\n"
          <<"\r\n";
        s_tcpSocketList[idUser]->flush();
        s_tcpSocketList[idUser]->close();
        s_tcpSocketList.remove(s_tcpSocketList[idUser]->socketDescriptor());
        return;
    }

    emit rcvClientRequest(request, idUser);
}

void DapWebServerController::sendResponce(QByteArray resp, int clientIndex)
{
    QTcpSocket *_socket = s_tcpSocketList[clientIndex];
    if(_socket)
    {
        QTextStream answer(_socket);
        answer.setAutoDetectUnicode(true);
        answer
          <<"HTTP/1.1 200 OK\r\n"
          <<"Content-Type: application/json; charset=\"UTF-8\"\r\n"
          <<"Access-Control-Allow-Origin: *\r\n"
          <<"Access-Control-Allow-Private-Network: true\r\n"
          <<"\r\n"
          <<resp;
        _socket->flush();
        _socket->close();
        s_tcpSocketList.remove(_socket->socketDescriptor());
    }
    else
    {
        qWarning() << "Socket not found for client index:" << clientIndex;
    }

}

void DapWebServerController::ignoreIt(int clientIndex)
{
    QTcpSocket *_socket = s_tcpSocketList[clientIndex];
    s_tcpSocketList.remove(_socket->socketDescriptor());
    _socket->abort();
}

bool DapWebServerController::isLoopback(int clientIndex)
{
    QHostAddress addr = s_tcpSocketList[clientIndex]->peerAddress();
    bool loopback = false;
    if(addr.isLoopback() || addr.isLinkLocal()) loopback = true;
    return loopback;
}
