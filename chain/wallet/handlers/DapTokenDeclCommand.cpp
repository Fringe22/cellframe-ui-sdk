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
    qDebug() << "DapTokenDeclCommand::respondToClient";

    QJsonObject resultObj;

    QVariant v_result = cmdList->tokenDecl(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return resultObj;
    }

    // if string :
    QString result = v_result.toString();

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
