
#include "NotificationChannelLocalSocketImpl.h"
#include <QDebug>
#include <QThread>
#include <QTimer>
namespace cellframe_node {
namespace notify {

NotificationChannelLocalSocketImpl::NotificationChannelLocalSocketImpl(const std::string &addr):QObject(nullptr),
                                                                                                CellframeNotificationChannel()
{
    qDebug() << "CellframeNode Notify Channel LOCALSOCKET CTOR - "<< QString::fromStdString(addr);

    m_addr = addr;
    m_socket = new QLocalSocket();

    connect(m_socket, &QLocalSocket::stateChanged,
            this, &NotificationChannelLocalSocketImpl::socketStateChanged);


    connect(m_socket, &QLocalSocket::readyRead,
            this, &NotificationChannelLocalSocketImpl::socketReadyRead);

    m_socket->connectToServer(QString::fromStdString(m_addr));
}

void NotificationChannelLocalSocketImpl::socketReadyRead()
{
    std::string data = QString(m_socket->readAll()).toStdString();
    notifyAllCallbacks(data);
}

void NotificationChannelLocalSocketImpl::socketStateChanged(QLocalSocket::LocalSocketState  socketState)
{
    qDebug() << "=== Local Socket state changed "<<socketState;
    if (socketState == QLocalSocket::UnconnectedState)
    {
         QTimer::singleShot(1000, [this](){
                qDebug() << "=== Try reconnect "<<QString::fromStdString(m_addr); 
                m_socket->connectToServer(QString::fromStdString(m_addr))  ; 
        });
    }
    notifyStatusCallbacks(status());
}

CellframeNotificationChannel::E_NOTIFY_STATUS NotificationChannelLocalSocketImpl::status()
{
    if (m_socket->state() == QLocalSocket::ConnectedState) return CONNECTED;
    return DISCONNECTED;
}


} //notfy
} //cellframe_node

