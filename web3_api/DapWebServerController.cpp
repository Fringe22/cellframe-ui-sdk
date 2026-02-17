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
    if(!listen(QHostAddress::Any, port))
    {
        s_timer_restart->stop();
        s_timer_restart->start(5000);

        qWarning() << "[WebServer] Unable start Web3 API server" << errorString();
        emit web3ServerStartError(errorString());
    }
    else
    {
        s_timer_restart->stop();
        connect(this, &QTcpServer::newConnection,
                this, &DapWebServerController::onNewConnection,
                Qt::QueuedConnection);

        serverStatus = true;
        qInfo() << "[WebServer] Web3 API server is started on port" << port;
    }
}

void DapWebServerController::onNewConnection()
{
    while(hasPendingConnections())
    {
        QTcpSocket *_socket = nextPendingConnection();
        if(!_socket)
        {
            continue;
        }

        if(_socket->state() != QAbstractSocket::ConnectedState)
        {
            _socket->deleteLater();
            continue;
        }

        int socketId = static_cast<int>(_socket->socketDescriptor());
        s_tcpSocketList[socketId] = _socket;

        connect(_socket, &QTcpSocket::readyRead,
                this, &DapWebServerController::onReadyRead,
                Qt::QueuedConnection);

        connect(_socket, &QTcpSocket::disconnected,
                this, [this, socketId, _socket]()
        {
            if(s_tcpSocketList.value(socketId) == _socket)
            {
                s_tcpSocketList.remove(socketId);
                _socket->deleteLater();
            }
        }, Qt::QueuedConnection);

        if(_socket->bytesAvailable() > 0)
        {
            processSocketData(_socket);
        }
    }
}

void DapWebServerController::onReadyRead()
{
    QTcpSocket *_socket = qobject_cast<QTcpSocket*>(sender());
    processSocketData(_socket);
}

void DapWebServerController::processSocketData(QTcpSocket *_socket)
{
    if(!_socket || _socket->state() != QAbstractSocket::ConnectedState)
    {
        return;
    }

    int idUser = static_cast<int>(_socket->socketDescriptor());
    if(!s_tcpSocketList.contains(idUser))
    {
        return;
    }

    QByteArray rawData = _socket->readAll();
    if(rawData.isEmpty())
    {
        return;
    }

    QString request = QString::fromUtf8(rawData);

    if(request.contains("OPTIONS")
        || request.contains("Access-Control-Request-Method")
        || request.contains("Access-Control-Request-Private-Network"))
    {
        QTextStream answer(_socket);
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
        answer.flush();
        _socket->flush();
        s_tcpSocketList.remove(idUser);
        _socket->close();
        return;
    }

    emit rcvClientRequest(request, idUser);
}

void DapWebServerController::sendResponce(QByteArray resp, int clientIndex)
{
    QTcpSocket *_socket = s_tcpSocketList.take(clientIndex);
    if(!_socket)
    {
        return;
    }

    if(_socket->state() != QAbstractSocket::ConnectedState)
    {
        return;
    }

    QTextStream answer(_socket);
    answer.setAutoDetectUnicode(true);
    answer
      <<"HTTP/1.1 200 OK\r\n"
      <<"Content-Type: application/json; charset=\"UTF-8\"\r\n"
      <<"Access-Control-Allow-Origin: *\r\n"
      <<"Access-Control-Allow-Private-Network: true\r\n"
      <<"\r\n"
      <<resp;
    answer.flush();
    _socket->flush();
    _socket->close();
}

void DapWebServerController::ignoreIt(int clientIndex)
{
    QTcpSocket *_socket = s_tcpSocketList.take(clientIndex);
    if(_socket)
    {
        _socket->abort();
        _socket->deleteLater();
    }
}

bool DapWebServerController::isLoopback(int clientIndex)
{
    if(!s_tcpSocketList.contains(clientIndex))
    {
        return false;
    }
    QHostAddress addr = s_tcpSocketList[clientIndex]->peerAddress();
    return addr.isLoopback() || addr.isLinkLocal();
}
