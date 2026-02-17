#include "DapNetSrvGetLimitsRequest.h"

DapNetSrvGetLimitsRequest::DapNetSrvGetLimitsRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapNetSrvGetLimitsRequest::DapNetSrvGetLimitsRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapNetSrvGetLimitsRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty()) return getError(QString("The network is not specified."));

    QString srvUid = a_params.value(Dap::KeysParam::SRV_UID).toString();
    if(srvUid.isEmpty()) return getError(QString("The srv_uid is not specified."));

    QString prHash = a_params.value(Dap::KeysParam::PR_HASH).toString();
    if(prHash.isEmpty()) return getError(QString("The pr_hash is not specified."));

    QString clHash = a_params.value(Dap::KeysParam::CL_HASH).toString();
    if(clHash.isEmpty()) return getError(QString("The cl_hash is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    auto command = QString("net_srv get_limits -net %1 -srv_uid %2 -provider_pkey_hash %3 -client_pkey_hash %4")
                       .arg(network, srvUid, prHash, clHash);

    return requestToNodeJSON(command, nodeUrl);
}
