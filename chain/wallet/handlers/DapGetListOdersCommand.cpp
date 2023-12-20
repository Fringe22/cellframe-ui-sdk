#include "DapGetListOdersCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListOrdersCommand::DapGetListOrdersCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListOrdersCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    qDebug() << "DapGetListOrdersCommand::respondToClient";
    QJsonObject objOrders;

    QStringList listNetworks = cmdList->getListNetworks();

    for(const QString &net : listNetworks)
    {
        QString result = cmdList->getListOrders(net);
        QJsonArray arrOrders;
        QStringList resultSplit = result.split("== Order");

        if(resultSplit.length() < 2)
            continue;

        resultSplit.removeAt(0);

        for(const QString &data : qAsConst(resultSplit))
        {
            QStringList dataList = data.split("\n");

            QJsonObject obj;
            obj.insert("hash",dataList[0].remove(" ==").simplified());
            dataList.removeAt(0);

            for(const QString str : qAsConst(dataList))
            {
                str.remove("\r");
                str.remove(" ");
                if(str.isEmpty())
                    continue;

                if(str.contains("node_addr"))
                {
                    str.remove("node_addr:");
                    obj.insert("node_addr",str);
                }
                else
                {
                    QStringList data = str.split(":");

                    if(data[0] == "srv_uid")
                        data[1] = data[1] == uids.vpn   ? "VPN"   :
                                  data[1] == uids.stake ? "Stake" : "Other";

                    obj.insert(data[0],data[1]);
                }
            }
            arrOrders.append(obj);
        }
        objOrders.insert(net, arrOrders);
    }

    QJsonDocument docResult;
    docResult.setObject(objOrders);

    return docResult.toJson();
}
