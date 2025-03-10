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
    QVariantMap map = args.toMap();

    if(   map.contains(Dap::KeysParam::TYPE_TX)
       && map.contains(Dap::KeysParam::NODE_MODE_KEY)
       && map.contains(Dap::CommandParamKeys::DATA_KEY))
    {

        QVariant resultData =  m_txController->createTx(map.value(Dap::KeysParam::TYPE_TX),
                                                         map.value(Dap::KeysParam::NODE_MODE_KEY).toString(),
                                                         map.value(Dap::CommandParamKeys::DATA_KEY));

        QVariantMap resultMap;
        resultMap.insert(Dap::KeysParam::TYPE_TX, map.value(Dap::KeysParam::TYPE_TX));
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

    //TODO: for test
    //    QVariantMap testData;
    //    testData.insert("network",              "Backbone");
    //    testData.insert("amount",               "1.0");
    //    testData.insert("send_ticker",          "KEL");
    //    testData.insert("wallet_from",          "myWallet");
    //    testData.insert("wallet_from_password", "");
    //    testData.insert("wallet_from_path",     "/opt/cellframe-dashboard/data/wallets/myWallet.dwallet");
    //    testData.insert("wallet_from_addr",     "Rj7J7MiX2bWy8sNyXKzkzfA45trMW5g1vMF2PfmJA6vM5dSJ97T9yip3dbniDx8SqJ7gNW2e1CPQmXGxdHx1a2rnTVeRyd21oNjKDMit");
    //    testData.insert("wallet_to",            "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM");

    //    sendTx(testData);

    // QString net           = data.value("network").toString();
    // QString walletName    = data.value("wallet_from").toString();
    // QString addrTo        = data.value("wallet_to").toString();
    // QString amount        = data.value("amount").toString();
    // QString sendTicker    = data.value("send_ticker").toString();
    // QString userFee       = data.value("validator_fee").toString();

    // QString feeDatoshi    = m_modulesCtrl->getManagerController()->getFee(net).validatorFee.value("median_fee_datoshi");
    // QString fee           = m_modulesCtrl->getManagerController()->getFee(net).validatorFee.value("median_fee_coins");
    // QString nativeToken   = m_modulesCtrl->getManagerController()->getFee(net).validatorFee.value("fee_ticker");
    // QString feeNet        = m_modulesCtrl->getManagerController()->getFee(net).netFee.value("fee_coins");
    // QString feeNetDatoshi = m_modulesCtrl->getManagerController()->getFee(net).netFee.value("fee_datoshi");
    // QString feeNetAddr    = m_modulesCtrl->getManagerController()->getFee(net).netFee.value("fee_addr");

    // MathWorker mathWorker;
    // amount = mathWorker.balanceToCoins(mathWorker.coinsToBalance(amount)).toString();
    // QString validatorFee         = userFee.isEmpty() || userFee == "0.0" ? fee : userFee;
    // QString validatorFeeDatoshi  = mathWorker.coinsToBalance(validatorFee).toString();

    // if(DapNodeMode::getNodeMode() == DapNodeMode::NodeMode::REMOTE)
    // {
    //     QString walletPath     = getWalletManager()->getWalletsInfo()[walletName].path + "/" + walletName + ".dwallet";
    //     QString walletPassword = ""; //don't use
    //     QString walletAddress  = getWalletManager()->getWalletsInfo()[walletName].walletInfo[net].address;

    //     QJsonObject txData;
    //     txData.insert(Dap::KeysParam::NETWORK_NAME,    net);

    //     txData.insert(Dap::KeysParam::WALLET_NAME,     walletName);
    //     txData.insert(Dap::KeysParam::WALLET_PATH,     walletPath);


    //     txData.insert(Dap::KeysParam::ADDR_TO,         addrTo);


    //     QJsonDocument docData(txData);

    //     QVariantMap mapData;
    //     mapData.insert(Dap::KeysParam::NODE_MODE_KEY, Dap::NodeMode::REMOTE_MODE);
    //     mapData.insert(Dap::CommandParamKeys::COMMAND_KEY,   "DapCreateTxCommand");
    //     mapData.insert(Dap::CommandParamKeys::DATA_KEY,      docData.toJson());
    //     mapData.insert(Dap::KeysParam::TYPE_TX,              "Default");

    //     getTransactionManager()->sendTx(mapData);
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
    if(modeNode == Dap::NodeMode::LOCAL_MODE)
    {
        if(result.contains(Dap::KeysParam::WALLET_NAME))
        {
            QString walletName = result.value(Dap::KeysParam::WALLET_NAME).toString();
            auto info = cmdList->getWalletInfo(network, walletName, "", modeNode);
            QString address = info.address;
            result.insert(Dap::KeysParam::ADDR_FROM, address);
        }
    }
    else
    {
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
    }
    if(params.contains(Dap::KeysParam::TOKEN_NAME))
    {
        result.insert(Dap::KeysParam::TOKEN_TICKER, params.value(Dap::KeysParam::TOKEN_NAME).toString());
    }
    // if(params.contains(Dap::KeysParam::VALUE))
    // {
    //     result.insert(Dap::KeysParam::AMOUNT, params.value(Dap::KeysParam::VALUE).toString());
    // }
    if(params.contains(Dap::KeysParam::ADDR))
    {
        result.insert(Dap::KeysParam::ADDR_TO, params.value(Dap::KeysParam::ADDR).toString());
    }
    return result;
}
