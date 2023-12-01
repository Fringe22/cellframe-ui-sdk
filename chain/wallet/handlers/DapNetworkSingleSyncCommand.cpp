#include "DapNetworkSingleSyncCommand.h"

#include <QRegularExpression>

const QString DapNetworkSingleSyncCommand::NETWORK_NAME = "networkName";
const QString DapNetworkSingleSyncCommand::SUCCESS = "success";
const QString DapNetworkSingleSyncCommand::STATE = "state";

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapNetworkSingleSyncCommand::DapNetworkSingleSyncCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNetworkSingleSyncCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();
    QString network = params.first();

    QVariant v_result = cmdList->networkSingleSync(network);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull())         return QJsonObject{
            {NETWORK_NAME, network},
            {SUCCESS     , false}
        };
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return QJsonObject{
            {NETWORK_NAME, network},
            {SUCCESS     , false}
        };
    }

    // string
    QString result = objResult["result"].toString();
    QRegularExpression rx(R"(^SYNC_ALL state requested to state machine\. Current state: (\S+))");
    QRegularExpressionMatch match = rx.match(result);

    if (!match.hasMatch()) {
        qDebug() << "can't parse it: " << result;
        return QJsonObject{
            {NETWORK_NAME, network},
            {SUCCESS     , false}
        };
    }

    return QJsonObject{
        {NETWORK_NAME, network},
        {SUCCESS     , true},
        {STATE       , match.captured(1)},
    };
}
