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
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();
    QJsonObject resultObj;

    QVariant v_result = cmdList->walletActivateOrDeactivate(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return resultObj;
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return resultObj;
    }

    // string
    QString result = objResult["result"].toString();
    if(result.contains("deactivated")){
        resultObj.insert("success",QJsonValue(true));
        resultObj.insert("message",QJsonValue("Wallet deactivated"));
        resultObj.insert("cmd",QJsonValue(params[1]));
    }
    else if(result.contains("activated")){
        resultObj.insert("success",QJsonValue(true));
        resultObj.insert("message",QJsonValue("Wallet activated"));
        resultObj.insert("cmd",QJsonValue(params[1]));
    }
    else if(result.contains("Invalid"))
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue("Invalid password"));
        resultObj.insert("cmd",QJsonValue(params[1]));
    }
    else if(result.contains("not found"))
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue("Wallet not found"));
        resultObj.insert("cmd",QJsonValue(params[1]));
    }
    else
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue(result));
        resultObj.insert("cmd",QJsonValue(params[1]));
    }
    return resultObj;
}
