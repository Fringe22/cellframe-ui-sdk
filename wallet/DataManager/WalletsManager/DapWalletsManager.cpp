#include "DapWalletsManager.h"

#define DEBUG qDebug() << "[DapWalletsManager] "
#define WARNING qWarning() << "[DapWalletsManager] "

DapWalletsManager::DapWalletsManager(DapServiceControllerBase *serviceController)
: DapAbstractDataManager(serviceController)
{
}

DapWalletsManager::~DapWalletsManager()
{

}

void DapWalletsManager::createNodeMager()
{
    if(!m_walletsNode) m_walletsNode = new DapWalletsManagerNode(m_serviceController);

    connect(m_walletsNode, &DapWalletsManagerBase::firstWalletListRespond, this, &DapWalletsManager::firstWalletListRespondSlot);
    connect(m_walletsNode, &DapWalletsManagerBase::walletListChanged, this, &DapWalletsManager::walletListChangedSlot);
    connect(m_walletsNode, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
}

void DapWalletsManager::removeNodeManager()
{
    if(m_walletsNode)
    {
        m_walletsNode->disconnect();
        delete m_walletsNode;
        m_walletsNode = nullptr;
    }
}

void DapWalletsManager::createAppManager()
{
    if(!m_walletsApp) m_walletsApp = new DapWalletsManagerApp(m_serviceController);

    connect(m_walletsApp, &DapWalletsManagerBase::firstWalletListRespond, this, &DapWalletsManager::firstWalletListRespondSlot);
    connect(m_walletsApp, &DapWalletsManagerBase::walletListChanged, this, &DapWalletsManager::walletListChangedSlot);
    connect(m_walletsApp, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
}

void DapWalletsManager::removeAppManager()
{
    if(m_walletsApp)
    {
        m_walletsApp->disconnect();
        delete m_walletsApp;
        m_walletsApp = nullptr;
    }
}

void DapWalletsManager::setCurrentWallet(const QPair<int, QString> &wallet)
{
    if(m_currentWallet == wallet)
    {
        return;
    }
    m_currentWallet = wallet;
    updateWalletInfo();
    emit currentWalletChanged();
}

void DapWalletsManager::setCurrentNetwork(const QString &network)
{
    if(m_currentNetwork == network)
    {
        return;
    }
    m_currentNetwork = network;
    emit currentNetworkChanged();
}

void DapWalletsManager::removeWallet(const QString &walletName)
{
    if(m_walletsInfo.contains(walletName))
    {
        m_walletsInfo.remove(walletName);
    }
}

void DapWalletsManager::updateWalletInfo()
{
    QString currentWalletName = m_currentWallet.second;
    if(!m_walletsInfo.contains(currentWalletName))
    {
        return;
    }
    if(m_walletsInfo.value(currentWalletName).isNodeWallet)
    {
        if(m_walletsNode) m_walletsNode->updateInfoWallets(currentWalletName);
    }
    else
    {
        if(m_walletsApp) m_walletsApp->updateInfoWallets(currentWalletName);
    }
}

void DapWalletsManager::updateListWallets()
{
    if(m_walletsNode) m_walletsNode->updateListWallets();
    if(m_walletsApp) m_walletsApp->updateListWallets();
}

void DapWalletsManager::updateData()
{
    if(m_walletsNode) m_walletsNode->updateData();
    if(m_walletsApp) m_walletsApp->updateData();
}

void DapWalletsManager::cleareData()
{
    if(m_walletsNode) m_walletsNode->cleareData();
    if(m_walletsApp) m_walletsApp->cleareData();
}

void DapWalletsManager::firstWalletListRespondSlot()
{
    if(!isBaseDataRespond())
    {
        m_firstRespondCounter++;
    }

    if(isBaseDataRespond())
    {
        walletListChangedSlot();
    }
}

void DapWalletsManager::walletListChangedSlot()
{
    QVariantList duplicateWallets;
    auto fullWalletInfoUpdate = [this, &duplicateWallets]() -> bool
    {
        QMap<QString, CommonWallet::WalletInfo> walletList;
        if(m_walletsApp)
        {
            walletList = m_walletsApp->getWalletsInfo();
        }
        if(m_walletsNode)
        {
            const auto&  walletListNode = m_walletsNode->getWalletsInfo();
            for(const auto& wallet: walletListNode)
            {
                if(walletList.contains(wallet.walletName))
                {
                    QJsonObject doubleWallet;
                    doubleWallet.insert("walletName", wallet.walletName);
                    doubleWallet.insert("walletPath", wallet.path);
                    duplicateWallets.append(doubleWallet);
                }
                walletList.insert(wallet.walletName, wallet);
            }
        }
        if(!walletList.isEmpty())
        {
            m_walletsInfo = std::move(walletList);
            return true;
        }
        return false;
    };

    if(isBaseDataRespond())
    {
        if(m_walletsInfo.isEmpty())
        {
            if(fullWalletInfoUpdate())
            {
                emit walletListChanged();
            }
        }
        else
        {
            QStringList newListWallet;
            if(m_walletsApp)
            {
                newListWallet.append(m_walletsApp->getWalletsInfo().keys());
            }

            if(m_walletsNode)
            {
                newListWallet.append(m_walletsNode->getWalletsInfo().keys());
            }
            newListWallet.removeDuplicates();
            QStringList curListWallet = m_walletsInfo.keys();
            if(!DapCommonMethods::isEqualStringList(newListWallet, curListWallet))
            {
                bool isUpdate = false;
                QStringList toRemoveList = DapCommonMethods::getDifference(curListWallet, newListWallet);
                for(const auto& wallet: std::as_const(toRemoveList))
                {
                    m_walletsInfo.remove(wallet);
                    isUpdate = true;
                }
                QStringList addList = DapCommonMethods::getDifference(newListWallet, curListWallet);
                if(!addList.isEmpty())
                {
                    if(fullWalletInfoUpdate()) isUpdate = true;
                }
                if(isUpdate)
                {
                    emit walletListChanged();
                }
            }
        }
    }

    if(!getCurrentWallet().second.isEmpty() && !m_walletsInfo.contains(getCurrentWallet().second))
    {
        if(!m_walletsInfo.isEmpty())
        {
            setCurrentWallet({0, m_walletsInfo.firstKey()});
        }
    }
}

void DapWalletsManager::walletInfoChangedSlot(const CommonWallet::WalletInfo& info, const QString& networkName)
{
    QString walletName = info.walletName;
    if(walletName.isEmpty())
    {
        return;
    }
    if(!m_walletsInfo.contains(walletName))
    {
        WARNING << QString("The list does not contain the %1 wallet.").arg(walletName);
        return;
    }
    if(m_walletsInfo.value(walletName).isNodeWallet != info.isNodeWallet)
    {
        return;
    }
    m_walletsInfo.insert(walletName, info);
    emit walletInfoChanged(walletName, networkName);
}

bool DapWalletsManager::isBaseDataRespond()
{
    int count = 0;
    if(m_walletsNode) count++;
    if(m_walletsApp) count++;
    return m_firstRespondCounter == count;
}

