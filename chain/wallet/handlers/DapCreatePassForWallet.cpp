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
    QString error_str = "Error, password is not created";
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();
    if(params.first().isEmpty())
    {
        return error_str;
    }

    QVariant v_result = cmdList->createPassForWallet(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return error_str;
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return error_str;
    }

    // string
    QString result = objResult["result"].toString();
    if(result.contains(SUCCESSFULL_MESSAGE))
    {
        return QString("Success");
    }

    return error_str;
}
