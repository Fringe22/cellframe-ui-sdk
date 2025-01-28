#include "DapWalletActivateOrDeactivateCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapWalletActivateOrDeactivateCommand::DapWalletActivateOrDeactivateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapWalletActivateOrDeactivateCommand::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";

    QVariantMap map = args.toMap();
    QString mode    = map.value(Dap::CommandParamKeys::NODE_MODE_KEY).toString();
    QString target  = map.value(Dap::CommandParamKeys::COMMAND_KEY).toString();
    QString name    = map.value(Dap::KeysParam::WALLET_NAME).toString();
    QString path    = map.value(Dap::KeysParam::WALLET_PATH).toString();
    QString pass    = map.value(Dap::JsonKeys::PASSWORD).toString();
    QString ttl     = map.value(Dap::JsonKeys::TTL).toString();

    QJsonObject resultObj;
    QVariant v_result;

    if(mode == Dap::NodeMode::LOCAL_MODE)
        v_result = cmdList->walletActivateOrDeactivate(QStringList()<<name << target << pass << ttl);
    else
        v_result = DapWalletInterface::activateOrDeactivateWallet(name, path, target, ttl, pass);

    if(v_result.type() == QMetaType::QJsonDocument)
    {
        // if json
        qWarning() << "NEED JSON PARSING";
        //TODO
    }
    else
    {
        // if string
        QString result = v_result.toString();
        if(result.contains("deactivated")){
            resultObj.insert("success",QJsonValue(true));
            resultObj.insert("message",QJsonValue("Wallet deactivated"));
        }
        else if(result.contains("activated")){
            resultObj.insert("success",QJsonValue(true));
            resultObj.insert("message",QJsonValue("Wallet activated"));
        }
        else if(result.contains("Invalid"))
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue("Invalid password"));
        }
        else if(result.contains("not found"))
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue("Wallet not found"));
        }
        else
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue(result));
        }
        resultObj.insert("cmd",QJsonValue(map.value(Dap::CommandParamKeys::COMMAND_KEY).toString()));
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}

void DapWalletActivateOrDeactivateCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}
