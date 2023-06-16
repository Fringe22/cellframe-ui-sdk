#include "DapAbstractCommand.h"
#ifdef Q_OS_ANDROID

#include <QtAndroid>
#include <QAndroidJniObject>
#include <QAndroidJniEnvironment>

#endif
/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapAbstractCommand::DapAbstractCommand(const QString &asServiceName, QObject *parent, const QString &asCliPath)
    : DapCommand(asServiceName, parent), m_parent(parent), m_sCliPath(asCliPath)
{
}

/// Send a notification to the client. At the same time, you should not expect a response from the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::notifyToClient(const QVariant &args)
{
//    QJsonDocument doc = QJsonDocument::fromVariant(args);

    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromService"), QJsonArray::fromVariantList(args.toList()));
    server->notifyConnectedClients(request);
}

/// Process the notification from the service on the client side.
/// @details Performed on the client side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::notifedFromService(const QVariant &args)
{
    Q_UNUSED(args)

    emit clientNotifed(QVariant());
}

/// Send request to client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::requestToClient(const QVariant &args)
{
    QJsonDocument doc = QJsonDocument::fromVariant(args);

    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createRequest(QString("%1.%2").arg(this->getName()).arg("respondToService"), doc.toJson());
    DapRpcServiceReply * reply = server->notifyConnectedClients(request);
    connect(reply, SIGNAL(finished()), this, SLOT(replyFromClient()));
}

/// Send a response to the service.
/// @details Performed on the client side.
/// @param arg1...arg10 Parameters.
/// @return Reply to service.
QVariant DapAbstractCommand::respondToService(const QVariant &args)
{
    Q_UNUSED(args)

    return QVariant();
}

/// Reply from client.
/// @details Performed on the service side.
/// @return Client reply.
QVariant DapAbstractCommand::replyFromClient()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    emit clientResponded(reply->response().toJsonValue().toVariant());
    return QVariant();
}

/// Send a notification to the service. At the same time, you should not expect a response from the service.
/// @details Performed on the client side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::notifyToService(const QVariant &args)
{
    QJsonDocument doc = QJsonDocument::fromVariant(args);

    DapRpcSocket * socket = dynamic_cast<DapRpcSocket *>(m_parent);

    Q_ASSERT(socket);

    DapRpcMessage notify = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromClient"), doc.toJson());
    socket->notify(notify);
}

/// Process the notification from the client on the service side.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::notifedFromClient(const QVariant &args)
{
    Q_UNUSED(args);

    emit serviceNotifed(QVariant());
}


Q_DECLARE_METATYPE(QVariantMap);

/// Send request to service.
/// @details Performed on the client side.
/// @param arg1...arg10 Parameters.
void DapAbstractCommand::requestToService(const QVariant &args)
{
    DapRpcServiceReply *reply = dynamic_cast<DapRpcSocket *>(m_parent)->invokeRemoteMethod(
                                            QString("%1.%2").arg(this->getName()).arg("respondToClient"), args);

    //qDebug() << "DapAbstractCommand::requestToService" << reply;
    connect(reply, SIGNAL(finished()), this, SLOT(replyFromService()));

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapAbstractCommand::respondToClient(const QVariant &args)
{
    Q_UNUSED(args)

    return QVariant();
}

/// Reply from service.
/// @details Performed on the service side.
/// @return Service reply.
QVariant DapAbstractCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());

//    qDebug() << "DapAbstractCommand::replyFromService(), reply" << reply
//             << "reply->response().toJsonValue():" << reply->response().toJsonValue();

    emit serviceResponded(reply->response().toJsonValue().toVariant());

    //тут не должно быть возвращаемого значения получаемого через sender()
    return reply->response().toJsonValue().toVariant();
}


QString DapAbstractCommand::requestToNode(QString cmd){

    #ifdef Q_OS_ANDROID
        
        QAndroidJniObject cmd_jni = QAndroidJniObject::fromString(cmd);
        jstring myJString = cmd_jni.object<jstring>();

        QAndroidJniObject nodeJniObj("com/CellframeWallet/Node");
        if (!nodeJniObj.isValid())
        {
            qWarning()<<QString("nodeJni not valid!");
            return QString();
        }

        QString res=  nodeJniObj.callObjectMethod("cliCommand", 
                                                "(Landroid/content/Context;Ljava/lang/String;)Ljava/lang/String;",
                                                QtAndroid::androidContext().object(), myJString).toString();
        QAndroidJniEnvironment env;
        if (env->ExceptionCheck())
        {
        // Handle exception here.
            qDebug("*** JNI exception ***");
            env->ExceptionDescribe();
            env->ExceptionClear();
            return QString();
        }
        else
        {
            return res;
        }

    #else
        QProcess process;
        process.start(cmd);

        if(process.waitForFinished(10000))
            return QString::fromLatin1(process.readAll());
        else{
            qWarning()<<QString("Timeout request: %1").arg(cmd);
            return QString();
        }
    #endif
}
