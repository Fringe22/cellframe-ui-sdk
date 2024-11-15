#include "DapCreateStakeOrder.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapCreateStakeOrder::DapCreateStakeOrder(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapCreateStakeOrder::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();
    QJsonObject resultObj;

    int index_from = params.indexOf("from");
    if(index_from >= 0 && params.size() > index_from + 1)
    {
        resultObj.insert("from", params[index_from + 1]);
    }

    QVariant v_res = cmdList->createStakeOrder(args);
    QString result = v_res.toString();
    qDebug() << "[DapCreateStakeOrder] result: " << result;
    if(result.contains("Successfully"))
    {
        resultObj.insert("success",QJsonValue(true));
        resultObj.insert("message",QJsonValue("Stake order successfully created"));
    }
    else
    {
        resultObj.insert("success",QJsonValue(false));
        resultObj.insert("message",QJsonValue(result));
    }
    return resultObj;
}
