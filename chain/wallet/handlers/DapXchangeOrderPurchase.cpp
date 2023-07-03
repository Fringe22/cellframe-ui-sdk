#include "DapXchangeOrderPurchase.h"

const QString DapXchangeOrderPurchase::SUCCESS = "success";
const QString DapXchangeOrderPurchase::MESSAGE = "message";

DapXchangeOrderPurchase::DapXchangeOrderPurchase(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderPurchase::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString orderHash = params[0];
    QString net = params[1];
    QString wallet = params[2];
    QString coins = params[3];

    qDebug() << "DapXchangeOrderPurchase::respondToClient";

    QJsonObject resultObj;

//    auto requestData = arg1.toMap();

    auto command = QString("%1 srv_xchange purchase -order %2 -net %3 -wallet %4 -coins %5").arg(CLI_PATH);
    command = command.arg(orderHash);
    command = command.arg(net);
    command = command.arg(wallet);
    command = command.arg(coins);

    QString result = requestToNode(command);
    qDebug()<< command;
//    qDebug()<< result;

    if(result.contains("Exchange transaction has done"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Exchange transaction has done"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
