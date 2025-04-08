#include "DapTransactionChooser.h"

#include "CommandKeys.h"
#include "DataManager/DapDataManager.h"

#define DEBUG qDebug() << "[DapTransactionChooser] "
#define WARNING qWarning() << "[DapTransactionChooser] "

DapTransactionChooser::DapTransactionChooser(DapServiceControllerBase *service)
    : m_serviseController(service)
{}

void DapTransactionChooser::sendTx(const QString &nodeTx, const QString &appTx, const QVariantMap &request)
{
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        WARNING << " wallet name is empty.";
        return;
    }
    auto& walletsInfo = m_serviseController->getDataManager()->getWalletManager()->getWalletsInfo();
    if(!walletsInfo.contains(walletName))
    {
        WARNING << "The wallet was not found in the list.";
        return;
    }
    const auto& wallet = walletsInfo.value(walletName);
    bool isNodeWallet = wallet.isNodeWallet;
    if(isNodeWallet)
    {
        if(nodeTx.isEmpty())
        {
            WARNING << "There is no instruction for conducting a transaction through the node.";
            return;
        }
        m_serviseController->requestToService(nodeTx, request);
    }
    else
    {
        if(appTx.isEmpty())
        {
            WARNING << "There is no instruction for conducting a transaction through the app.";
            return;
        }
        QVariantMap requestMod = request;
        requestMod.insert(Dap::KeysParam::WALLET_PATH, wallet.path);
        m_serviseController->requestToService(appTx, requestMod);
    }
}
