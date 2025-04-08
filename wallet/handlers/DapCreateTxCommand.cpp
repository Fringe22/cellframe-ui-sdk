#include "DapCreateTxCommand.h"
#include "DapCoin.h"
#include "DapExpConvert.h"

DapCreateTxCommand::DapCreateTxCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
    , m_txController(new DapTransactionController())
{
}

DapCreateTxCommand::~DapCreateTxCommand()
{
    delete m_txController;
}

QVariant DapCreateTxCommand::respondToClient(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    // bool isUpdate = false;
    // if(!paramsMap.contains(Dap::CommandParamKeys::DATA_KEY))
    // {
    //     QJsonObject paramObject = createJsonObject(paramsMap);
    //     if(paramObject.isEmpty())
    //     {

    //     }
    //     else
    //     {
    //         paramsMap.insert(Dap::CommandParamKeys::DATA_KEY, paramObject);
    //     }
    // }

    // if(!paramsMap.contains(Dap::KeysParam::TYPE_TX))
    // {

    // }

    if(   paramsMap.contains(Dap::KeysParam::TYPE_TX)
       && paramsMap.contains(Dap::KeysParam::NODE_MODE_KEY)
       && paramsMap.contains(Dap::CommandParamKeys::DATA_KEY))
    {

        QVariant resultData =  m_txController->createTx(paramsMap.value(Dap::KeysParam::TYPE_TX),
                                                         paramsMap.value(Dap::KeysParam::NODE_MODE_KEY).toString(),
                                                         paramsMap.value(Dap::CommandParamKeys::DATA_KEY));

        QVariantMap resultMap;
        resultMap.insert(Dap::KeysParam::TYPE_TX, paramsMap.value(Dap::KeysParam::TYPE_TX));
        resultMap.insert(Dap::CommandParamKeys::DATA_KEY, resultData);

        return resultMap;
    }
    else
    {
        return QVariantMap();
    }
}

QJsonObject DapCreateTxCommand::createJsonObject(const QVariantMap& params)
{
    QJsonObject result;

    if(params.contains(Dap::KeysParam::NETWORK_NAME))
    {
        result.insert(Dap::KeysParam::NETWORK_NAME, params.value(Dap::KeysParam::NETWORK_NAME).toString());
    }
    else
    {
        qWarning() << "the network is not specified.";
        return QJsonObject();
    }

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString modeNode = DapCommandList::getNodeMode(params);
    for(const QString& key: params.keys())
    {
        if(key == Dap::KeysParam::WEB3
            || key == Dap::KeysParam::NODE_MODE_KEY
            || key == Dap::KeysParam::NETWORK_NAME
            || key == Dap::KeysParam::PATH_LIST)
        {
            continue;
        }
        result.insert(key, params.value(key).toString());
    }

    {
        auto fee = cmdList->getFee(network, modeNode);
        QString feeVal, feeDatoshi;
        if(!result.contains(Dap::KeysParam::FEE))
        {
            if(!fee.validatorFeeList["median"].datoshi.isEmpty())
            {
                feeDatoshi = fee.validatorFeeList["median"].datoshi;
                feeVal = fee.validatorFeeList["median"].coin;
            }
            else
            {
                qWarning() << "There is no information about the validator's commission";
                return QJsonObject();
            }
        }
        else
        {
            QString fee = result.value(Dap::KeysParam::FEE).toString();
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
        result.insert(Dap::KeysParam::FEE_DATOSHI,     feeDatoshi);
        result.insert(Dap::KeysParam::FEE,             feeVal);
        result.insert(Dap::KeysParam::FEE_NET,         fee.netCoins);
        result.insert(Dap::KeysParam::FEE_NET_DATOSHI, fee.netDatoshi);
        result.insert(Dap::KeysParam::FEE_NET_ADDR,    fee.netAddr);
        result.insert(Dap::KeysParam::TOKEN_NATIVE,    fee.netTicker);
    }

    QString address;
    if(result.contains(Dap::KeysParam::ADDR_FROM))
    {
        address = result.value(Dap::KeysParam::ADDR_FROM).toString();
    }
    else if(result.contains(Dap::KeysParam::WALLET_NAME))
    {
        QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
        if(params.contains(Dap::KeysParam::WALLET_PATH))
        {
            address = DapWalletInterface::getWalletAddress(walletName, params.value(Dap::KeysParam::WALLET_PATH).toString(), network);
        }
        else if(params.contains(Dap::KeysParam::PATH_LIST))
        {
            auto walletArray = DapWalletInterface::getWalletList(params.value(Dap::KeysParam::PATH_LIST).toStringList());

            QString path;
            for(const auto& walletValue: walletArray)
            {
                QJsonObject wallet = walletValue.toObject();
                if(wallet.value(Dap::JsonKeys::NAME).toString() == walletName)
                {
                    path = wallet.value(Dap::JsonKeys::PATH).toString();
                    result.insert(Dap::JsonKeys::PATH, path);
                    break;
                }
            }
            if(path.isEmpty())
            {
                qWarning() << "The path to the wallets was not found";
                return QJsonObject();
            }
            address = DapWalletInterface::getWalletAddress(walletName, path, network);
        }
        else
        {
            qWarning() << "The path to the wallets was not found";
            return QJsonObject();
        }
    }
    if(address.isEmpty())
    {
        qWarning() << "Couldn't find the wallet address.";
        return QJsonObject();
    }
    result.insert(Dap::KeysParam::ADDR_FROM, address);
    
    if(params.contains(Dap::KeysParam::TOKEN_NAME))
    {
        result.insert(Dap::KeysParam::TOKEN_TICKER, params.value(Dap::KeysParam::TOKEN_NAME).toString());
    }
    if(params.contains(Dap::KeysParam::ADDR))
    {
        result.insert(Dap::KeysParam::ADDR_TO, params.value(Dap::KeysParam::ADDR).toString());
    }
    return result;
}
