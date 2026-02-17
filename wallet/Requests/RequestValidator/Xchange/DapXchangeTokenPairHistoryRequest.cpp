#include "DapXchangeTokenPairHistoryRequest.h"

DapXchangeTokenPairHistoryRequest::DapXchangeTokenPairHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapXchangeTokenPairHistoryRequest::DapXchangeTokenPairHistoryRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapXchangeTokenPairHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = getNodeUrl(a_params);

    QString tokenFrom = a_params.value(Dap::KeysParam::TOKEN_FROM).toString();
    QString tokenTo = a_params.value(Dap::KeysParam::TOKEN_TO).toString();

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    if(tokenFrom.isEmpty()) return getError(QString("The tokenFrom is not specified."));
    if(tokenTo.isEmpty()) return getError(QString("The tokenTo is not specified."));

    auto command = QString("srv_xchange token_pair -net %1 rate history"
                           " -token_from %2 -token_to %3")
                       .arg(network, tokenFrom, tokenTo);

    return requestToNodeJSON(command, nodeUrl);
}
