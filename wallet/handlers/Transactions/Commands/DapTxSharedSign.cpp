#include "DapTxSharedSign.h"
#include "../base/DapAbstractTransactionCommand.h"
#include "CommandKeys.h"

DapTxSharedSign::DapTxSharedSign(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSharedSign::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();

    if (network.isEmpty())
        return getError("DapTxSharedSign requires parameter -network");
    if (txHash.isEmpty())
        return getError("DapTxSharedSign requires parameter -tx");
    if (walletName.isEmpty() && certName.isEmpty())
    {
        return getError("DapTxSharedSign requires parameter -wallet or -cert");
    }

    // Temporary implementation - will be updated when SDK compose function is available
    return getError("DapTxSharedSign compose function not yet implemented in SDK");
}
