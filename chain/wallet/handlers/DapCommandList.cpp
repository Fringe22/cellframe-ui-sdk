#include "DapCommandList.h"
#include <QRegExp>
#include <QRegularExpression>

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
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove("\r");
        result.remove("\n");
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        {
            listNetworks = result.split("\t", QString::SkipEmptyParts);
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
QString DapCommandList::getFee(const QString &net)
{

    auto command = QString("%1 net -net %2 get fee").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

/// Orders list
QString DapCommandList::getListOrders(const QString &net)
{
    auto command = QString("%1 net_srv -net %2 order find").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

/// Ledger information
QString DapCommandList::getListTokens(const QString &net)
{
    auto command = QString("%1 ledger list coins -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Get request list of wallets
QString DapCommandList::getRequestListWallets() {

    QString command = QString("%1 wallet list").arg(CLI_PATH);

    return requestToNode(std::move(command));
}

/// Get list of wallets
QStringList DapCommandList::getListWallets()
{
    QString request = getRequestListWallets();

    const QString BACKUP = "Backup";
    const QString REGULAR_WALLET_ACTIVE = R"(^Wallet: (\S+)( \((\S+)\))?)";

    QRegularExpression rx(REGULAR_WALLET_ACTIVE, QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(request);
    QStringList resultList;
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        QString walletName = match.captured(1);
        if(BACKUP == match.captured(3)) continue;
        resultList.append(walletName);
    }
    return resultList;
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
QString DapCommandList::getNetworkState(const QString &net)
{
    if(net.isEmpty())
    {
        qWarning() << "getNetworkState() net name is empty";
        return QString();
    }
    auto command = QString("%1 net -net %2 get status").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Display information of wallet
QString DapCommandList::getWalletInfo(const QString &net, const QString &wallet)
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

    auto command = QString("%1 srv_xchange token_pair -net %2 price average"
                           " -token_from %3 -token_to %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[2]) // token from
                       .arg(params[1]); // token to

    return requestToNode(command);
}

/// Print rate history for token pair
QString DapCommandList::getXchangeHistory(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange token_pair -net %2 price history"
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

// Не проверено
/// Remove order with specified order hash in specified net name
QString DapCommandList::xchangeOrderRemove(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange price remove -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token sell
                       .arg(params[0]) // net
                       .arg(params[3]); // token buy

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
    QString result = getWalletInfo(net, wallet);
    QRegularExpression regularAddr(R"(addr: (\S+))");
    QRegularExpressionMatch matchAddr = regularAddr.match(result);
    if (!matchAddr.hasMatch())
    {
        return QString();
    }

    return matchAddr.captured(1);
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
    QProcess process;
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
    }
}
