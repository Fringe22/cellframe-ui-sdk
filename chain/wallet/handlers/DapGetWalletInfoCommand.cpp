#include "DapGetWalletInfoCommand.h"
#include "../DapTypes/DapCoin.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    bool isWeb3 = false;
    QString nodeMode;
    QString network;
    QString walletName;
    QString walletAddr;
    if(args.type() == QVariant::StringList)
    {
        QStringList params = args.toStringList();
        isWeb3 = params.contains(WEB3_KEY);
        nodeMode = DapCommandList::getNodeMode(args.toStringList());
        network = params[1];
        walletName = params[0];
    }
    else
    {
        QVariantMap params = args.toMap();
        nodeMode = params[Dap::CommandParamKeys::NODE_MODE_KEY].toString();
        network = params[Dap::KeysParam::NETWORK_NAME].toString();
        walletAddr = params[Dap::KeysParam::WALLET_ADDRESS].toString();
        walletName = params[Dap::KeysParam::WALLET_NAME].toString();
    }

    auto getNetworkObject = [this, &nodeMode](const QString& walletName, const QString& walletAddress, const QString& network) -> QJsonObject
    {

        auto result = cmdList->getWalletInfo(network, walletName, walletAddress, nodeMode);

        QJsonArray tokenArray;
        for(const auto& token: result.tokenList)
        {
            QJsonObject tokenObj;

            tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.token );
            tokenObj.insert(Dap::JsonKeys::BALANCE, token.coins);

            tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);

            tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, "");
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, "");
            QString availableDatoshi, availableCoins;

            if(getAvailableBalance(walletName, token.datoshi, network,
                                    token.token, availableDatoshi, availableCoins, nodeMode))
            {
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, availableCoins);
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, availableDatoshi);
            }

            tokenArray.append(tokenObj);
        }
        QJsonObject networkObj;
        networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
        networkObj.insert(Dap::JsonKeys::ADDRESS, result.address);
        networkObj.insert(Dap::JsonKeys::NETWORK, network);
        return networkObj;
    };

    QJsonArray networkArray;
    QJsonObject walletObj;
    if(isWeb3)
    {
        // get list networks
        /// TODO: to refactor
        /// LOCAL - default
        QString nodeMode = (DapNodeMode::NodeMode)DapNodeMode::getNodeMode() == DapNodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE; 
        QStringList netlist = cmdList->getListNetworks(nodeMode);

        // get list wallets
        auto res = cmdList->getListWallets();

        // check status wallet
        QString status;

        if(res.contains(walletName))
        {
            status = res[walletName];
            walletObj.insert(Dap::JsonKeys::STATUS, status);
        }
        else
        {
            qWarning() << "Unexpected behavior. In the list of wallets not searched for. walletName = " << walletName;
            QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
            return resultDoc.toJson();
        }

        walletObj.insert(Dap::JsonKeys::NAME, walletName);

        //------//

        if(status == "Active" || status.isEmpty())
        {       
            for (const QString &net: netlist)
            {
                auto networkObj = getNetworkObject(walletName,"", net);
                networkArray.append(networkObj);

            }
            walletObj.insert("networks", networkArray);
        }
    }
    else
    {
        walletObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
        walletObj.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);
        walletObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
        auto networkObj = getNetworkObject(walletName, walletAddr, network);
        walletObj.insert(Dap::JsonKeys::NETWORK, networkObj);
    }

    QJsonDocument resultDoc;
    if(isWeb3)
    {
        QJsonObject resultObject;
        resultObject.insert(RESULT_KEY, networkArray);
        addWeb3Result(resultObject, args);
        resultDoc.setObject(resultObject);
    }
    else
    {
        resultDoc.setObject(QJsonObject({{RESULT_KEY, walletObj}}));
    }
    return resultDoc.toJson();
}

void DapGetWalletInfoCommand::queueDataUpdate(const QVariant &data)
{
    m_queueData = data.value<QVector<Command::QueueInfoConteiner>>();
}

bool DapGetWalletInfoCommand::getAvailableBalance(const QString& walletName, const QString& datoshi, const QString& networkName, const QString& ticker,
                                                   QString& availableDatoshi, QString& availableCoins, const QString& nodeMode)
{
    auto feeInfo = cmdList->getFee(networkName, nodeMode);
    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.toStdString().data());

    bool isHasDatoshi = false;

    for(const auto& item: m_queueData)
    {
        if(walletName != item.walletName || item.networkName != networkName)
        {
            continue;
        }
        if(ticker == feeInfo.valTicker)
        {
            Dap::Coin value = dap_uint256_scan_uninteger(item.fee.toStdString().data());
            res = res - value;
            isHasDatoshi = true;
        }
        if(ticker == feeInfo.netTicker)
        {
            Dap::Coin value = feeInfo.netCoins;
            res = res - value;
            isHasDatoshi = true;
        }
        if(ticker == item.ticker)
        {
            Dap::Coin value = item.value;
            res = res - value;
            isHasDatoshi = true;
        }
    }
    if(!isHasDatoshi)
    {
        return false;
    }
    availableDatoshi = res.toDatoshiString();
    availableCoins = res.toCoinsString();
    return true;
}
