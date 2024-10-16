#include "NotificationChannelTcpSocketImpl.h"
#include <QDebug>
#include <QTimer>

namespace cellframe_node {
namespace notify {


NotificationChannelTcpSocketImpl::NotificationChannelTcpSocketImpl(const std::string &addr,int port):QObject(nullptr),
                                                                        CellframeNotificationChannel()
{
    qDebug() << "CellframeNode Notify Channel TCP CTOR - open channel "<< QString::fromStdString(addr) <<":"<< port;

    m_addr = addr;
    m_port = port;
    m_socket = new QTcpSocket();
    
    connect(m_socket, &QTcpSocket::stateChanged,
            this, &NotificationChannelTcpSocketImpl::socketStateChanged);


    connect(m_socket, &QTcpSocket::readyRead,
            this, &NotificationChannelTcpSocketImpl::socketReadyRead);

    m_socket->connectToHost(QString::fromStdString(m_addr), m_port);
}


void NotificationChannelTcpSocketImpl::socketReadyRead()
{
    std::string data = QString(m_socket->readAll()).toStdString();
    notifyAllCallbacks(data);
}

void NotificationChannelTcpSocketImpl::socketStateChanged(QAbstractSocket::SocketState socketState)
{
    if (socketState == QTcpSocket::UnconnectedState) 
    {
        QTimer::singleShot(1000, [this](){
                qDebug() << "=== Try reconnect "<<QString::fromStdString(m_addr); 
                m_socket->connectToHost(QString::fromStdString(m_addr), m_port);
        });
    }

    notifyStatusCallbacks(status());
}

CellframeNotificationChannel::E_NOTIFY_STATUS NotificationChannelTcpSocketImpl::NotificationChannelTcpSocketImpl::status()
{
    if (m_socket->state() == QTcpSocket::ConnectedState) return CONNECTED;
    return DISCONNECTED;
}


} //namespace notify
} //namespace cellframe-node
