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

QVariant DapCommandList::getListChains()
{
    auto command = QString("net list chains");

    return requestToNode(command, Dap::RequestType::CLI);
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
