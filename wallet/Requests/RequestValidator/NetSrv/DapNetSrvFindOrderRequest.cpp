#include "DapNetSrvFindOrderRequest.h"

DapNetSrvFindOrderRequest::DapNetSrvFindOrderRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNetSrvFindOrderRequest::DapNetSrvFindOrderRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNetSrvFindOrderRequest::requestToNode(const QVariantMap& a_params)
{
    QString value;
    auto getValue = [&a_params, &value](const QString& key) -> bool
    {
        value.clear();
        if(a_params.contains(key))
        {
            value = a_params.value(key).toString();
            return true;
        }
        return false;
    };

    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    QString command = QString("net_srv -net %1 order find").arg(network);


    if(getValue(Dap::KeysParam::DIRECTION)) command += QString(" -direction %1").arg(value);
    if(getValue(Dap::KeysParam::SRV_UID)) command += QString(" -srv_uid %1").arg(value);
    if(getValue(Dap::KeysParam::UNIT)) command += QString(" -price_unit %1").arg(value);
    if(getValue(Dap::KeysParam::TOKEN_NAME)) command += QString(" -price_token %1").arg(value);
    if(getValue(Dap::KeysParam::PRICE_MIN)) command += QString(" -price_min %1").arg(value);
    if(getValue(Dap::KeysParam::PRICE_MAX)) command += QString(" -price_max %1").arg(value);

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    return requestToNodeJSON(command, nodeUrl);
}
