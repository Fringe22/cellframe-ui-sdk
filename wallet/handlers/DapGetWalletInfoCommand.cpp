#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"
#include "handlers/Requests/Response/DapListNetworksResponse.h"
#include "handlers/Requests/Response/DapWalletInfoResponse.h"
DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}
QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();
    bool isWeb3 = params.contains(Dap::KeysParam::WEB3);
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    auto getNetworkObject = [this, &nodeUrl](const QString& walletName, const QString& walletAddress, const QString& network) -> QJsonObject
    {
        QVariantMap request = {{Dap::KeysParam::WALLET_NAME, walletName}
                                ,{Dap::KeysParam::WALLET_ADDRESS, walletAddress}
                                ,{Dap::KeysParam::NETWORK_NAME, network}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};
        auto result = DapWalletInfoResponse().getWalletInfo(request);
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
                                    token.token, availableDatoshi, availableCoins, nodeUrl))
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
            walletObj.insert(Dap::JsonKeys::PATH, path);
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
        }
        walletObj.insert(Dap::JsonKeys::NAME, walletName);


        walletObj.insert("networks", networkArray);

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
                                                  QString& availableDatoshi, QString& availableCoins, const QString& nodeUrl)
{
    QVariantMap request = {{Dap::KeysParam::NETWORK_NAME, networkName}, {Dap::KeysParam::NODE_URL, nodeUrl}};
    auto feeInfo = DapFeeResponse().getFee(request);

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

static DapWorkerAutoRegistrar<DapGetWalletInfoCommand> reg("DapGetWalletInfoCommand");
