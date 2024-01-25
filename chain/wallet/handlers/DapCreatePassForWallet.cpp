#include "DapCreatePassForWallet.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    if(params.first().isEmpty())
    {
        QJsonObject resultObj{{RESULT_KEY, QString("Error, password is not created")}};
        return resultObj;
    }

    QVariant v_res = cmdList->createPassForWallet(args);

    if(v_res.type() == QMetaType::QJsonDocument) {
        // if json
        qWarning() << "NEED JSON PARSING";
        return QJsonObject({{RESULT_KEY, QString("Success")}});
    }
    else
    {
        // if string
        QString result = v_res.toString();
        if(result.contains(SUCCESSFULL_MESSAGE))
        {
            return QJsonObject({{RESULT_KEY, QString("Success")}});
        }
    }

    QJsonObject resultObj{{RESULT_KEY, QString("Error, password is not created")}};
    return resultObj;
}

void DapCreatePassForWallet::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonObject replyObj = replyVariant.toJsonObject();
    QString resultStr = replyObj[RESULT_KEY].toString();

    emit serviceResponded(resultStr);
}
