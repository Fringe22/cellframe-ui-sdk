#include "DapTransactionChooser.h"

#include "CommandKeys.h"

#define DEBUG qDebug() << "[DapTransactionChooser] "
#define WARNING qWarning() << "[DapTransactionChooser] "

DapTransactionChooser::DapTransactionChooser()
    :QObject()
{}

QString DapTransactionChooser::getTransactionNameAndUpdateParams(const QString &nodeTx, const QString &appTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo)
{
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        WARNING << " wallet name is empty.";
        return QString();
    }

    const auto& wallet = walletInfo;

    QString network = request.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        WARNING << "The network was not found in the list.";
        return QString();
    }
    if(!wallet.walletInfo.contains(network))
    {
        WARNING << QString("There is no data about the wallet balance for the %1 network.").arg(network);
        return QString();
    }
    QString address = wallet.walletInfo.value(network).address;
    if(address.isEmpty())
    {
        WARNING << "The wallet address for the network was not found.";
        return QString();
    }
    request.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    bool isNodeWallet = wallet.isNodeWallet;
    QString resultCommand;
    if(isNodeWallet)
    {
        if(nodeTx.isEmpty())
        {
            WARNING << "There is no instruction for conducting a transaction through the node.";
            return QString();
        }
        resultCommand = nodeTx;
    }
    else
    {
        if(appTx.isEmpty())
        {
            WARNING << "There is no instruction for conducting a transaction through the app.";
            return QString();
        }
        request.insert(Dap::KeysParam::WALLET_PATH, wallet.path);
        resultCommand = appTx;
    }
    return resultCommand;
}
