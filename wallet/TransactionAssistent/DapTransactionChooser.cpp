#include "DapTransactionChooser.h"

#include "CommandKeys.h"

#define DEBUG qDebug() << "[DapTransactionChooser] "
#define WARNING qWarning() << "[DapTransactionChooser] "

DapTransactionChooser::DapTransactionChooser()
    :QObject()
{}

bool DapTransactionChooser::updateParams(const QString &commandTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo)
{
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        WARNING << " wallet name is empty.";
        return false;
    }

    const auto& wallet = walletInfo;

    QString network = request.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        WARNING << "The network was not found in the list.";
        return false;
    }
    if(!wallet.walletInfo.contains(network))
    {
        WARNING << QString("There is no data about the wallet balance for the %1 network.").arg(network);
        return false;
    }
    QString address = wallet.walletInfo.value(network).address;
    if(address.isEmpty())
    {
        WARNING << "The wallet address for the network was not found.";
        return false;
    }
    request.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    bool isNodeWallet = wallet.isNodeWallet;
    if(isNodeWallet)
    {
        request.insert(Dap::KeysParam::NEED_SIGN_KEY, false);
    }
    else
    {
        request.insert(Dap::KeysParam::WALLET_PATH, wallet.path);
    }
    return true;
}
