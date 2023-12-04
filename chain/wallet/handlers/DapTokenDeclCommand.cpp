#include "DapTokenDeclCommand.h"

const QString DapTokenDeclCommand::SUCCESS = "success";
const QString DapTokenDeclCommand::MESSAGE = "message";

DapTokenDeclCommand::DapTokenDeclCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapTokenDeclCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QVariant v_result = cmdList->tokenDecl(args);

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
    if(result.contains("is placed in datum pool"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Placed to mempool"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }

    return resultObj;
}
