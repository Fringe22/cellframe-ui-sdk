#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include <QElapsedTimer>

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if (isShuttingDown()) {
        qWarning() << "[" << getName() << "] Aborting respondToClient - application is shutting down";
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet info request aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }

    DapAbstractCommand::respondToClient(args);
    QElapsedTimer commandTimer;
    commandTimer.start();

    QVariantMap params = args.toMap();
    bool isWeb3 = params.contains(Dap::KeysParam::WEB3);
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    auto getNetworkObject = [this, &nodeUrl](const QString& walletName, const QString& walletAddress, const QString& network) -> QJsonObject
    {
        QElapsedTimer nodeTimer;
        nodeTimer.start();

        QVariantMap request = {{Dap::KeysParam::WALLET_NAME, walletName}
                                ,{Dap::KeysParam::WALLET_ADDRESS, walletAddress}
                                ,{Dap::KeysParam::NETWORK_NAME, network}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};
        auto result = DapWalletInfoResponse().getWalletInfo(request);

        qint64 nodeElapsed = nodeTimer.elapsed();
        qDebug() << QString("[DapGetWalletInfoCommand] Node request: wallet=%1, network=%2, elapsed=%3 ms, tokens=%4")
                    .arg(walletName, network, QString::number(nodeElapsed), QString::number(result.tokenList.size()));

        QString walletAddr = walletAddress.isEmpty() ? result.address : walletAddress;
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
            if(getAvailableBalance(walletAddr, token.datoshi,
                                    token.token, availableDatoshi, availableCoins))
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
        networkObj.insert(Dap::JsonKeys::SIGN_TYPE, result.walletSignType);
        return networkObj;
    };
    QJsonArray networkArray;
    QJsonObject walletObj;
    QString errorMessage;
    if(isWeb3)
    {
        // QString nodeMode = (DapNodeMode::NodeMode)DapNodeMode::getNodeMode() == DapNodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE;
        QStringList netlist = DapListNetworksResponse().getListNetworks(params);
        if(walletName.isEmpty())
        {
            errorMessage = QString("The wallet name is not specified.");
        }
        QJsonArray walletsArray;

        QString path = params.value(Dap::KeysParam::WALLET_PATH).toString();

        if(path.isEmpty())
        {
            for(const auto &net: netlist)
            {
                auto networkObj = getNetworkObject(walletName, "", net);
                networkArray.append(networkObj);
            }
        }
        else
        {
            unsigned int res = 0;
            walletObj.insert(Dap::JsonKeys::PATH, path);
            for(const auto &net: netlist)
            {
                QString address = DapWalletInterface::getWalletAddress(walletName, path, net, res);
                if(address.isEmpty())
                {
                    continue;
                }
                auto networkObj = getNetworkObject(walletName, address, net);
                networkArray.append(networkObj);
            }
        }
        walletObj.insert(Dap::JsonKeys::NAME, walletName);


        walletObj.insert(Dap::JsonKeys::NETWORKS, networkArray);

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

    qDebug() << QString("[DapGetWalletInfoCommand] Total: wallet=%1, network=%2, elapsed=%3 ms, web3=%4")
                .arg(walletName, network, QString::number(commandTimer.elapsed()), isWeb3 ? "true" : "false");

    return resultDoc.toJson();
}

bool DapGetWalletInfoCommand::getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                                  QString& availableDatoshi, QString& availableCoins)
{
    Q_UNUSED(walletAddr)
    Q_UNUSED(datoshi)
    Q_UNUSED(ticker)
    Q_UNUSED(availableDatoshi)
    Q_UNUSED(availableCoins)
    // Base implementation does not support queue-aware balance calculation
    // Override in DapGetWalletInfoQueueCommand for queue support
    return false;
}

