#include "DapPollCreateRequest.h"

DapPollCreateRequest::DapPollCreateRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapPollCreateRequest::DapPollCreateRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapPollCreateRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString waletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString question = a_params.value(Dap::KeysParam::QUESTION).toString();
    QString voteOption = a_params.value(Dap::KeysParam::VOTE_OPTIONS).toString();
    QString fee = a_params.value(Dap::KeysParam::FEE).toString();

    auto command = QString("poll create -net %1 -w %2 -question %3 -options %4 -fee %5")
                       .arg(net, waletName, question, voteOption, fee);

    if(a_params.contains(Dap::KeysParam::EXPIRE))
    {
        QString val = a_params.value(Dap::KeysParam::EXPIRE).toString();
        command += QString(" -expire %1").arg(val);
    }
    if(a_params.contains(Dap::KeysParam::MAX_VOTES_COUNT))
    {
        QString val = a_params.value(Dap::KeysParam::MAX_VOTES_COUNT).toString();
        command += QString(" -max_votes_count %1").arg(val);
    }
    if(a_params.contains(Dap::KeysParam::DELEGATED_KEY_REQUIRED))
    {
        command += QString(" -delegated_key_required ");
    }
    if(a_params.contains(Dap::KeysParam::VOTE_CHANGING_ALLOWED))
    {
        command += QString(" -vote_changing_allowed");
    }

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
