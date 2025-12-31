#include "DapConvertWalletRequest.h"

DapConvertWalletRequest::DapConvertWalletRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapConvertWalletRequest::DapConvertWalletRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapConvertWalletRequest::requestToNode(const QVariantMap& a_params)
{
    QString walletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        return getError(QString("The wallet name is not specified."));
    }
    QString pass = a_params.value(Dap::KeysParam::WALLET_PASSWORD).toString();
    if(pass.isEmpty())
    {
        return getError(QString("The password is not specified."));
    }

    auto command = QString("wallet convert -w %1 -password %2")
                       .arg(walletName, pass);

    QString nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.isEmpty())
    {
        return getError(QString("The node url is not specified."));
    }

    return requestToNodeJSON(command, nodeUrl);
}
