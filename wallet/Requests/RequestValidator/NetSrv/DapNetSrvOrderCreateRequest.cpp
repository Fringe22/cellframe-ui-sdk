#include "DapNetSrvOrderCreateRequest.h"

DapNetSrvOrderCreateRequest::DapNetSrvOrderCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNetSrvOrderCreateRequest::DapNetSrvOrderCreateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNetSrvOrderCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString direction = a_params.value(Dap::KeysParam::DIRECTION).toString();
    if(direction.isEmpty()) return getError(QString("The direction is not specified."));

    QString srv_uid = a_params.value(Dap::KeysParam::SRV_UID).toString();
    if(srv_uid.isEmpty()) return getError(QString("The srv_uid is not specified."));

    QString value = a_params.value(Dap::KeysParam::AMOUNT).toString();
    if(value.isEmpty()) return getError(QString("The value is not specified."));

    QString price_unit = a_params.value(Dap::KeysParam::UNIT).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString price_token = a_params.value(Dap::KeysParam::TOKEN_NAME).toString();
    if(price_token.isEmpty()) return getError(QString("The tokenName is not specified."));

    QString units = a_params.value(Dap::KeysParam::UNITS).toString();
    if(units.isEmpty()) return getError(QString("The units is not specified."));

    QString cert = a_params.value(Dap::KeysParam::CERT_NAME).toString();
    if(cert.isEmpty()) return getError(QString("The certName is not specified."));

    auto command = QString("net_srv  -net %1 order create -direction %2  -srv_uid %3 -price %4 -price_unit %5 -price_token %6 -units %7 -cert %8")
                       .arg(network, direction, srv_uid, value, price_unit, price_token, units, cert);

    if(QString param = a_params.value(Dap::KeysParam::REGION).toString(); !param.isEmpty())
    {
        command += QString(" -region %1").arg(param);
    }
    if(QString param = a_params.value(Dap::KeysParam::CONTINENT).toString(); !param.isEmpty())
    {
        command += QString(" -continent %1").arg(param);
    }
    if(QString param = a_params.value(Dap::KeysParam::ADDR).toString(); !param.isEmpty())
    {
        command += QString(" -node_addr %1").arg(param);
    }
    if(QString param = a_params.value(Dap::KeysParam::EXPIRES).toString(); !param.isEmpty())
    {
        command += QString(" -expires %1").arg(param);
    }
    if(QString param = a_params.value(Dap::KeysParam::EXT).toString(); !param.isEmpty())
    {
        command += QString(" -ext %1").arg(param);
    }
    if(QString param = a_params.value(Dap::KeysParam::TX_HASH).toString(); !param.isEmpty())
    {
        command += QString(" -tx_cond %1").arg(param);
    }

    return requestToNodeJSON(command, nodeUrl);
}
