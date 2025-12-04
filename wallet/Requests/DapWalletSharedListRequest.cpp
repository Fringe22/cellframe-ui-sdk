#include "DapWalletSharedListRequest.h"
#include "DapRequestBase.h"
#include "CommandKeys.h"
#include <QDebug>

DapWalletSharedListRequest::DapWalletSharedListRequest(QObject *parent)
    : DapRequestBase(parent)
{
}

QVariant DapWalletSharedListRequest::requestToNode(const QVariantMap &params)
{
    qDebug() << "[DapWalletSharedListRequest] Input params:" << params;
    
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    if (nodeUrl.isEmpty())
        return getError(QString("The node url is not specified."));

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pkeyHash = params.value(Dap::KeysParam::PKEY_HASH).toString();
    QString addr = params.value(Dap::KeysParam::ADDR).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    QString localOnly = params.value(Dap::KeysParam::LOCAL_ONLY).toString();
    QString hashFormat = params.value(Dap::KeysParam::HASH_FORMAT).toString();

    // Build CLI command
    QString command = "wallet shared list";

    if (!network.isEmpty())
    {
        command += QString(" -net %1").arg(network);
    }

    if (!pkeyHash.isEmpty())
    {
        command += QString(" -pkey %1").arg(pkeyHash);
    }

    if (!addr.isEmpty())
    {
        command += QString(" -addr %1").arg(addr);
    }

    if (!walletName.isEmpty())
    {
        command += QString(" -w %1").arg(walletName);
    }

    if (!certName.isEmpty())
    {
        command += QString(" -cert %1").arg(certName);
    }

    if (!localOnly.isEmpty())
    {
        command += " -local";
    }

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    qDebug() << "[DapWalletSharedListRequest] Sending CLI command to node:" << command << "| nodeUrl:" << nodeUrl;

    // Send command to node
    return requestToNodeJSON(command, nodeUrl);
}
