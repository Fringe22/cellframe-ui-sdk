#include "DapXchangeOrderPurchase.h"

const QString DapXchangeOrderPurchase::SUCCESS = "success";
const QString DapXchangeOrderPurchase::MESSAGE = "message";

DapXchangeOrderPurchase::DapXchangeOrderPurchase(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderPurchase::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                                  const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                                  const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                                  const QVariant &arg10)
{
//    Q_UNUSED(arg2)
//    Q_UNUSED(arg3)
//    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QString orderHash = arg1.toString();
    QString net = arg2.toString();
    QString wallet = arg3.toString();
    QString coins = arg4.toString();

    qDebug() << "DapXchangeOrderPurchase::respondToClient";

    QJsonObject resultObj;
    QProcess process;

//    auto requestData = arg1.toMap();

    auto command = QString("%1 srv_xchange purchase -order %2 -net %3 -wallet %4 -coins %5").arg(CLI_PATH);
    command = command.arg(orderHash);
    command = command.arg(net);
    command = command.arg(wallet);
    command = command.arg(coins);

    QProcess precess;
    precess.start(command);
    precess.waitForFinished(-1);
    QString result = QString::fromLatin1(precess.readAll());
    qDebug()<< command;
    qDebug()<< result;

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
