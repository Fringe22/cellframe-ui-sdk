#include "DapGetWalletInfoManagerCommand.h"
#include "WalletsManager/DapWalletsManager.h"
#include "Response/DapWalletInfoResponse.h"
#include <QElapsedTimer>
#include <QDateTime>

DapGetWalletInfoManagerCommand::DapGetWalletInfoManagerCommand(const QString &asServicename, QObject *dataManager)
    : DapBaseManagerCommand(asServicename, dataManager)
{
}

QVariant DapGetWalletInfoManagerCommand::respondToClient(const QVariant &args)
{
    if(isShuttingDown())
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Request aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }

    DapAbstractCommand::respondToClient(args);

    QElapsedTimer commandTimer;
    commandTimer.start();

    QVariantMap params = args.toMap();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();

    auto *walletManager = getDataManager()->getWalletManager();
    auto walletsInfo = walletManager->getWalletsInfoCopy();

    QJsonArray networkArray;
    QJsonObject walletObj;
    QString errorMessage;

    if(walletName.isEmpty())
    {
        errorMessage = QString("The wallet name is not specified.");
    }

    QStringList netlist = getDataManager()->getNetworkList();

    if(walletsInfo.contains(walletName))
    {
        const auto &wallet = walletsInfo.value(walletName);
        bool hasCachedData = false;

        for(const auto &net : netlist)
        {
            if(wallet.walletInfo.contains(net))
            {
                const auto &netInfo = wallet.walletInfo.value(net);
                if(netInfo.isLoad && netInfo.lastUpdated > 0)
                {
                    networkArray.append(buildNetworkJson(netInfo));
                    hasCachedData = true;
                    continue;
                }
            }

            // No cached data for this network — request from node
            QString address;
            if(wallet.walletInfo.contains(net))
            {
                address = wallet.walletInfo.value(net).address;
            }
            auto networkObj = requestFromNode(walletName, address, net, nodeUrl);
            networkArray.append(networkObj);
        }

        if(hasCachedData)
        {
            qDebug() << QString("[DapGetWalletInfoManagerCommand] Served from cache: wallet=%1, elapsed=%2 ms")
                        .arg(walletName, QString::number(commandTimer.elapsed()));
        }
    }
    else
    {
        // Wallet not in manager at all — request everything from node
        for(const auto &net : netlist)
        {
            auto networkObj = requestFromNode(walletName, "", net, nodeUrl);
            networkArray.append(networkObj);
        }
    }

    walletObj.insert(Dap::JsonKeys::NAME, walletName);
    walletObj.insert(Dap::JsonKeys::NETWORKS, networkArray);

    QJsonObject resultObject;
    if(!errorMessage.isEmpty())
    {
        resultObject.insert(Dap::JsonKeys::ERROR_KEY, errorMessage);
    }
    resultObject.insert(RESULT_KEY, networkArray);
    addWeb3Result(resultObject, args);

    qDebug() << QString("[DapGetWalletInfoManagerCommand] Total: wallet=%1, elapsed=%2 ms")
                .arg(walletName, QString::number(commandTimer.elapsed()));

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

QJsonObject DapGetWalletInfoManagerCommand::buildNetworkJson(const CommonWallet::WalletNetworkInfo &netInfo) const
{
    QJsonArray tokenArray;
    for(const auto &token : netInfo.networkInfo)
    {
        QJsonObject tokenObj;
        tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.tokenName);
        tokenObj.insert(Dap::JsonKeys::BALANCE, token.value);
        tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, token.availableCoins);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, token.availableDatoshi);
        tokenArray.append(tokenObj);
    }

    QJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
    networkObj.insert(Dap::JsonKeys::ADDRESS, netInfo.address);
    networkObj.insert(Dap::JsonKeys::NETWORK, netInfo.network);
    return networkObj;
}

QJsonObject DapGetWalletInfoManagerCommand::requestFromNode(const QString &walletName, const QString &walletAddress,
                                                            const QString &network, const QString &nodeUrl)
{
    QElapsedTimer nodeTimer;
    nodeTimer.start();

    QVariantMap request = {{Dap::KeysParam::WALLET_NAME, walletName}
                          ,{Dap::KeysParam::WALLET_ADDRESS, walletAddress}
                          ,{Dap::KeysParam::NETWORK_NAME, network}
                          ,{Dap::KeysParam::NODE_URL, nodeUrl}};

    auto result = DapWalletInfoResponse().getWalletInfo(request);

    qDebug() << QString("[DapGetWalletInfoManagerCommand] Node request: wallet=%1, network=%2, elapsed=%3 ms, tokens=%4")
                .arg(walletName, network, QString::number(nodeTimer.elapsed()), QString::number(result.tokenList.size()));

    QString resolvedAddr = walletAddress.isEmpty() ? result.address : walletAddress;

    CommonWallet::WalletNetworkInfo netInfo;
    netInfo.network = network;
    netInfo.address = result.address;
    netInfo.isLoad = true;
    netInfo.lastUpdated = QDateTime::currentMSecsSinceEpoch();

    QJsonArray tokenArray;
    for(const auto &token : result.tokenList)
    {
        QJsonObject tokenObj;
        tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.token);
        tokenObj.insert(Dap::JsonKeys::BALANCE, token.coins);
        tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, QString());
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, QString());
        tokenArray.append(tokenObj);

        CommonWallet::WalletTokensInfo tokenInfo;
        tokenInfo.tokenName = token.token;
        tokenInfo.value = token.coins;
        tokenInfo.datoshi = token.datoshi;
        tokenInfo.ticker = token.token;
        tokenInfo.network = network;
        tokenInfo.isLoad = true;
        netInfo.networkInfo.append(std::move(tokenInfo));
    }

    // Update manager cache with fresh data from node
    auto *walletManager = getDataManager()->getWalletManager();
    walletManager->updateWalletNetworkInfo(walletName, network, netInfo);

    QJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
    networkObj.insert(Dap::JsonKeys::ADDRESS, result.address);
    networkObj.insert(Dap::JsonKeys::NETWORK, network);
    networkObj.insert(Dap::JsonKeys::SIGN_TYPE, result.walletSignType);
    return networkObj;
}
