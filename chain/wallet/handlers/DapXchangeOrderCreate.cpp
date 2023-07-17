#include "DapXchangeOrderCreate.h"

const QString DapXchangeOrderCreate::SUCCESS = "success";
const QString DapXchangeOrderCreate::MESSAGE = "message";

DapXchangeOrderCreate::DapXchangeOrderCreate(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapXchangeOrderCreate::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString net = params[0];
    QString tokenSell = params[1];
    QString tokenBuy = params[2];

    QString wallet = params[3];
    QString coins = params[4];

    QString checkPut = params[5];

    QString rate;

    if(checkPut.contains(".") && checkPut[checkPut.length() - 1] != ".")
        rate = checkPut;
    else
        rate = QString::number(params[5].toDouble(), 'f', 1);

    qDebug() << "DapXchangeOrderCreate::respondToClient";

    QJsonObject resultObj;

    auto command = QString("%1 srv_xchange order create -net %2 -token_sell %3 -token_buy %4 -wallet %5 -coins %6 -rate %7").arg(CLI_PATH);
    command = command.arg(net);
    command = command.arg(tokenSell);
    command = command.arg(tokenBuy);
    command = command.arg(wallet);
    command = command.arg(coins);
    command = command.arg(rate);

    qDebug()<<"command: " << command;

    QString result = requestToNode(command);
//    qDebug()<< result;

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
