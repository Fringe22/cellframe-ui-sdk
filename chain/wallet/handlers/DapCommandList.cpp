#include "DapCommandList.h"
#include <QRegExp>
#include <QRegularExpression>
#include "dap_app_cli.h"

#ifdef Q_OS_ANDROID
#include <QtAndroid>
#include <QAndroidJniObject>
#include <QAndroidJniEnvironment>
#include "dap_app_cli.h"
#endif

DapCommandList::DapCommandList(QObject *parent)
    :QObject(parent)
{

}

/// List all networks or list all chains in selected network
QStringList DapCommandList::getListNetworks()
{
    auto command = QString("%1 net list").arg(CLI_PATH);

    QStringList listNetworks;
    QString result = requestToNode(command);

    if (!result.contains("Socket connection err") &&
        result.contains("networks:"))
    {
        auto list = result.split('\n');
        for(int i = 0; i < list.size(); i++)
        {
            if(list[i].contains("networks:"))
            {
                auto nets = list[i+1].split(',');
                for(auto net: nets)
                {
                    listNetworks.append(net.trimmed());
                }
            }
        }
    }
    else
        qWarning() << "Net list ERROR! Result:" << result;

    return listNetworks;
}

/// Create new wallet
QString DapCommandList::addWallet(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 wallet new -w %2 -sign %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // sign

    if (!params[2].isEmpty())
        command += " -restore "+params[2];

    if(!params[3].isEmpty())
        command += " -password "+params[3];

    return requestToNode(command);
}

/// Create password for wallet
QString DapCommandList::createPassForWallet(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 wallet convert -w %2 -password %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // password

    return requestToNode(command);
}

