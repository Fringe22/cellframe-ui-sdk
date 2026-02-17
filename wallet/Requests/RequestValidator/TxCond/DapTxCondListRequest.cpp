#include "DapTxCondListRequest.h"

DapTxCondListRequest::DapTxCondListRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapTxCondListRequest::DapTxCondListRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapTxCondListRequest::requestToNode(const QVariantMap& a_params)
{
    QString net = a_params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(net.isEmpty())
        return getError(QString("The net is not specified."));

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
        return getError(QString("The node url is not specified."));

    // One of wallet, address or pkey must be specified
    QString walletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletAddr = a_params.value(Dap::KeysParam::ADDR).toString();
    QString pkeyHash = a_params.value(Dap::KeysParam::PKEY_HASH).toString();

    QString command = QString("tx_cond list -net %1").arg(net);

    if(!walletName.isEmpty())
    {
        command += QString(" -w %1").arg(walletName);
    }
    else if(!walletAddr.isEmpty())
    {
        command += QString(" -addr %1").arg(walletAddr);
    }
    else if(!pkeyHash.isEmpty())
    {
        command += QString(" -pkey %1").arg(pkeyHash);
    }
    else
    {
        return getError(QString("One of wallet, address or pkey must be specified."));
    }

    // Optional parameter: status
    QString status = a_params.value(Dap::KeysParam::STATUS).toString();
    if(!status.isEmpty())
    {
        command += QString(" -status %1").arg(status);
    }

    // Optional parameter: hash format
    QString hashFormat = a_params.value(Dap::KeysParam::HASH_FORMAT).toString();
    if(!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    // Optional parameter: filter by condition pkey hash
    QString pkeyCert = a_params.value(Dap::KeysParam::PKEY_CERT).toString();
    if(!pkeyCert.isEmpty())
    {
        command += QString(" -pkey_cert %1").arg(pkeyCert);
    }

    return requestToNodeJSON(command, nodeUrl);
}
