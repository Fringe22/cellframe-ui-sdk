#include "DapXchangeOrderRemove.h"

const QString DapXchangeOrderRemove::SUCCESS = "success";
const QString DapXchangeOrderRemove::MESSAGE = "message";

DapXchangeOrderRemove::DapXchangeOrderRemove(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderRemove::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                                  const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                                  const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                                  const QVariant &arg10)
{
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QString net = arg1.toString();
    QString tokenSell = arg2.toString();
    QString tokenBuy = arg3.toString();

    qDebug() << "DapXchangeOrderPurchase::respondToClient";

    QJsonObject resultObj;
    QProcess process;

//    auto requestData = arg1.toMap();

    auto command = QString("%1 srv_xchange price remove -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4").arg(CLI_PATH);
    command = command.arg(net);
    command = command.arg(tokenSell);
    command = command.arg(net);
    command = command.arg(tokenBuy);

    QProcess precess;
    precess.start(command);
    precess.waitForFinished(-1);
    QString result = QString::fromLatin1(precess.readAll());
    qDebug()<< result;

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
