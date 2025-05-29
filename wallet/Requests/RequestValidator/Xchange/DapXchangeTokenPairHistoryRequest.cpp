#include "DapXchangeTokenPairHistoryRequest.h"

DapXchangeTokenPairHistoryRequest::DapXchangeTokenPairHistoryRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapXchangeTokenPairHistoryRequest::requestToNode(const QVariantMap& a_params)
{
    QString network = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();

    QString token1 = a_params.value(Dap::KeysParam::TOKEN_1).toString();
    QString token2 = a_params.value(Dap::KeysParam::TOKEN_2).toString();

    if(network.isEmpty()) return getError(QString("The network name is not specified"));
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));
    if(token1.isEmpty()) return getError(QString("The token1 is not specified."));
    if(token2.isEmpty()) return getError(QString("The token2 is not specified."));

    auto command = QString("srv_xchange token_pair -net %1 rate history"
                           " -token_from %3 -token_to %2")
                       .arg(network, token1, token2);

    return requestToNodeJSON(command, nodeUrl);
}
