#include "DapCommandList.h"
#include <QRegularExpression>
#include <cmath>
#include "CellframeNode.h"
#include "node_globals/NodeGlobals.h"

DapCommandList::DapCommandList(QObject *parent)
    : DapRequestBase(parent)
{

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
