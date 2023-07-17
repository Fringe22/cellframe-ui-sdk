#include "DapXchangeOrderRemove.h"

const QString DapXchangeOrderRemove::SUCCESS = "success";
const QString DapXchangeOrderRemove::MESSAGE = "message";

DapXchangeOrderRemove::DapXchangeOrderRemove(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderRemove::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString net = params[0];
    QString tokenSell = params[1];
    QString tokenBuy = params[3];

    qDebug() << "DapXchangeOrderRemove::respondToClient";

    QJsonObject resultObj;
//    auto requestData = arg1.toMap();

    auto command = QString("%1 srv_xchange price remove -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4").arg(CLI_PATH);
    command = command.arg(net);
    command = command.arg(tokenSell);
    command = command.arg(net);
    command = command.arg(tokenBuy);

    QString result = requestToNode(command);
//    qDebug()<< result;

    if(result.contains("successfully created"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Order successfully created"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