/// Displays the current fee
QString DapCommandList::getFeeComand(const QString &net)
{
    auto command = QString("%1 net -net %2 get fee").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

NetworkSpace::FeeInfoStruct DapCommandList::getFee(const QString &net)
{
    auto respond = getFeeComand(net);
    NetworkSpace::FeeInfoStruct result;

    auto list = respond.split("\n");

    const QString NET_TEXT = "network:";
    const QString MIN_TEXT = "min:";
    const QString MAX_TEXT = "max:";
    const QString AVEREGE_TEXT = "average:";
    const QString MEDIAN_TEXT = "median:";
    const QString VALIDATOR_TEXT = "validators:";

    auto getValue = [](QString& str) -> QString
    {
        auto tmpList = str.trimmed().split(":");
        if(tmpList.size() != 2)
        {
            qWarning() << "There are problems in the output. string: " << str;
            return QString();
        }
        return tmpList[1].trimmed();
    };

    bool isValidator = false;

    for(int i = 0; i < list.size(); i++)
    {
        if(!isValidator)
        {
            if(list[i].contains(VALIDATOR_TEXT))
            {
                isValidator = true;
            }
            else if(list[i].contains("coins:"))
            {
                result.netCoins = getValue(list[i]);
            }
            else if(list[i].contains("balance:"))
            {
                result.netDatoshi = getValue(list[i]);
            }
            else if(list[i].contains("ticker:"))
            {
                result.netTicker = getValue(list[i]);
            }
            else if(list[i].contains("addr:"))
            {
                result.netAddr = getValue(list[i]);
            }
        }
        else
        {
            if(list[i].contains("token:"))
            {
                result.valTicker = getValue(list[i]);
            }
            else if(list[i].contains(MIN_TEXT) || list[i].contains(MAX_TEXT)
                       || list[i].contains(AVEREGE_TEXT) || list[i].contains(MEDIAN_TEXT))
            {
                QString head = list[i].split(":")[0].trimmed();
                NetworkSpace::ValidatorItem item;
                i++;
                if(list[i].contains("coin:"))
                {
                    item.coin = getValue(list[i]);
                }
                else
                {
                    qWarning() << "There are problems in the output. string: " << list[i];
                    continue;
                }
                i++;
                if(list[i].contains("balance:"))
                {
                    item.datoshi = getValue(list[i]);
                }
                else
                {
                    qWarning() << "There are problems in the output. string: " << list[i];
                    continue;
                }

                result.validatorFeeList.insert(head,item);
            }
        }
    }

    return result;
}

/// Orders list
QString DapCommandList::getListOrders(const QString &net)
{
    auto command = QString("%1 net_srv -net %2 order find").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

/// Ledger information
QString DapCommandList::getListTokensCommand(const QString &net)
{
    auto command = QString("%1 ledger list coins -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

QMap<QString, LadgerSpace::TokensData> DapCommandList::getListTokens(const QString &net)
{
    QString respond = getListTokensCommand(net);

    QMap<QString, LadgerSpace::TokensData> result;

    auto tokensInfo = respond.split("-->");

    for(auto& tokenStr: tokensInfo)
    {
        auto tokenDetailInfoList = tokenStr.split('\n');
        LadgerSpace::TokensData tokenData;
        for( int i = 0; i < tokenDetailInfoList.size(); i++)
        {
            if(tokenDetailInfoList[i].contains("line"))
            {
                LadgerSpace::StatusToken status;
                i++;
                Dap::getValue<LadgerSpace::StatusToken>(status, tokenDetailInfoList[i]);
                i++;
                Dap::getValue<LadgerSpace::StatusToken>(status, tokenDetailInfoList[i]);
                i++;
                Dap::getValue<LadgerSpace::StatusToken>(status, tokenDetailInfoList[i]);
                if(status.hash.isEmpty() || status.signType.isEmpty() || status.bytes.isEmpty())
                {
                    qWarning() << "there are problems with status parsing";
                }
                tokenData.statusList.append(std::move(status));
            }
            Dap::getValue<LadgerSpace::TokensData>(tokenData, tokenDetailInfoList[i]);
        }
        if(!tokenData.tokenName.isEmpty())
        {
            result.insert(tokenData.tokenName,tokenData);
        }
    }

    return result;
}

/// Get request list of wallets
QString DapCommandList::getRequestListWallets() {

    QString command = QString("%1 wallet list").arg(CLI_PATH);

    return requestToNode(std::move(command));
}

/// Get list of wallets
QMap<QString, QString> DapCommandList::getListWallets()
{
    QString request = getRequestListWallets();

    auto list = request.split('\n');
    auto regularWallet = QRegularExpression(R"(Wallet: (\S+).dwallet)");
    auto regularStatus = QRegularExpression(R"(status: (.+))");
    QString walletName;
    QMap<QString, QString> result;
    for(auto& str: list)
    {
        str = str.trimmed();
        if(str.isEmpty())
        {
            continue;
        }

        auto matchWalletName = regularWallet.match(str);
        if(matchWalletName.hasMatch())
        {
            walletName = matchWalletName.captured(1);
            continue;
        }
        if(!walletName.isEmpty())
        {
            auto matchStatus = regularStatus.match(str);
            if(matchStatus.hasMatch())
            {
                QString status = matchStatus.captured(1);
                if(status == "protected-incative")
                {
                    status = "non-Active";
                }
                else if(status == "protected-active")
                {
                    status = "Active";
                }
                else if(status == "unprotected")
                {
                    status = "";
                }
                else
                {
                    continue;
                }
                result.insert(walletName, status);
            }
        }
    }
    return result;
}

/// Make transaction
QString DapCommandList::createTransaction(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 tx_create -net %2 -from_wallet %4 -to_addr %5 -token %6 -value %7 -fee %8 ")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // wallet name
                       .arg(params[2]) // address
                       .arg(params[3]) // token
                       .arg(params[4]) // value
                       .arg(params[5]); // commission

    return requestToNode(command);
}

/// Displays the current net status
QString DapCommandList::getNetworkStateCommand(const QString &net)
{
    if(net.isEmpty())
    {
        qWarning() << "getNetworkState() net name is empty";
        return QString();
    }
    auto command = QString("%1 net -net %2 get status").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

NetworkSpace::NetworkStatus DapCommandList::getNetworkState(const QString &net)
{
    QString respond = getNetworkStateCommand(net);
    NetworkSpace::NetworkStatus result;
    if(respond.isEmpty())
    {
        return result;
    }

    auto getValue = [](const QString& str) ->QString
    {
        auto value = str.trimmed().split(": ");
        if(value.size() != 2)
        {
            qWarning() << "The data output format has changed";
            return QString();
        }
        return value[1].trimmed();
    };
    auto list = respond.split('\n');
    for(auto& str: list)
    {
        if(str.contains("net:"))
        {
            result.network = getValue(str);
        }
        else if(str.contains("current_addr:"))
        {
            result.currentAddress = getValue(str);
        }
        else if(str.contains("active:"))
        {
            result.activeLinks = getValue(str);
        }
        else if(str.contains("total:"))
        {
            result.totalLinks = getValue(str);
        }
        else if(str.contains("current:"))
        {
            result.currantState = getValue(str);
        }
        else if(str.contains("target:"))
        {
            result.targetState = getValue(str);
        }
    }

    if(result.targetState.isEmpty() ||
        result.currantState.isEmpty() ||
        result.totalLinks.isEmpty() ||
        result.activeLinks.isEmpty() ||
        result.currentAddress.isEmpty() ||
        result.network.isEmpty())
    {
        qWarning() << "There are problems in the output";
    }

    return result;
}

/// Display information of wallet
QString DapCommandList::getWalletInfoCommand(const QString &net, const QString &wallet)
{
    if(wallet.isEmpty())
    {
        qWarning() << "getWalletInfo() wallet is empty";
        return QString();
    }
    else if(net.isEmpty())
    {
        qWarning() << "getWalletInfo() net name is empty";
        return QString();
    }

    auto command = QString("%1 wallet info -w %2 -net %3").arg(CLI_PATH).arg(wallet).arg(net);

    return requestToNode(command);
}

DapWalletSpace::WalletInfoType DapCommandList::getWalletInfo(const QString &net, const QString &wallet)
{
    auto request = getWalletInfoCommand(net, wallet);

    DapWalletSpace::WalletInfoType result;

    auto list = request.split('\n');

    DapWalletSpace::BalanceType token;

    auto getValue = [](const QString& str) ->QString
    {
        auto value = str.trimmed().split(": ");
        if(value.size() != 2)
        {
            qWarning() << "The data output format has changed";
            return QString();
        }
        return value[1].trimmed();
    };
    for(auto& str: list)
    {
        if(str.contains("wallet:"))
        {
            result.walletName = getValue(str);
        }
        else if(str.contains("addr:"))
        {
            result.address = getValue(str);
        }
        else if(str.contains("network:"))
        {
            result.networkName = getValue(str);
        }
        else
        {
            if(str.contains("coins:"))
            {
                token.coins = getValue(str);
            }
            else if(str.contains("datoshi:"))
            {
                token.datoshi = getValue(str);
            }
            else if(str.contains("token:"))
            {
                token.token = getValue(str);
            }

            if(!token.token.isEmpty() && !token.coins.isEmpty() && !token.datoshi.isEmpty())
            {
                result.tokenList.append(token);
                token.token.clear();
                token.coins.clear();
                token.datoshi.clear();
            }
        }
    }
    if(!token.token.isEmpty() || !token.coins.isEmpty() || !token.datoshi.isEmpty())
    {
        qWarning() << "There are problems when parsing tokens";
    }
    return result;
}

/// Transaction history by wallet name
QString DapCommandList::getTXHistory(const QString &net, const QString &wallet)
{
    if(wallet.isEmpty())
    {
        qWarning() << "getTXHistory() wallet is empty";
        return QString();
    }
    else if(net.isEmpty())
    {
        qWarning() << "getTXHistory() net name is empty";
        return QString();
    }
    auto command = QString("%1 tx_history -net %2 -w %3").arg(CLI_PATH).arg(net).arg(wallet);

    return requestToNode(command);
}

/// Get the exchange orders list within specified net name
QString DapCommandList::getXchangeOrdersList(const QString &net)
{
    if(net.isEmpty())
    {
        qWarning() << "getXchangeOrdersList() net name is empty";
        return QString();
    }
    auto command = QString("%1 srv_xchange orders -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// List of all token pairs
QString DapCommandList::getXchangeTokenPairsList(const QString &net)
{
    if(net.isEmpty())
    {
        qWarning() << "getXchangeTokenPairsList() net name is empty";
        return QString();
    }
    auto command = QString("%1 srv_xchange token_pair -net %2 list all")
                       .arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Get average rate for token pair
QString DapCommandList::getXchangeAverage(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange token_pair -net %2 rate average"
                           " -token_from %4 -token_to %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token from
                       .arg(params[2]); // token to

    return requestToNode(command);
}

/// Print rate history for token pair
QString DapCommandList::getXchangeHistory(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange token_pair -net %2 rate history"
                           " -token_from %4 -token_to %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token from
                       .arg(params[2]); // token to
    if(params.size() > 3)
    {
        if(!(params[3].isEmpty() && params[4].isEmpty()))
            command += QString(" -time_from %1 -time_to %2")
                           .arg(params[3]) // time from
                           .arg(params[4]); // time to
    }


    return requestToNode(command);
}

/// List of exchange transactions
QString DapCommandList::getXchangeList(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange tx_list -net %2")
                       .arg(CLI_PATH)
                       .arg(params[1]); // net

    if(params[0] == "GetOrdersPrivate")
        command += QString(" -addr %1 ")
                       .arg(params[2]); // address
    if(params.size() > 3)
    {
        if(!(params[3].isEmpty() && params[4].isEmpty()))
            command += QString(" -time_from %1 -time_to %2")
                           .arg(params[3]) // time from
                           .arg(params[4]); // time to
    }
    return requestToNode(command);
}

// Не проверено
/// Proc mempool entrie with specified hash for selected chain network
QString DapCommandList::mempoolProcess(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 mempool_proc -net %2 -chain %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]); // chain

    return requestToNode(command);
}

/// Find and establish links and stay online
QString DapCommandList::networkGoTo(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString target = params[1] == "true" ? "online" : "offline";

    auto command = QString("%1 net -net %2 go %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(target);

    return requestToNode(command);
}

/// Find and establish links and stay online
QString DapCommandList::networkSingleSync(const QString &net)
{
    auto command = QString("%1 net -net %2 go sync")
                       .arg(CLI_PATH)
                       .arg(net);

    return requestToNode(command);
}

/// Stop application and exit
void DapCommandList::restartNode() {

    auto command = QString("%1 exit").arg(CLI_PATH);

    requestToNode(command);
}

/// Delete chain files or global database
QString DapCommandList::removeChainsOrGdb(const QVariant &args)
{
    QString flag = args.toStringList().first();

    QString command;
    QString result;

    if(flag == "chains")
    {
        command = QString("%1 remove -chains -all").arg(CLI_PATH);
        result = requestToNode(command);
    }
    else if(flag == "gdb")
    {
        command = QString("%1 remove -gdb").arg(CLI_PATH);
        result = requestToNode(command);
    }
    else
    {
        command = QString("%1 remove -chains -all").arg(CLI_PATH);
        result = requestToNode(command);

        result += "\n";

        command = QString("%1 remove -gdb").arg(CLI_PATH);
        result += requestToNode(command);
    }

    return result;
}

/// Send a response to the client
QString DapCommandList::runCmd(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString modePath = params[2].toInt() > 0 ? CLI_PATH : TOOLS_PATH;

    QString command = QString("%1 %2").arg(modePath).arg(params[0]);

    QString result = requestToNode(command);

    if(params[1] == "isConsole")
    {
        if(result.length() > 14000)
        {
            int deleteLen = result.length() - 14000;
            result.remove(0,deleteLen);
        }
    }

    return result;
}

/// Token declaration
QString DapCommandList::tokenDecl(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 token_decl -net %2 -token %3 -total_supply %4 -certs %5 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20")
                       .arg(CLI_PATH)
                       .arg(params[1]) // net
                       .arg(params[2]) // name
                       .arg(params[0]) // supply
                       .arg(params[3]); // cert

    return requestToNode(command);
}

// Не проверено
/// Token emission
QString DapCommandList::tokenEmission(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString command = QString("%1 token_emit -net %2 -addr %3 -token %4 -certs %5 -emission_value %6")
                          .arg(CLI_PATH)
                          .arg(params[2]) // net
                          .arg(params[1]) // addr
                          .arg(params[3]) // name
                          .arg(params[4]) // cert
                          .arg(params[0]); // amount

    return requestToNode(command);
}

/// Return software version
QString DapCommandList::getVersion()
{
    QString command = QString("%1 version").arg(CLI_PATH);

//    return requestToNode(command);

    QString request = requestToNode(command);
    request = request.trimmed();
    QRegularExpression regex(R"(version (\S+))");
    QRegularExpressionMatch match = regex.match(request);
    if(!match.hasMatch())
    {
        qWarning() << "The output of the node version information has changed";
        return {};
    }
    QString version = match.captured(1);
    if(version.isEmpty())
    {
        qWarning() << "Couldn't find out the node version";
        return {};
    }
    return version;
}

/// Activate or deactivate wallet
QString DapCommandList::walletActivateOrDeactivate(const QVariant &args)
{

    QStringList params = args.toStringList();

    bool activate = params[1] == "activate";
    QString target = activate == true ? "activate" : "deactivate";
    QString password = activate == true ? QString(" -password %1").arg(params[2]) : "";

    auto command = QString("%1 wallet %2 -w %3%4")
                       .arg(CLI_PATH)
                       .arg(target) // "activate" or "deactivate"
                       .arg(params[0]) // name wallet
                       .arg(password); // password

    if(activate) command += QString(" -ttl %1").arg(params[3]);

    return requestToNode(command);
}

/// Create a new order and tx with specified amount of datoshi to exchange with specified rate (buy / sell)
/// srv_xchange order create -net <net_name> -token_sell <token_ticker> -token_buy <token_ticker> -w <wallet_name> -value <value> -rate <value> -fee <value>
QString DapCommandList::xchangeOrderCreate(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange order create -net %2 -token_sell %3 -token_buy %4 -w %5 -value %6 -rate %7 -fee %8")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token sell
                       .arg(params[2]) // token buy
                       .arg(params[3]) // wallet name
                       .arg(params[4]) // amount
                       .arg(params[5]) // rate
                       .arg(params[6]);// fee 

    return requestToNode(command);
}

/// Exchange tokens with specified order within specified net name. Specify how many datoshies to sell with rate specified by order
///srv_xchange purchase -order <order hash> -net <net_name> -w <wallet_name> -value <value> -fee <value>
QString DapCommandList::xchangeOrderPurchase(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange purchase -order %2 -net %3 -w %4 -value %5 -fee %6")
                       .arg(CLI_PATH)
                       .arg(params[0]) // order hash
                       .arg(params[1]) // net
                       .arg(params[2]) // wallet name
                       .arg(params[3]) // coins
                       .arg(params[4]);// fee 

    return requestToNode(command);
}

/// Remove order with specified order hash in specified net name
QString DapCommandList::xchangeOrderRemove(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange order remove -net %2 -order %3 -w %4 -fee %5")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // hash
                       .arg(params[2]) // wallet
                       .arg(params[3]); // fee
    return requestToNode(command);
}

/// List mempool (entries or transaction) for (selected chain network or wallet)
QString DapCommandList::getListMempool(const QString &net)
{
    auto command = QString("%1 mempool list -net %2")
                       .arg(CLI_PATH)
                       .arg(net);

    return requestToNode(command);
}

QString DapCommandList::getWalletAddress(const QString &net, const QString &wallet)
{
    auto result = getWalletInfo(net, wallet);

    return result.address;
}

QString DapCommandList::createVPNOrder(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 net_srv -net %2 order create "
                           "-direction %3 "
                           "-srv_uid %4 "
                           "-price %5 "
                           "-price_unit %6 "
                           "-price_token %7 "
                           "-units %8 "
                           "-node_addr %9 "
                           "-cert %10 "
                           "-region %11 "
                           "-continent %12")

                       .arg(CLI_PATH)
                       .arg(params[0])   // network
                       .arg(params[1])   // direction
                       .arg(params[2])   // srv_uid
                       .arg(params[3])   // price
                       .arg(params[4])   // price_unit
                       .arg(params[5])   // price_token
                       .arg(params[6])   // units
                       .arg(params[7])   // node addr
                       .arg(params[8])   // cert
                       .arg(params[9])   // region
                       .arg(params[10]); // continent

    return requestToNode(command);
}

QString DapCommandList::createStakeOrder(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_stake order create -net %2 -value %3 -cert %4")
                       .arg(CLI_PATH)
                       .arg(params[0])   // network
                       .arg(params[1])   // value
                       .arg(params[2]);  // cert

    return requestToNode(command);
}

QString DapCommandList::getListChains()
{
    auto command = QString("%1 net list chains").arg(CLI_PATH);

    return requestToNode(command);
}

QString DapCommandList::requestToNode(QString cmd)
{
#ifdef Q_OS_ANDROID
    qWarning() << "CFG " << g_config;
    return QString(testCall());
    qDebug()<<"JNI check";

    cmd = cmd.remove("/opt/cellframe-node/bin/cellframe-node-cli ");

    QAndroidJniObject cmd_jni = QAndroidJniObject::fromString(cmd);
    jstring myJString = cmd_jni.object<jstring>();

    QAndroidJniObject nodeJniObj("com/CellframeWallet/Node");
    if (!nodeJniObj.isValid())
    {
        qWarning()<<QString("nodeJni not valid!");
        return QString();
    }

    qDebug()<<"JNI: cmd" << cmd_jni.toString();
    if (QtAndroid::androidContext().isValid())
        qDebug()<<"JNI context: " << QtAndroid::androidContext().toString();
    QString res=  nodeJniObj.callObjectMethod("cliCommand",
                                              "(Landroid/content/Context;Ljava/lang/String;)Ljava/lang/String;",
                                              QtAndroid::androidContext().object(), myJString).toString();
    QAndroidJniEnvironment env;
    if (env->ExceptionCheck())
    {
        // Handle exception here.
        qDebug("*** JNI exception ***");
        env->ExceptionDescribe();
        env->ExceptionClear();
        return QString();
    }
    else
    {
        qDebug()<<"JNI: res" << res;

        return res;
    }

#else
    /*QProcess process;
    process.start(cmd);
    /// TODO: if you need a list of output commands, then uncomment.
    /// In the usual case, it is better to avoid this because it causes logging redundancy.
    qDebug() << "command:" << cmd;

    if(process.waitForFinished(10000)) {
        auto result = QString::fromLatin1(process.readAll());
        return result;
    } else {
        qWarning() << QString("Timeout request: %1").arg(cmd);
        return QString();
    }*/
    qWarning() << "CFG " << g_config;
    return QString(testCall());
#endif
}
