#include "DapCommandList.h"
#include <QRegularExpression>
#include <cmath>
#include "CellframeNode.h"
#include "node_globals/NodeGlobals.h"

DapCommandList::DapCommandList(QObject *parent)
    : QObject(parent)
{

}

/// List all networks or list all chains in selected network
QVariant DapCommandList::getListNetworksRequest(const QString &nodeMode)
{
    auto command = QString("net list");

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

QStringList DapCommandList::getListNetworks(const QString &nodeMode)
{
    auto respondVar = getListNetworksRequest(nodeMode);
    auto respond = getJsonResult(respondVar,"net list");
    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get net list. Error:" << errorMsg;
        return QStringList();
    }

    if(respond.result.isArray() && respond.result.toArray().first().isObject())
    {
        auto networksObject = respond.result.toArray()[0].toObject();
        auto networksArray = networksObject["networks"].toArray();
        QStringList listNetworks;
        for(const auto& item: std::as_const(networksArray))
        {
            listNetworks.append(item.toString());
        }
        return listNetworks;
    }

    return QStringList();
}

/// Create new wallet
QVariant DapCommandList::addWallet(const QVariant &args)
{
    auto paramsMap = args.toMap();
    auto command = QString("wallet new -w %1 -sign %2")
                       .arg(paramsMap.value(Dap::KeysParam::WALLET_NAME).toString()) // wallet name
                       .arg(paramsMap.value(Dap::KeysParam::SIGN).toString()); // sign

    if (paramsMap.contains(Dap::KeysParam::HASH)
        && !paramsMap.value(Dap::KeysParam::HASH).toString().isEmpty())
        command += " -restore " + paramsMap.value(Dap::KeysParam::HASH).toString();

    if(paramsMap.contains(Dap::KeysParam::WALLET_PASSWORD)
        && !paramsMap.value(Dap::KeysParam::WALLET_PASSWORD).toString().isEmpty())
        command += " -password " + paramsMap.value(Dap::KeysParam::WALLET_PASSWORD).toString();

    QString nodeMade = paramsMap.value(Dap::KeysParam::NODE_MODE_KEY).toString();
    if(nodeMade.isEmpty())
    {
        qWarning() << "[DapCommandList] the type of work with the node is not specified.";
        return QVariant();
    }
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

/// Create password for wallet
QVariant DapCommandList::createPassForWallet(const QString& walletName, const QString& pass)
{
    auto command = QString("wallet convert -w %1 -password %2")
                       .arg(walletName) // wallet name
                       .arg(pass); // password


    return requestToNode(command, Dap::RequestType::CLI);
}

/// Displays the current fee
QVariant DapCommandList::getFeeComand(const QString &net, const QString &nodeUrl)
{
    auto command = QString("net -net %1 get fee").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

NetworkSpace::FeeInfoStruct DapCommandList::getFee(const QString &net, const QString &nodeUrl)
{
    auto request = getJsonResult(getFeeComand(net, nodeUrl), "get fee");
    NetworkSpace::FeeInfoStruct result;

    auto testJsonBlock = [](bool expression, const QString& message) -> bool
    {
        if(expression)
        {
            qWarning() << QString("[getFee] The output of the node has changed or some kind of error has occurred.(%1)").arg(message);
            return false;
        }
        return true;
    };

    if(!testJsonBlock(request.result.isNull(), "the result block was not found"))
        return result;
    if(!testJsonBlock(!request.result.isArray(), "The block is no longer an array"))
        return result;

    auto mainArray = request.result.toArray();

    if(!testJsonBlock(mainArray.isEmpty(), "the array is empty"))
        return result;
    if(!testJsonBlock(!mainArray[0].toObject().contains("fees"), "the fees block is missing"))
        return result;

    auto fees = mainArray[0].toObject()["fees"].toObject();
    if(!testJsonBlock(!fees.contains("network"), "the network block is missing"))
        return result;

    {
        auto network = fees["network"].toObject();
        if(!testJsonBlock(!network.contains("addr"), "the network addr block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("balance"), "the network balance block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("coins"), "the network coins block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("ticker"), "the network ticker block is missing"))
            return result;

        result.netCoins = network["coins"].toString();
        result.netDatoshi = network["balance"].toString();
        result.netTicker = network["ticker"].toString();
        result.netAddr = network["addr"].toString();
    }

    if(!testJsonBlock(!fees.contains("validators"), "the network block is missing"))
        return result;

    {
        auto validators = fees["validators"].toObject();

        auto getData = [&result, &testJsonBlock, &validators](const QString& blockName)
        {
            auto object = validators[blockName].toObject();
            if(!testJsonBlock(!object.contains("balance"), "the validators balance block is missing"))
                return;
            if(!testJsonBlock(!object.contains("coin"), "the validators coin block is missing"))
                return;
            NetworkSpace::ValidatorItem item;
            item.coin = object["coin"].toString();
            item.datoshi = object["balance"].toString();
            result.validatorFeeList.insert(blockName,item);
        };

        if(!testJsonBlock(!validators.contains("average"), "the validators average block is missing"))
            return result;
        getData("average");

        if(!testJsonBlock(!validators.contains("max"), "the validators balance block is missing"))
            return result;
        getData("max");

        if(!testJsonBlock(!validators.contains("median"), "the validators coins block is missing"))
            return result;
        getData("median");

        if(!testJsonBlock(!validators.contains("min"), "the validators ticker block is missing"))
            return result;
        getData("min");

        if(!testJsonBlock(!validators.contains("token"), "the validators addr block is missing"))
            return result;
        result.valTicker = validators["token"].toString();
    }

    return result;
}

/// Orders list
QVariant DapCommandList::getListOrders(const QVariant &args, QString &error)
{
    QVariantMap paramsMap = args.toMap();
    QString nodeMode = DapCommandList::getNodeMode(args);
    QString command;

    QString value;
    auto getValue = [&paramsMap, &value](const QString& key) -> bool
    {
        value.clear();
        if(paramsMap.contains(key))
        {
            value = paramsMap.value(key).toString();
            return true;
        }
        return false;
    };
    if(getValue(Dap::KeysParam::NETWORK_NAME))
    {
        command = QString("net_srv -net %1 order find").arg(value);
    }
    else
    {
        error = "Error. Network argument is empty";
        return QString();
    }

    if(getValue(Dap::KeysParam::DIRECTION)) command += QString(" -direction %1").arg(value);
    if(getValue(Dap::KeysParam::SRV_UID)) command += QString(" -srv_uid %1").arg(value);
    if(getValue(Dap::KeysParam::UNIT)) command += QString(" -price_unit %1").arg(value);
    if(getValue(Dap::KeysParam::TOKEN_NAME)) command += QString(" -price_token %1").arg(value);
    if(getValue(Dap::KeysParam::PRICE_MIN)) command += QString(" -price_min %1").arg(value);
    if(getValue(Dap::KeysParam::PRICE_MAX)) command += QString(" -price_max %1").arg(value);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

QVariant DapCommandList::getServiceLimits(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("net_srv get_limits -net %1 -srv_uid %2 -provider_pkey_hash %3 -client_pkey_hash %4")
                       .arg(params[0])  // net
                       .arg(params[1])  // srv_uid
                       .arg(params[2])  // pr_hash
                       .arg(params[3]); // cl_hash

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Ledger information
QVariant DapCommandList::getListTokensCommand(const QString &net, const QString &nodeMode)
{
    auto command = QString("ledger list coins -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

QMap<QString, LedgerSpace::TokensData> DapCommandList::getListTokens(const QString &net, const QString &nodeMode)
{
    auto respondCommand = getListTokensCommand(net, nodeMode);
    auto respondConvert = getJsonResult(respondCommand, "ledger list coins");

    QMap<QString, LedgerSpace::TokensData> result;

    if(!respondConvert.error.toString().isEmpty())
    {
        qWarning()<<respondConvert.error.toString();
    }
    else
    {
        for(auto token : respondConvert.result.toArray().first().toArray())
        {
            QJsonObject tokenObj = token.toObject();
            LedgerSpace::TokensData tokenData;

            for(auto sign : tokenObj["Signatures public keys"].toArray())
            {
                QJsonObject signObj = sign.toObject();
                LedgerSpace::StatusToken status;
                status.bytes    = QString::number(signObj["bytes"].toInt());
                status.hash     = signObj["hash"].toString();
                status.signType = signObj["pkey_type"].toString();

                tokenData.statusList.append(std::move(status));
            }

            tokenData.tokenName       = tokenObj["-->Token name"].toString();
            tokenData.type            = tokenObj["type"].toString();
            tokenData.flags           = tokenObj["flags"].toString();
            tokenData.supplyCurrent   = tokenObj["Supply current"].toString();
            tokenData.supplyTotal     = tokenObj["Supply total"].toString();
            tokenData.decimals        = tokenObj["Decimals"].toString();
            tokenData.tickerTokenFrom = tokenObj["ticker_token_from"].toString(); // does's contains in reply
            tokenData.emissionRate    = tokenObj["emission_rate"].toString();     // does's contains in reply
            tokenData.totalEmission   = QString::number(tokenObj["Total emissions"].toInt());
            tokenData.authValid       = QString::number(tokenObj["Auth signs valid"].toInt());
            tokenData.authTotal       = QString::number(tokenObj["Auth signs total"].toInt());
            tokenData.descriprion     = tokenObj["description"].toString();

            result.insert(tokenData.tokenName, tokenData);
        }
    }

    return result;
}

/// Ledger tx hash
QVariant DapCommandList::getLedgerTxHashCommand(const QString &net, const QString &hash, QString &error, const QString& nodeMode)
{
    auto command = QString("ledger info -hash %1 -net %2")
                       .arg(hash).arg(net);

    auto request = getJsonResult(requestToNode(command, Dap::RequestType::JSON, nodeMode), "ledger info");

    QJsonObject resultObj;

    if(request.result.isNull())
    {
        error = "Error";
    }
    else
    {
        resultObj = request.result.toArray()[0].toObject();
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toVariant();
}

/// Get request list of wallets
QVariant DapCommandList::getRequestListWallets(const QString& url)
{
    QString command = QString("wallet list");
    auto result = requestToNode(command, Dap::RequestType::JSON, url);
    return result;
}

QMap<QString,QString> DapCommandList::getListWallets(const QString& url)
{
    QMap<QString, QString> listWallets;

    // Request
    auto respondVar = getRequestListWallets(url);

    // Parsing
    auto respond = getJsonResult(respondVar,"wallet list");

    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get wallet list. Error:" << errorMsg;
        return listWallets;
    }

    auto wallets = respond.result[0].toArray();
    for(const auto& item: std::as_const(wallets))
    {
        auto walletObject = item.toObject();

        if(!walletObject.contains("Wallet"))
        {
            continue;
        }
        QString tmpName = walletObject["Wallet"].toString();
        auto tmpList = tmpName.split(".");
        if(tmpList.size() != 2)
        {
            continue;
        }
        if(tmpList[1] != "dwallet")
        {
            continue;
        }
        QString walletName = tmpList[0];
        if(!walletObject.contains("status"))
        {
            qWarning() << "The result is not a list.";
            continue;
        }
        QString status = walletObject["status"].toString();
        if(status == "protected-inactive")
        {
            status = Dap::WalletStatus::NON_ACTIVE_KEY;
        }
        else if(status == "protected-active")
        {
            status = Dap::WalletStatus::ACTIVE_KEY;
        }
        else if(status == "unprotected")
        {
            status = "";
        }
        else
        {
            continue;
        }
        listWallets.insert(walletName, status);
    }
    return std::move(listWallets);
}

/// Make transaction
QVariant DapCommandList::createTransaction(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString wallet_name = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString address = paramsMap.value(Dap::KeysParam::ADDR).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    auto command = QString("tx_create -net %1 -from_wallet %2 -to_addr %3 -token %4 -value %5 -fee %6 ")
                       .arg(net) // net
                       .arg(wallet_name) // wallet name
                       .arg(address) // address
                       .arg(token) // token
                       .arg(value) // value
                       .arg(fee); // commission
    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::srvStakeDelegate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString wallet_name = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString cert_name = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    ///srv_stake delegate {[-cert <pub_cert_name> | {-pkey <pkey_hash> | -pkey_full <pkey>}-sign_type <sign_type>]
    /// -value <datoshi> | -order <order_hash>
    /// {[-tax_addr <wallet_addr_for_tax_collecting>]
    ///  | -cert <priv_cert_name> [-node_addr <for_validator_node>]}}
    ///  -net <net_name> -w <wallet_name> -fee <value>

    auto command = QString("srv_stake delegate -cert %1 -net %2 -w %3 -value %4 -fee %5")
                       .arg(cert_name) // cert name
                       .arg(net) // network
                       .arg(wallet_name) // wallet_name
                       .arg(value) // value
                       .arg(fee); // fee

    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::srvStakeInvalidate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();

    auto command = QString("srv_stake invalidate -net %1 -tx %2 -w %3 -fee %4")
                       .arg(net) // network
                       .arg(hash) // hash
                       .arg(waletName) // wallet_name
                       .arg(fee); // fee

    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::createJsonTransaction(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("tx_create_json -json %1")
                       .arg(params[0]); // path

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Displays the current net status
QVariant DapCommandList::getNetworkStateCommand(const QString &net, const QString& nodeMode)
{
    if(net.isEmpty())
    {
        qWarning() << "getNetworkState() net name is empty";
        return QString();
    }
    auto command = QString("net -net %1 get status").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// Displays the current net status
QVariant DapCommandList::getNetworkIdCommand(const QString &net)
{
    if(net.isEmpty())
    {
        qWarning() << "getNetworkId() net name is empty";
        return QString();
    }
    auto command = QString("net -net %1 get id").arg(net);

    return requestToNode(command, Dap::RequestType::CLI);
}

NetworkSpace::NetworkStatus DapCommandList::getNetworkState(const QString &net, QString &error, const QString &nodeMode)
{
    NetworkSpace::NetworkStatus result;

    if(net.isEmpty())
    {
        error = "Argument of network is empty";
        return result;
    }

    auto respondCommand = getNetworkStateCommand(net, nodeMode);
    auto respond = getJsonResult(respondCommand, "net get status");

    if(respond.result.isNull())
    {
        error = "Error." + getError(respond.error);
        return result;
    }

    auto resultObj = respond.result.toArray()[0].toObject();

    if(!resultObj.contains("status"))
    {
        error = "Error." + getError(respond.result);
        return result;
    }

    auto checkContains = [](const QJsonObject& obj, const QString& key) -> bool
    {
        if(!obj.contains(key))
        {
            qWarning() << QString("There are problems in the output. The parameter with the key '%1' was not found in the response.").arg(key);
            return false;
        }
        else
        {
            return true;
        }
    };

    auto getChainPercent = [](const QJsonObject& obj, const QString& chain) -> double
    {
        double chainPercent = 0.0;
        QJsonObject chainObj = obj[chain].toObject();
        if(chainObj.contains("status"))
        {
            QString status = chainObj["status"].toString();
            if(status == "synced")
            {
                chainPercent = 100.0;
            }
            else if(status == "not synced")
            {
                chainPercent = 0.0;
            }
            else
            {
                if(chainObj.contains("percent"))
                {
                    bool ok;
                    QString percntStr = chainObj["percent"].toString();
                    percntStr = percntStr.remove("%").trimmed();
                    chainPercent = percntStr.toDouble(&ok);
                    if(!ok)
                    {
                        qDebug() << "Value of 'percent' is not a number:" << percntStr;
                    }
                }
                else
                {
                    qDebug() << "No have key 'percent' in the chain:" << chain;
                }
            }
        }
        else
        {
            qDebug() << "No have key of chain with name:" << chain;
        }
        return chainPercent;
    };

    auto statusObj = resultObj["status"].toObject();

    if(checkContains(statusObj, "net"))
    {
        result.network = statusObj["net"].toString();
    }
    if(checkContains(statusObj, "current_addr"))
    {
        result.currentAddress = statusObj["current_addr"].toString();
    }
    if(checkContains(statusObj, "links"))
    {
        auto linksObj = statusObj["links"].toObject();
        if(checkContains(linksObj, "active")) result.activeLinks =  QString::number(linksObj["active"].toInt());
        if(checkContains(linksObj, "required")) result.totalLinks = QString::number(linksObj["required"].toInt());
    }
    if(checkContains(statusObj, "states"))
    {
        auto statesObj = statusObj["states"].toObject();
        if(checkContains(statesObj, "current")) result.currantState = statesObj["current"].toString();
        if(checkContains(statesObj, "target")) result.targetState = statesObj["target"].toString();
    }
    if(checkContains(statusObj, "processed"))
    {
        double summPercent = 0.0;

        auto syncObj = statusObj["processed"].toObject();
        if(checkContains(syncObj, "main") && checkContains(syncObj, "zerochain"))
        {
            double mainPercent = getChainPercent(syncObj, "main");
            double zeroPercent = getChainPercent(syncObj, "zerochain");
            summPercent = mainPercent * 0.45 + zeroPercent * 0.45;
        }
        else
        {
            qDebug() << "No have keys with name of chains";
        }

        result.syncPercent = QString::number(static_cast<int>(std::round(summPercent)));
    }

    if(result.targetState.isEmpty() ||
        result.currantState.isEmpty() ||
        result.currentAddress.isEmpty() ||
        result.network.isEmpty())
    {
        error = "There are problems in the output";
        qWarning() << error;
    }

    return result;
}

/// Display information of wallet
QVariant DapCommandList::getWalletInfoCommand(const QString &net,const QString &walletName, const QString &walletAddr, const QString &nodeUrl)
{
    QString command;
    if(walletAddr.isEmpty())
    {
        command = QString("wallet info -w %1 -net %2").arg(walletName).arg(net);
    }
    else
    {
        command = QString("wallet info -addr %1").arg(walletAddr);
    }
    auto respondInfo = requestToNode(command, Dap::RequestType::JSON, nodeUrl);
    if(respondInfo.isNull())
    {
        return QVariant();
    }
    auto resultJson = getJsonResult(respondInfo, "wallet info");

    if(resultJson.result.isNull() || !resultJson.result.isArray()
        || !resultJson.result.toArray().first().isArray() || !resultJson.result.toArray().first().toArray().first().isObject())
    {
        qWarning() << "[DapCommandList] [getWalletInfoCommand] the node output has been changed.";
        return QVariant();
    }
    auto result = resultJson.result.toArray().first().toArray().first().toObject();

    QJsonDocument resultDoc(result);
    return resultDoc.toVariant();
}

DapWalletSpace::WalletInfoType DapCommandList::getWalletInfo(const QString &net, const QString &walletName, const QString &walletAddr, const QString& nodeUrl)
{
    DapWalletSpace::WalletInfoType result;
    DapWalletSpace::BalanceType token;

    auto request = getWalletInfoCommand(net, walletName, walletAddr, nodeUrl).toJsonObject();

    result.walletName = request["nwallet"].toString();
    result.address = request["addr"].toString();
    result.networkName = request["network"].toString();

    auto tokensArray = request["tokens"].toArray();
    for(auto item: tokensArray)
    {
        QJsonObject obj = item.toObject();
        token.coins = obj["coins"].toString();
        token.datoshi = obj["datoshi"].toString();
        auto tokenObj = obj["token"].toObject();
        if(tokenObj.contains("ticker"))
        {
            token.token = tokenObj["ticker"].toString();
        }
        else
        {
            qWarning() << "The ticker was not found";
        }
        if(tokenObj.contains("description"))
        {
            token.description = tokenObj["description"].toString();
        }
        else
        {
            qWarning() << "The description was not found";
        }

        if(!token.token.isEmpty() && !token.coins.isEmpty() && !token.datoshi.isEmpty())
        {
            result.tokenList.append(token);
            token.token.clear();
            token.coins.clear();
            token.datoshi.clear();
        }
        else
        {
            qWarning() << "There are problems when parsing tokens";
        }
    }
    return result;
}

/// Transaction history by wallet name
QVariant DapCommandList::getTXHistory(const QString &net, const QString &walletAddr, const QString &nodeMode)
{
    auto command = QString("tx_history -net %1 -addr %2").arg(net).arg(walletAddr);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// Get the exchange orders list within specified net name
QVariant DapCommandList::getXchangeOrdersList(const QString &net, const QString& nodeMode)
{
    if(net.isEmpty())
    {
        qWarning() << "getXchangeOrdersList() net name is empty";
        return QString();
    }
    auto command = QString("srv_xchange orders -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// List of all token pairs
QVariant DapCommandList::getXchangeTokenPairsList(const QString &net, const QString& nodeMode)
{
    if(net.isEmpty())
    {
        qWarning() << "getXchangeTokenPairsList() net name is empty";
        return QString();
    }
    auto command = QString("srv_xchange token_pair -net %1 list all")
                       .arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// Get average rate for token pair
QPair<qint64, QString> DapCommandList::getXchangeAverage(const QVariant &args)
{
    auto nodeAverage = getXchangeAverageCommand(args);

    auto resultStruct = getJsonResult(nodeAverage, "getXchangeAverage current rate");

    QPair<qint64, QString> resultPair{0, "0.0"} ;
    auto result = resultStruct.result;
    if(result.isNull())
    {
        // qWarning() << "";
        return resultPair;
    }
    QJsonArray level1 = result.toArray();

    if(level1.isEmpty())
    {
        return resultPair;
    }

    QJsonObject pairObject = level1[0].toObject();
    if(pairObject.isEmpty())
    {
        return resultPair;
    }

    if(pairObject.contains("errors"))
    {
        return resultPair;
    }
    if(!pairObject.contains("Last rate") || !pairObject.contains("Last rate time"))
    {
        qWarning() << "[getXchangeAverage] Either the structure or the names of the keys have changed.";
        return resultPair;
    }
    QDateTime date = QDateTime::fromString(pairObject["Last rate time"].toString(), Qt::RFC2822Date).toLocalTime();
    date.setTimeSpec(Qt::LocalTime);
    qint64 dateToSecs = date.toSecsSinceEpoch();
    resultPair.first = dateToSecs;
    resultPair.second = pairObject["Last rate"].toString();
    return resultPair;
}

QVariant DapCommandList::getXchangeAverageCommand(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString nodeMode = params.value(3);

    auto command = QString("srv_xchange token_pair -net %1 rate average"
                           " -token_from %3 -token_to %2")
                       .arg(params[0]) // net
                       .arg(params[1]) // token to
                       .arg(params[2]); // token from

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// Print rate history for token pair
QVariant DapCommandList::getXchangeHistory(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("srv_xchange token_pair -net %1 rate history"
                           " -token_from %3 -token_to %2")
                       .arg(params[0]) // net
                       .arg(params[1]) // token from
                       .arg(params[2]); // token to

    return requestToNode(command, Dap::RequestType::JSON, params[3]);
}

/// List of exchange transactions
QVariant DapCommandList::getXchangeList(const QVariant &args)
{
    QVariantMap params = args.toMap();

    auto command = QString("srv_xchange tx_list -net %1")
                       .arg(params[Dap::KeysParam::NETWORK_NAME].toString()); // net

    if(QString address = params.value(Dap::KeysParam::WALLET_ADDRESS).toString(); !address.isEmpty())
        command += QString(" -addr %1 ")
                       .arg(address); // address
    QString nodeMode = params[Dap::KeysParam::NODE_MODE_KEY].toString();
    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

/// Proc mempool entrie with specified hash for selected chain network
QVariant DapCommandList::mempoolProcess(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("mempool_proc -net %1 -chain %2")
                       .arg(params[0]) // net
                       .arg(params[1]); // chain

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Find and establish links and stay online
QVariant DapCommandList::networkGoTo(const QVariant &args)
{
    QStringList params = args.toStringList();

//    QString target = params[1] == "true" ? "online" : "offline";

    auto command = QString("net -net %1 go %2")
                       .arg(params[0]) // net
                       .arg(params[1]);

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Find and establish links and stay online
QVariant DapCommandList::networkSingleSync(const QString &net)
{
    auto command = QString("net -net %1 go sync")
                       .arg(net);

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Stop application and exit
void DapCommandList::restartNode()
{
    auto command = QString("exit");
    requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::delNode(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("node del -net %1")
                       .arg(params[0]) // net
                       .arg(params[1]) // addr node
                       ;

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::addNodeCommand(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    auto command = QString("node add -net %1")
                       .arg(net);              // net

    if(paramsMap.contains(Dap::KeysParam::PORT))
    {
        command += QString(" -port %1").arg(paramsMap.value(Dap::KeysParam::PORT).toString());// port
    }

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Delete chain files or global database
QVariant DapCommandList::removeChainsOrGdb(const QVariant &args)
{
    QString flag = args.toStringList().first();

    QString command;
    QString result;

    if(flag == "chains")
    {
        command = QString("remove -chains -all");
        result = requestToNode(command, Dap::RequestType::CLI).toString();
    }
    else if(flag == "gdb")
    {
        command = QString("remove -gdb");
        result = requestToNode(command, Dap::RequestType::CLI).toString();
    }
    else
    {
        command = QString("remove -chains -all");
        result = requestToNode(command, Dap::RequestType::CLI).toString();

        result += "\n";

        command = QString("remove -gdb");
        result += requestToNode(command, Dap::RequestType::CLI).toString();
    }

    return result;
}

/// Token declaration
QVariant DapCommandList::tokenDecl(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("token_decl -net %1 -token %2 -total_supply %3 -certs %4 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20")
                       .arg(params[1]) // net
                       .arg(params[2]) // name
                       .arg(params[0]) // supply
                       .arg(params[3]); // cert

    return requestToNode(command, Dap::RequestType::CLI);
}

// Не проверено
/// Token emission
QVariant DapCommandList::tokenEmission(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString command = QString("token_emit -net %1 -addr %2 -token %3 -certs %4 -emission_value %5")
                          .arg(params[2]) // net
                          .arg(params[1]) // addr
                          .arg(params[3]) // name
                          .arg(params[4]) // cert
                          .arg(params[0]); // amount

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Return software version
QString DapCommandList::getVersion(const QString &nodeMode)
{
    auto command = QString("version");

    auto resultJson = requestToNode(command, Dap::RequestType::JSON, nodeMode);
    auto resultStruct = getJsonResult(resultJson, "getVersion get list");

    auto result = resultStruct.result;
    if(result.isNull())
    {
        qWarning() << "[getVersion] The result block is empty, possibly an error.";
        return "";
    }
    if(!result.isArray())
    {
        qWarning() << "[getVersion] the output is not a list.";
        return "";
    }
    auto arrayRespond = result.toArray();
    if(arrayRespond.isEmpty())
    {
        qWarning() << "[getVersion] array is empty.";
        return "";
    }
    auto object = arrayRespond[0].toObject();
    if(object.contains("status"))
    {
        QString status = object.value("status").toString().trimmed();
        QStringList list = status.split(" ");
        if(!list.isEmpty())
        {
            return list.back();
        }
    }
    return "";
}

QVariant DapCommandList::nodeDumpCommand(const QString &net)
{
    auto command = QString("node dump -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::nodeListCommand(const QString &net)
{
    auto command = QString("node list -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::CLI);
}

/// Activate or deactivate wallet
QVariant DapCommandList::walletActivateOrDeactivate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    QString target = paramsMap[Dap::CommandParamKeys::COMMAND_KEY].toString();
    QString name   = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString pass   = paramsMap[Dap::JsonKeys::PASSWORD].toString();
    QString ttl    = paramsMap[Dap::JsonKeys::TTL].toString();
    QString nodeUrl= paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    bool activate = target == "activate";
    QString password = activate == true ? QString(" -password %1").arg(pass) : "";

    auto command = QString("wallet %1 -w %2%3")
                       .arg(target) // "activate" or "deactivate"
                       .arg(name) // name wallet
                       .arg(password); // password

    if(activate) command += QString(" -ttl %1").arg(ttl);

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

/// Create a new order and tx with specified amount of datoshi to exchange with specified rate (buy / sell)
/// srv_xchange order create -net <net_name> -token_sell <token_ticker> -token_buy <token_ticker> -w <wallet_name> -value <value> -rate <value> -fee <value>
QVariant DapCommandList::xchangeOrderCreate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token_sell = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString token_buy = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString rate = paramsMap.value(Dap::KeysParam::RATE).toString();

    auto command = QString("srv_xchange order create -net %1 -token_sell %2 -token_buy %3 -w %4 -value %5 -rate %6 -fee %7")
                       .arg(net) // net
                       .arg(token_sell) // token sell
                       .arg(token_buy) // token buy
                       .arg(waletName) // wallet name
                       .arg(amount) // amount
                       .arg(rate) // rate
                       .arg(fee);// fee

    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::txCondCreate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString srv_uid = paramsMap.value(Dap::KeysParam::SRV_UID).toString();

    auto command = QString("tx_cond_create -net %1 -token %2 -w %3 -cert %4 -value %5 -fee %6 -unit %7 -srv_uid %8")
                       .arg(net) // net
                       .arg(token) // token
                       .arg(waletName) // wallet name
                       .arg(cert) // cert
                       .arg(value) // value
                       .arg(fee) // fee
                       .arg(unit) // unit
                       .arg(srv_uid);// srv uid

    return requestToNode(command,Dap::RequestType::JSON);
}

QVariant DapCommandList::stakeLockHold(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString timeStaking = paramsMap.value(Dap::KeysParam::TIME_STAKING).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString reinvest = paramsMap.value(Dap::KeysParam::REINVEST).toString();

    QString command = QString("stake_lock hold -net %1 -w %2 -time_staking %3 -token %4 -value %5 -reinvest %6 -fee %7")
                        .arg(net) // net
                        .arg(waletName) // wallet
                        .arg(timeStaking) // time
                        .arg(token) // token
                        .arg(value) // value
                        .arg(reinvest) // reinvest
                        .arg(fee); // fee

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::stakeLockTake(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();

    QString command = QString("stake_lock take -net %1 -w %2 -tx %3 -fee %4")
                        .arg(net) // net
                        .arg(waletName) // wallet
                        .arg(hash) // hash
                        .arg(fee); // fee

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::historyInfoByHash(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString command = QString("tx_history -net %1 -tx %2")
                        .arg(params[0]) // net
                        .arg(params[1]); // tx

    return requestToNode(command, Dap::RequestType::JSON);
}

/// Exchange tokens with specified order within specified net name. Specify how many datoshies to sell with rate specified by order
///srv_xchange purchase -order <order hash> -net <net_name> -w <wallet_name> -value <value> -fee <value>
QVariant DapCommandList::xchangeOrderPurchase(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();

    auto command = QString("srv_xchange purchase -order %1 -net %2 -w %3 -value %4 -fee %5")
                       .arg(hash) // order hash
                       .arg(net) // net
                       .arg(waletName) // wallet name
                       .arg(amount) // value
                       .arg(fee);// fee

    return requestToNode(command, Dap::RequestType::JSON);
}

/// Remove order with specified order hash in specified net name
QVariant DapCommandList::xchangeOrderRemove(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto command = QString("srv_xchange order remove -net %1 -order %2 -w %3 -fee %4")
                       .arg(net) // net
                       .arg(hash) // hash
                       .arg(waletName) // wallet
                       .arg(fee); // fee
    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

/// List mempool (entries or transaction) for (selected chain network or wallet)
QVariant DapCommandList::getListMempool(const QString &net, const QString &addr, const QString &chain, const QString &nodeMode)
{
    auto command = QString("mempool list -net %1")
                       .arg(net);

    if(!addr.isEmpty())
        command += QString(" -addr %1").arg(addr);
    if(!chain.isEmpty())
        command += QString(" -chain %1").arg(chain);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

QVariant DapCommandList::getMempoolHashInfo(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    auto nodeURL = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    if(net.isEmpty() || hash.isEmpty())
    {
        qWarning() << "Not arguments";
        return {};
    }
    auto command = QString("mempool check -net %1 -datum %2")
                       .arg(net, hash);

    return requestToNode(command, Dap::RequestType::JSON, nodeURL);
}

QVariant DapCommandList::createVPNOrder(const QVariant &args)
{
    QStringList params = args.toStringList();
    auto command = QString("net_srv");
    QString tmpParam;
    if(getParamForPairList(params, "network", tmpParam)) command += QString(" -net %1 order create").arg(tmpParam);
    else return QString("The network parameter was not found.");

    if(getParamForPairList(params, "direction", tmpParam)) command += QString(" -direction %1").arg(tmpParam);
    else return QString("The direction parameter was not found.");

    if(getParamForPairList(params, "srv_uid", tmpParam)) command += QString(" -srv_uid %1").arg(tmpParam);
    else return QString("The srv_uid parameter was not found.");

    if(getParamForPairList(params, "price", tmpParam)) command += QString(" -price %1").arg(tmpParam);
    else return QString("The price parameter was not found.");

    if(getParamForPairList(params, "price_unit", tmpParam)) command += QString(" -price_unit %1").arg(tmpParam);
    else return QString("The price_unit parameter was not found.");

    if(getParamForPairList(params, "price_token", tmpParam)) command += QString(" -price_token %1").arg(tmpParam);
    else return QString("The price_token parameter was not found.");

    if(getParamForPairList(params, "units", tmpParam)) command += QString(" -units %1").arg(tmpParam);
    else return QString("The units parameter was not found.");

    if(getParamForPairList(params, "cert", tmpParam)) command += QString(" -cert %1").arg(tmpParam);
    else return QString("The cert parameter was not found.");

    if(getParamForPairList(params, "region", tmpParam)) command += QString(" -region %1").arg(tmpParam);

    if(getParamForPairList(params, "continent", tmpParam)) command += QString(" -continent %1").arg(tmpParam);

    if(getParamForPairList(params, "node_addr", tmpParam)) command += QString(" -node_addr %1").arg(tmpParam);

    if(getParamForPairList(params, "tx_cond", tmpParam)) command += QString(" -tx_cond %1").arg(tmpParam);

    if(getParamForPairList(params, "expires", tmpParam)) command += QString(" -expires %1").arg(tmpParam);

    if(getParamForPairList(params, "ext", tmpParam)) command += QString(" -ext %1").arg(tmpParam);

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::createStakeOrder(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    auto cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto command = QString("srv_stake order create -net %1 -value %2 -cert %3")
                       .arg(net)   // network
                       .arg(fee)   // value
                       .arg(cert);  // cert

    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::createOrderValidator(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto valMin = paramsMap.value(Dap::KeysParam::VALUE_MIN).toString();
    auto valMax = paramsMap.value(Dap::KeysParam::VALUE_MIN).toString();
    auto tax = paramsMap.value(Dap::KeysParam::TAX).toString();
    auto certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto command = QString("srv_stake order create validator -net %1 -value_min %2 -value_max %3 -tax %4 -cert %5")
                       .arg(net)   // network
                       .arg(valMin)   // minimum_stake_value
                       .arg(valMax)   // maximum_stake_value
                       .arg(tax)   // percent
                       .arg(certName);  // cert

    return requestToNode(command, Dap::RequestType::JSON);
}

QVariant DapCommandList::createOrderStaker(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    auto walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    auto value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    auto tax = paramsMap.value(Dap::KeysParam::TAX).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    auto command = QString("srv_stake order create staker -net %1 -w %2 -value %3 -fee %4 -tax %5")
                       .arg(net)   // network
                       .arg(walletName)   // wallet name
                       .arg(value)   // value
                       .arg(fee)   // value fee validator
                       .arg(tax);  // tax

    if(paramsMap.contains(Dap::KeysParam::ADDR))
    {
        command.append(QString(" -addr %1").arg(paramsMap.value(Dap::KeysParam::ADDR).toString()));
    }

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

QVariant DapCommandList::getListKeysCommand(const QString &net, const QString &nodeMode)
{
    QString command = QString("srv_stake list keys -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeMode);
}

QVariant DapCommandList::getListChains()
{
    auto command = QString("net list chains");

    return requestToNode(command, Dap::RequestType::CLI);
}

QVariant DapCommandList::votingCreate(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString question = paramsMap.value(Dap::KeysParam::QUESTION).toString();
    QString voteOption = paramsMap.value(Dap::KeysParam::VOTE_OPTIONS).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto command = QString("voting create -net %1 -w %2 -question %3 -options %4 -fee %5")
                       .arg(net, waletName, question, voteOption, fee);

    if(paramsMap.contains(Dap::KeysParam::EXPIRE))
    {
        QString val = paramsMap.value(Dap::KeysParam::EXPIRE).toString();
        command += QString(" -expire %1").arg(val);
    }
    if(paramsMap.contains(Dap::KeysParam::MAX_VOTES_COUNT))
    {
        QString val = paramsMap.value(Dap::KeysParam::MAX_VOTES_COUNT).toString();
        command += QString(" -max_votes_count %1").arg(val);
    }
    if(paramsMap.contains(Dap::KeysParam::DELEGATED_KEY_REQUIRED))
    {
        command += QString(" -delegated_key_required ");
    }
    if(paramsMap.contains(Dap::KeysParam::VOTE_CHANGING_ALLOWED))
    {
        command += QString(" -vote_changing_allowed");
    }

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

QVariant DapCommandList::votingVote(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();

    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString optionIdx = paramsMap.value(Dap::KeysParam::OPTION_IDX).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto command = QString("voting vote -net %1 -w %2 -hash %3 -option_idx %4 -fee %5")
                       .arg(net, waletName, hash, optionIdx, fee);
    if(paramsMap.contains(Dap::KeysParam::CERT_NAME))
    {
        QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
        command += QString(" -cert %1").arg(cert);
    }
    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

QVariant DapCommandList::votingList(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(net.isEmpty())
    {
        return {};
    }
    auto command = QString("voting list -net %1").arg(net);

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

QVariant DapCommandList::votingDump(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    QString nodeMode = DapCommandList::getNodeMode(args);
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    if(hash.isEmpty() || net.isEmpty())
    {
        return {};
    }
    auto command = QString("voting dump -net %1 -hash %2").arg(net, hash);

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

/// Send a response to the client
QVariant DapCommandList::runCmd(const QVariant &args)
{
    QStringList params = args.toStringList();
    auto paramsMap = args.toMap();
    QString command = paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString();
    QString nodeMode = getNodeMode(params);

    QString nodeUrl;
    if(nodeMode == Dap::NodeMode::LOCAL_MODE)
    {
        nodeUrl = Dap::NodeMode::LOCAL_MODE;
    }
    else if(paramsMap.contains(Dap::KeysParam::NODE_URL))
    {
        nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    }
    else
    {
        nodeUrl = QString::fromStdString(DapNodeMode::getRPCAddress());
    }

    QString result;

    if (paramsMap.value(Dap::KeysParam::CONSOLE_MODE_KEY).toInt() > 0)
    {
        result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(command.toStdString(), true));
    } //cli
    else
    {
        result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->toolCommand(command.toStdString()));
    }//tool


    return result;
}

QVariant DapCommandList::requestToNodeJSON(QString cmd, const QString& nodeUrl)
{
    QJsonParseError jsonError;
    QByteArray byteArray = cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(cmd.toStdString(), true).c_str();
    QString jsonString = QString::fromUtf8(byteArray);

    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);
    return QVariant(jsonDoc);
}

QVariant DapCommandList::requestToNodeCLI(QString cmd, const QString& nodeUrl)
{
    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(cmd.toStdString(), false));
}

QVariant DapCommandList::requestToNode(const QString& cmd, Dap::RequestType type, const QString& nodeMode)
{
    QString nodeUrl;
    if(nodeMode == Dap::NodeMode::LIGHT_MODE || nodeMode == Dap::NodeMode::REMOTE_MODE)
    {
        nodeUrl = DapNodeMode::getNodeUrl();
    }
    else
    {
        nodeUrl = nodeMode;
    }
    return type == Dap::RequestType::CLI ? requestToNodeCLI(cmd, nodeUrl) : requestToNodeJSON(cmd, nodeUrl);
}

Dap::JsonCommandsRespond DapCommandList::getJsonResult(const QVariant& resultVar, const QString& command)
{
    Dap::JsonCommandsRespond respond;
    QJsonDocument resultDocument = resultVar.toJsonDocument();
    if(resultDocument.isNull())
    {
        qWarning() << "Couldn't get JsonDocument (" << command << ")";
        return {};
    }
    QJsonObject resultObject = resultDocument.object();
    QString error{""};
    if(resultObject[Dap::RESULT_TEXT_JSON].toArray().first().toObject().contains(Dap::ERROR_TEXT_JSON))
    {
        auto errorObjectArray = resultObject[Dap::RESULT_TEXT_JSON].toArray().first().toObject()[Dap::ERROR_TEXT_JSON].toArray().first().toObject();
        if(!errorObjectArray.isEmpty())
        {
            QString errorCode{""};
            QString errorMessage{""};

            QString resultError{""};

            if(errorObjectArray.contains("code"))
            {
                errorCode = errorObjectArray["code"].toString();
                resultError = resultError + " Code: " + errorCode;
            }
            else
            {
                qWarning() << "[DapCommandList] [getJsonResult] Changed the error output for command --"
                           << command << "-- The -code- element was not found";
            }

            if(errorObjectArray.contains("message"))
            {
                errorMessage = QString::number(errorObjectArray["message"].toInt());
                resultError = resultError + " Message: " + errorMessage;
            }
            else
            {
                qWarning() << "[DapCommandList] [getJsonResult] Changed the error output for command --"
                           << command << "-- The -message- element was not found";
            }

            if(resultError.isEmpty())
            {
                error = "There have been changes in the responses from the node.";
                qWarning() << "[DapCommandList] [getJsonResult] Changed the error output for command --"
                           << command << "-- The null element does not contain the error element.";
            }
            else
            {
                error = resultError;
            }
        }
        else
        {
            error = "There have been changes in the responses from the node.";
            qWarning() << "[DapCommandList] [getJsonResult] Changed the error output for command --"
                       << command << "-- The array is empty.";
        }
    }
    respond.result = resultObject[Dap::RESULT_TEXT_JSON];
    respond.error = error;
    return respond;
}

bool DapCommandList::getParamForPairList(const QStringList& list, const QString& paramName, QString& param)
{
    if(list.contains(paramName))
    {
        int index = list.indexOf(paramName);
        if(list.size() < index + 2)
        {
            qWarning() << "A parameter may have been omitted: " << paramName;
            param.clear();
            return false;
        }
        if(!list[index+1].isEmpty())
        {
            param = list[index+1];
            return true;
        }
    }
    return false;
}

QString DapCommandList::getNodeMode(const QVariant &params)
{
    QString result = Dap::NodeMode::LOCAL_MODE;
    if(params.isNull())
    {
        return result;
    }
    QVariantMap paramsMap = params.toMap();
    if(paramsMap.contains(Dap::KeysParam::NODE_MODE_KEY))
    {
        return paramsMap[Dap::KeysParam::NODE_MODE_KEY].toString();
    }
    return result;
}

QString DapCommandList::getError(const QJsonValue &json)
{
    if(json.isArray() && json.toArray().first().isObject())
    {
        auto errObj = json.toArray()[0].toObject();
        if(!errObj.contains("error")) return QString();
        auto errMsg = errObj["error"].toObject();
        if(!errMsg.contains("message")) return QString();
        return errMsg["message"].toString();
    }
    return QString();
}

bool DapCommandList::testJsonBlock(bool expression, const QString& message, const QString& commentForLog)
{
    if(expression)
    {
        qWarning() << QString("[%1] The output of the node has changed or some kind of error has occurred.(%2)").arg(commentForLog).arg(message);
        return false;
    }
    return true;
}
