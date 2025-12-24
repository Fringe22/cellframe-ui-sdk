#include "DapSharedHoldRequest.h"

DapSharedHoldRequest::DapSharedHoldRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapSharedHoldRequest::DapSharedHoldRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapSharedHoldRequest::requestToNode(const QVariantMap &params)
{
    QString nodeUrl = getNodeUrl(params);
    if (nodeUrl.isEmpty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString token = params.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString value = params.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString signsMinimum = params.value(Dap::KeysParam::SIGNS_MINIMUM).toString();
    QString pkeyHashes = params.value(Dap::KeysParam::PKEY_HASHES).toString();
    QString tag = params.value(Dap::KeysParam::TAG).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    if (network.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -net"));
    }
    if (walletName.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -w"));
    }
    if (token.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -token"));
    }
    if (value.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -value"));
    }
    if (fee.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -fee"));
    }
    if (signsMinimum.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -signs_minimum"));
    }
    if (pkeyHashes.isEmpty())
    {
        return getError(QString("DapSharedHoldRequest requires parameter -pkey_hashes"));
    }

    QString command = QString("wallet shared hold -net %1 -w %2 -token %3 -value %4 -fee %5 -signs_minimum %6 -pkey_hashes %7")
                          .arg(network, walletName, token, value, fee, signsMinimum, pkeyHashes);

    if (!tag.isEmpty())
    {
        command += QString(" -tag \"%1\"").arg(tag);
    }

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    return requestToNodeJSON(command, nodeUrl);
}
