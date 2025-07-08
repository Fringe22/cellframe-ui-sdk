#include "DapAddWalletRequest.h"

DapAddWalletRequest::DapAddWalletRequest(QObject *parent)
    : DapRequestBase(parent)
{}

QVariant DapAddWalletRequest::requestToNode(const QVariantMap& a_params)
{
    QString walletName = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty()) return getError(QString("The wallet name is not specified."));

    QString sign = a_params.value(Dap::KeysParam::SIGN).toString();
    QString signatures = a_params.value(Dap::KeysParam::SIGNATURES).toString();
    
    QString command;
    
    // Check if this is a multi-signature request
    if (!signatures.isEmpty())
    {
        // Multi-signature wallet creation
        command = QString("wallet new -w %1 -sign sig_multi_chained")
                      .arg(walletName);
        
        // Add signatures as arguments after sig_multi_chained
        QStringList sigList = signatures.split(",", Qt::SkipEmptyParts);
        for (const QString &sig : sigList)
        {
            command += " " + sig.trimmed();
        }
    }
    else
    {
        // Single signature wallet creation
        if(sign.isEmpty()) return getError(QString("The sign is not specified."));
        
        command = QString("wallet new -w %1 -sign %2")
                      .arg(walletName, sign);
    }

    QString hash = a_params.value(Dap::KeysParam::HASH).toString();
    if (!hash.isEmpty())
        command += " -restore " + hash;

    QString password = a_params.value(Dap::KeysParam::WALLET_PASSWORD).toString();
    if(!password.isEmpty())
        command += " -password " + password;

    QString nodeUrl = a_params.value(Dap::KeysParam::NODE_URL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The node url is not specified."));

    return requestToNodeJSON(command, nodeUrl);
}
