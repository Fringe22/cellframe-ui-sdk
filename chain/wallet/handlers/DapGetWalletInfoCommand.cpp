#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();
    bool isWeb3 = params.contains(Dap::KeysParam::WEB3);
    QString nodeMode = params.value(Dap::KeysParam::NODE_MODE_KEY).toString();
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();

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
    QString errorMessage;
    if(isWeb3)
    {
        // QString nodeMode = (DapNodeMode::NodeMode)DapNodeMode::getNodeMode() == DapNodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE;
        QStringList netlist = cmdList->getListNetworks(nodeMode);

        if(walletName.isEmpty())
        {
            errorMessage = QString("The wallet name is not specified.");
        }

        if(nodeMode == Dap::NodeMode::LOCAL_MODE)
        {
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
            QJsonArray walletsArray;
            QStringList pathList = params.value(Dap::KeysParam::PATH_LIST).toStringList();
            QString pathWallet = params.value(Dap::KeysParam::PATH_WALLET).toString();
            if(!pathWallet.isEmpty())
            {
                pathList.append(pathWallet);
            }
            walletsArray = DapWalletInterface::getWalletList(pathList);

            QString path;
            QString status;
            for(const auto& itemValue: qAsConst(walletsArray))
            {
                QJsonObject item = itemValue.toObject();
                if(item.value(Dap::JsonKeys::NAME).toString() == walletName)
                {
                    path = item.value(Dap::JsonKeys::PATH).toString();
                    status = item.value(Dap::JsonKeys::STATUS).toString();
                    break;
                }
            }
            if(status != Dap::WalletStatus::NON_ACTIVE_KEY)
            {
                for(const auto &net: netlist)
                {
                    QString address = DapWalletInterface::getWalletAddress(walletName, path, net);
                    if(address.isEmpty())
                    {
                        continue;
                    }
                    auto networkObj = getNetworkObject(walletName, address, net);
                    networkArray.append(networkObj);
                }
                walletObj.insert("networks", networkArray);
            }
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
        if(!errorMessage.isEmpty())
        {
            resultObject.insert(Dap::JsonKeys::ERROR_KEY, errorMessage);
        }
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
