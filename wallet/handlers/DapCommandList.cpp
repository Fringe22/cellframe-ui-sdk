#include "DapCommandList.h"
#include <QRegularExpression>
#include <cmath>
#include "CellframeNode.h"
#include "node_globals/NodeGlobals.h"

DapCommandList::DapCommandList(QObject *parent)
    : DapRequestBase(parent)
{

}

QVariant DapCommandList::createJsonTransaction(const QVariant &args)
{
    QStringList params = args.toStringList();

    auto command = QString("tx_create_json -json %1")
                       .arg(params[0]); // path

    return requestToNode(command, Dap::RequestType::CLI);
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
    auto resultStruct = getJsonResult(resultJson, "getVersion");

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
    auto command = QString("poll create -net %1 -w %2 -question %3 -options %4 -fee %5")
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
    auto command = QString("poll vote -net %1 -w %2 -hash %3 -option_idx %4 -fee %5")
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
    auto command = QString("poll list -net %1").arg(net);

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
    auto command = QString("poll dump -net %1 -hash %2").arg(net, hash);

    return requestToNode(command, Dap::RequestType::JSON, nodeUrl);
}

/// Send a response to the client
QVariant DapCommandList::runCmd(const QVariant &args)
{
    auto paramsMap = args.toMap();
    QString command = paramsMap.value(Dap::KeysParam::COMMAND_KEY).toString();
    QString nodeMode = getNodeMode(paramsMap);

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
