#include "DapGetXchangeOrdersList.h"
#include <QRandomGenerator>

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeOrdersList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject obj;

    // get list networks
    QStringList netlist = cmdList->getListNetworks();

    for (const QString &net : qAsConst(netlist))
    {
        QJsonArray arrOrders;

        // get xchange orders list
        QVariant v_result = cmdList->getXchangeOrdersList(net);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            break;
        }

        // if string :
        QString result = v_result.toString();
        if(!result.contains("No orders found"))
        {
            result.remove("\r");

            QRegularExpression rx(R"(^orderHash: (.+)\n ts_created:(.+) \((\S+)\)\n Status: (\S+), amount: (\S+) \((\S+)\) (\S+), filled: (\S+), rate \((\S+)\): (\S+), net: (\S+))", QRegularExpression::MultilineOption);
            QRegularExpressionMatchIterator itr = rx.globalMatch(result);

            while (itr.hasNext())
            {
                QRegularExpressionMatch match = itr.next();

                QJsonObject orderObject;
                QStringList pair = match.captured(9).split("/");

                if(pair[0].isEmpty() || pair[1].isEmpty())
                    continue;

                orderObject.insert("order_hash", match.captured(1));
                QDateTime date = QDateTime::fromString(match.captured(2));
                orderObject.insert("created", date.toString("yyyy-MM-dd hh:mm:ss")); //D M dd hh:mm:ss YYYY
                orderObject.insert("created_unix", match.captured(3)); //unix
                orderObject.insert("status", match.captured(4));
                orderObject.insert("amount", match.captured(5));
                orderObject.insert("amount_datoshi", match.captured(6));
                orderObject.insert("amount_token", match.captured(7));
                orderObject.insert("sell_token", match.captured(7));
                orderObject.insert("buy_token", pair[0]);
                orderObject.insert("filled", match.captured(8));
                orderObject.insert("rate", match.captured(10));
                orderObject.insert("network", match.captured(11));

                arrOrders.append(orderObject);
            }
            obj.insert(net, arrOrders);
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, obj}}));
    return resultDoc.toJson();
}

void DapGetXchangeOrdersList::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    QJsonDocument resultDoc(resultObj);

    emit serviceResponded(resultDoc.toJson());
}
