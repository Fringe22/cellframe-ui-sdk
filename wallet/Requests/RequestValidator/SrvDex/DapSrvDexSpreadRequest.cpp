#include "DapSrvDexSpreadRequest.h"

DapSrvDexSpreadRequest::DapSrvDexSpreadRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSrvDexSpreadRequest::DapSrvDexSpreadRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSrvDexSpreadRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = a_params.value(Dap::KeysParam::PAIR).toString();
    bool verbose = a_params.value(Dap::KeysParam::VERBOSE, false).toBool();
    QString nodeUrl = getNodeUrl(a_params);

    if (network.isEmpty())
    {
        return getError(QString("The network name is not specified"));
    }
    if (pair.isEmpty())
    {
        return getError(QString("The pair is not specified"));
    }
    if (nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified"));
    }

    // srv_dex spread -net <net_name> -pair <BASE/QUOTE> [-verbose]
    QString command = QString("srv_dex spread -net %1 -pair %2").arg(network, pair);
    
    if (verbose)
    {
        command += " -verbose";
    }

    return requestToNodeJSON(command, nodeUrl);
}













