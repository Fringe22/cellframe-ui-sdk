#include "DapGetListOrdersCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListOrdersCommand::DapGetListOrdersCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    m_isNeedListNetworks = true;
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListOrdersCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();
    QJsonObject objOrders;
    QString errMsg;

    bool isWeb3 = params.contains(WEB3_KEY);
    QStringList listNetworks;

    if(isWeb3)
    {
        listNetworks.append(params[1]);  // net
    }
    else
    {
        listNetworks = getListNetworks();
    }

    for(const QString &net : listNetworks)
    {
        QString result;
        QJsonArray arrOrders;

        if(isWeb3)
        {
            result = cmdList->getListOrders(args, errMsg).toString();
        }
        else
        {
            result = cmdList->getListOrders(QStringList({"net", net}), errMsg).toString();
        }

        if(!errMsg.isEmpty()) break;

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

            for(QString str : qAsConst(dataList))
            {
                str.remove("\r");

                if(!isWeb3)
                {
                    if(str.contains("created:"))
                    {
                        QString date_str = str.remove("created:").simplified();
                        auto memTime = REGULAR_MEMPOOL_TIME.match(date_str);

                        if(!memTime.hasMatch())
                        {
                            qWarning() << "The time output from the node has been changed.";
                            obj.insert("created", date_str);
                            continue;
                        }

                        int month = 0;
                        for(int index = 0; index < MONTH_LIST.count();index++)
                        {
                            if(memTime.captured(2) == MONTH_LIST.at(index))
                            {
                                month = index+1;
                                break;
                            }
                        }

                        auto memTimeList = memTime.capturedTexts();
                        QDate date(memTimeList[3].toInt() + 2000 ,month, memTimeList[1].toInt());
                        QTime time = QTime::fromString(memTime.captured(4));

                        QDateTime resultTime = QDateTime(date, time);


                        date_str = resultTime.toString("yyyy-MM-dd hh:mm:ss");

                        obj.insert("created", date_str);

                        continue;
                    };
                };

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

                    QStringList data;

                    data = str.split(":");

                    if(!isWeb3)
                    {
                        if(data[0] == "srv_uid")
                            data[1] = data[1] == uids.vpn   ? "VPN"   :
                                          data[1] == uids.stake ? "Stake" : "Other";
                    }
                    obj.insert(data[0],data[1]);
                }
            }
            arrOrders.append(obj);
        }
        objOrders.insert(net, arrOrders);
    }

    QJsonObject resultObj;
    QJsonDocument resultDoc;

    if(isWeb3)
    {
        if(!errMsg.isEmpty())
            resultObj.insert(ERROR_KEY, errMsg);

        resultObj.insert(RESULT_KEY, objOrders[params[1]].toArray());
        addWeb3Result(resultObj, args);
        resultDoc.setObject(resultObj);
    }
    else
    {
        if(!errMsg.isEmpty())
            qWarning() << errMsg;

        resultDoc.setObject(objOrders);
    }

    return resultDoc.toJson();
}
