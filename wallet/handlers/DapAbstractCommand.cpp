#include "DapAbstractCommand.h"
#include "DapExpConvert.h"

DapAbstractCommand::DapAbstractCommand(const QString &asServiceName, QObject *parent, const QString &asCliPath, const QString &asToolPath)
    : QObject()
    , m_parent(parent)
    , cmdList(new DapCommandList(this))
    , m_sName(asServiceName)
{
    connect(this, &DapAbstractCommand::toDataSignal, this, &DapAbstractCommand::replyToClient);
}

Q_DECLARE_METATYPE(QVariantMap);

QVariant DapAbstractCommand::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient] " << args;
    return QVariant();
}

QString DapAbstractCommand::requestToNode(QString cmd){

    QProcess process;
    process.start(cmd);

    if(process.waitForFinished(10000))
        return QString::fromLatin1(process.readAll());
    else{
        qWarning()<<QString("Timeout request: %1").arg(cmd);
        return QString();
    }
}

void DapAbstractCommand::replyToClient(const QVariant &args)
{
    QVariant result = respondToClient(args);

    emit dataGetedSignal(std::move(result));
}

void DapAbstractCommand::addWeb3Result(QJsonObject& result, const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    if(paramsMap.contains(Dap::KeysParam::WEB3))
    {
        result.insert(WEB3_KEY, paramsMap[Dap::KeysParam::WEB3].toString());
    }
}

QString DapAbstractCommand::getParamsByKey(const QString& key, const  QStringList& params)
{
    if(!params.contains(key))
    {
        return QString();
    }
    int index = params.indexOf(key);
    int size = params.size();
    if(index + 1 >=  size)
    {
        qWarning() << "[DapAbstractCommand] There are not enough parameters";
        return QString();
    }
    return params[index + 1];
}

QString DapAbstractCommand::checkFeeInfo(QVariantMap &data)
{
    if(!data.contains(Dap::KeysParam::FEE) || !data.contains(Dap::KeysParam::FEE_NET_ADDR))
    {
        if(!data.contains(Dap::KeysParam::NETWORK_NAME))
        {
            return "The network is not specified.";
        }
        QString network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
        QString nodeUrl = data.value(Dap::KeysParam::NODE_URL).toString();

        auto fee = cmdList->getFee(network, nodeUrl);
        QString feeVal, feeDatoshi;
        if(!fee.validatorFeeList["median"].datoshi.isEmpty())
        {
            if(!data.contains(Dap::KeysParam::FEE))
            {
                feeDatoshi = fee.validatorFeeList["median"].datoshi;
                feeVal = fee.validatorFeeList["median"].coin;
            }
            else
            {
                QString fee = data.value(Dap::KeysParam::FEE).toString();
                if(DapExpConvert::isExp(fee))
                {
                    feeVal = DapExpConvert::expToFixed(fee);
                }
                else if(DapExpConvert::isDatoshi(fee))
                {
                    feeDatoshi = fee;
                    feeVal = DapExpConvert::datoshiToCoins(feeDatoshi);
                }
                else
                {
                    feeVal = fee;
                    feeDatoshi = DapExpConvert::coinsToDatoshi(fee);
                }
            }
            data.insert(Dap::KeysParam::FEE_DATOSHI,     feeDatoshi);
            if(!data.contains(Dap::KeysParam::FEE))
            {
                data.insert(Dap::KeysParam::FEE,             feeVal);
            }
            data.insert(Dap::KeysParam::FEE_NET,         fee.netCoins);
            data.insert(Dap::KeysParam::FEE_NET_DATOSHI, fee.netDatoshi);
            data.insert(Dap::KeysParam::FEE_NET_ADDR,    fee.netAddr);
            data.insert(Dap::KeysParam::TOKEN_NATIVE,    fee.valTicker);
        }
        else if(!data.contains(Dap::KeysParam::FEE))
        {
            return "There is no information about the validator's commission";
        }
    }
    return QString();
}
