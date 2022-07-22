#include "DapXchangeOrderCreate.h"

const QString DapXchangeOrderCreate::SUCCESS = "success";
const QString DapXchangeOrderCreate::MESSAGE = "message";

DapXchangeOrderCreate::DapXchangeOrderCreate(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapXchangeOrderCreate::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                                  const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                                  const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                                  const QVariant &arg10)
{
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QString net = arg1.toString();
    QString tokenSell = arg2.toString();
    QString tokenBuy = arg3.toString();

    QString wallet = arg4.toString();
    QString coins = arg5.toString();

    QString checkPut = arg6.toString();

    QString rate;

    if(checkPut.contains(".") && checkPut[checkPut.length() - 1] != ".")
        rate = checkPut;
    else
        rate = QString::number(arg6.toDouble(), 'f', 1);

    qDebug() << "DapXchangeOrderCreate::respondToClient";

    QJsonObject resultObj;
    QProcess process;

    auto command = QString("%1 srv_xchange price create -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4 -wallet %5 -coins %6 -rate %7").arg(CLI_PATH);
    command = command.arg(net);
    command = command.arg(tokenSell);
    command = command.arg(tokenBuy);
    command = command.arg(wallet);
    command = command.arg(coins);
    command = command.arg(rate);

    qDebug()<<"command: " << command;

    QProcess precess;
    precess.start(command);
    precess.waitForFinished(-1);
    QString result = QString::fromLatin1(precess.readAll());
    qDebug()<< result;

    if(result.contains("Successfully created order"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Successfully created order"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
