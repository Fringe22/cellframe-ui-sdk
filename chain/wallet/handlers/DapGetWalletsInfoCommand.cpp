#include <QtDebug>
#include "DapGetWalletsInfoCommand.h"
#include "../DapTypes/DapCoin.h"
#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletsInfoCommand::DapGetWalletsInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletsInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    bool update = params[0] == "true";

    QJsonArray walletsArray;

    // get list networks
    /// TODO: to refactor
    /// LOCAL - default 
    QString nodeMode = (DapNodeMode::NodeMode)DapNodeMode::getNodeMode() == DapNodeMode::LOCAL ? Dap::NodeMode::LOCAL_MODE : Dap::NodeMode::REMOTE_MODE;
    QStringList netlist = cmdList->getListNetworks(nodeMode);

    // get list wallets
    auto res = cmdList->getListWallets();

    for (const auto& key: res.keys())
    {
        QJsonObject walletObj;

        QString walletName = key;
        QString status =res[key];

        if(BACKUP == status) continue;

        walletObj.insert(Dap::JsonKeys::NAME, walletName);
        walletObj.insert(Dap::JsonKeys::STATUS, status);

        if(status == "Active" || status.isEmpty())
        {
            QJsonArray networkArray;

            for (const QString &net: netlist)
            {
                auto result = cmdList->getWalletInfo(net, walletName);


                QJsonArray tokenArray;

                for(const auto& token: result.tokenList)
                {
                    QJsonObject tokenObj;

                    tokenObj.insert(Dap::JsonKeys::NAME, token.token );
                    tokenObj.insert("coins", token.coins);

                    tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
                    tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, "");
                    tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, "");
                    QString availableDatoshi, availableCoins;

                    if(getAvailableBalance(walletName, token.datoshi, net,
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
                networkObj.insert(Dap::JsonKeys::NAME, net);

                networkArray.append(networkObj);
            }

            walletObj.insert("networks", networkArray);
        }
        walletsArray.append(walletObj);
    }

    QJsonDocument docResult;
    docResult.setArray(walletsArray);

    if(buffer != docResult.toJson() || update)
    {
        buffer = docResult.toJson();
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, walletsArray}}));
        return resultDoc.toJson();
    } else {
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("isEqual")}}));
        return resultDoc.toJson();
    }
}

void DapGetWalletsInfoCommand::queueDataUpdate(const QVariant &data)
{
    m_queueData = data.value<QVector<Command::QueueInfoConteiner>>();
    QVariant result = respondToClient(QStringList() << "true");
    emit queuedUpdated(result);
}

bool DapGetWalletsInfoCommand::getAvailableBalance(const QString& walletName, const QString& datoshi, const QString& networkName, const QString& ticker,
                                                   QString& availableDatoshi, QString& availableCoins)
{
    auto feeInfo = cmdList->getFee(networkName);
    Dap::Coin res = dap_uint256_scan_uninteger(datoshi.toStdString().data());

    bool isHasDatoshi = false;

    for(const auto& item: m_queueData)
    {
        if(item.walletName == walletName && item.networkName == networkName && ticker == feeInfo.valTicker)
        {
            Dap::Coin value = dap_uint256_scan_uninteger(item.fee.toStdString().data());
            res = res - value;
            isHasDatoshi = true;
        }
        if(item.walletName == walletName && item.networkName == networkName && ticker == feeInfo.netTicker)
        {
            Dap::Coin value = feeInfo.netCoins;
            res = res - value;
            isHasDatoshi = true;
        }
        if(walletName == item.walletName && networkName == item.networkName && ticker == item.ticker)
        {
            Dap::Coin value = dap_uint256_scan_uninteger(item.value.toStdString().data());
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
