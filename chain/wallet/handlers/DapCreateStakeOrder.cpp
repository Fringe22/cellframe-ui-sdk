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

    QJsonObject resultObj;
    QVariant v_res = cmdList->createStakeOrder(args);

    // if json :
    if(v_res.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return resultObj;
    }

    // if string :
    QString result = v_res.toString();
    if(result.contains("Successfully created order"))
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
