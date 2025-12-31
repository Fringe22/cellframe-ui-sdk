#include "DapPollVoteRequest.h"

DapPollVoteRequest::DapPollVoteRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapPollVoteRequest::DapPollVoteRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapPollVoteRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString hash = a_params.value(Dap::KeysParam::TX_HASH).toString();
    QString optionIdx = a_params.value(Dap::KeysParam::OPTION_IDX).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();

    auto command = QString("poll vote -net %1 -w %2 -hash %3 -option_idx %4 -fee %5")
                       .arg(net, waletName, hash, optionIdx, fee);
    if(a_params.contains(Dap::KeysParam::CERT_NAME))
    {
        QString cert = a_params.value(Dap::KeysParam::CERT_NAME).toString();
        command += QString(" -cert %1").arg(cert);
    }

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
