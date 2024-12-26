#include "DapGetListWalletsCommand.h"
#include "ParseCommand.h"

DapGetListWalletsCommand::DapGetListWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QStringList argsList = args.toStringList();
    QMap<QString, QString> walletMap;
    if(argsList.contains("saveData"))
    {
        walletMap = getListWallets();
    }
    else
    {
        qDebug() << "[DapGetListWalletsCommand][respondToClient] new wallet list";
        auto respondVar = cmdList->getRequestListWallets();
        auto respond = cmdList->getJsonResult(respondVar,"[DapGetListWalletsCommand][respondToClient] wallet list");
        QString errorMsg = cmdList->getError(respond.error);
        if(!errorMsg.isEmpty())
        {
            qWarning() << "[DapGetListWalletsCommand][respondToClient] Get wallet list. Error:" << errorMsg;
        }
        walletMap = ParseCommand::parseWalletList(respond.result[0].toArray());
    }
    QJsonDocument walletsDoc;
    QJsonArray walletsArray = getJson(walletMap);

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

QJsonArray DapGetListWalletsCommand::getJson(const QMap<QString,QString>& list)
{
    QJsonArray result;

    for(const auto &key: list.keys())
    {
        QJsonObject walletObj;
        walletObj.insert("name", key);
        walletObj.insert("status", list[key]);
        result.append(walletObj);
    }
    return result;
}

void DapGetListWalletsCommand::notifedFromService(const QVariant &rcvData)
{
    emit clientNotifed(rcvData);
}

void DapGetListWalletsCommand::notifyToClient(const QVariant &rcvData)
{
    const QMap<QString,QString>& list = rcvData.value<QMap<QString, QString>>();
    QJsonDocument walletsDoc;
    QJsonArray walletsArray = getJson(list);

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    walletsDoc.setObject(resultObject);
    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);

    Q_ASSERT(server);

    DapRpcMessage request = DapRpcMessage::createNotification(QString("%1.%2").arg(this->getName()).arg("notifedFromService"), walletsDoc.toJson());
    server->notifyConnectedClients(request);
}
