#pragma once

#include <QObject>
#include "NodeConfig.h"
#include "handlers/Core/INodeConfigProvider.h"
#include "handlers/Core/IManagerProvider.h"
#include "NetworkManager/DapNetworksManagerBase.h"
#include "WalletsManager/DapWalletsManager.h"
#include "FeeManager/DapFeeManagerBase.h"

class DapNotifyController;

class DapDataManager : public QObject, 
                       public CommandExecution::INodeConfigProvider,
                       public IManagerProvider
{
    Q_OBJECT
public:
    using stringCallback = std::function<QString ()>;

    DapDataManager();
    void setNotifyController(DapNotifyController* notify) { m_notifyController = notify; }
    DapNotifyController* getNotify() { return m_notifyController; }
    void updateManagersByUrl();
    void configureManagers(const QString &nodeMode,
                           const QString& priorityWalletPath, const QString &migrateWalletPath = "", const QStringList& otherWalletPath = {});
    
    /**
     * @brief Start all data manager polling. Call after system is Ready.
     */
    void startPolling();

    // === IManagerProvider interface implementation ===
    DapNetworksManagerBase* getNetworkManager() const override { return m_networksManager; }
    DapWalletsManager* getWalletManager() const override { return m_walletsManager; }
    DapFeeManagerBase* getFeeManager() const override { return m_feeManager; }
    const QStringList& getNetworkList() const override;
    const CommonWallet::FeeInfo& getFee(const QString& network) override;
    bool isFeeEmpty() override;
    bool isFeeNetEmpty(const QString& net) override;
    const QPair<int, QString>& getCurrentWallet() const override;
    const QString& getCurrentNetwork() const override;

    // === NodeConfig: central source of node routing configuration ===
    
    /**
     * @brief Set node configuration (called by CellframeWallet when mode/url changes)
     * @param config New node configuration
     */
    void setNodeConfig(const NodeConfig& config);
    
    /**
     * @brief Get current node configuration (implements INodeConfigProvider)
     */
    const NodeConfig& nodeConfig() const override { return m_nodeConfig; }

    void setDataPathCallback(stringCallback handler) {m_dataPathCallback = handler;}
    QString getDataPath();

    void updateData();
    void cleareData();

    void setWalletPaths(const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});
    
signals:
    //network
    void networkListChanged();
    void deleteNetworksSignal(const QStringList& list);
    void updateNetworkInfoSignal(const NetworkInfo& info);
    void sigUpdateItemNetLoad();
    void isConnectedChanged(bool isConnected);
    
    /**
     * @brief Emitted when node configuration changes (mode or URL)
     */
    void nodeConfigChanged(const NodeConfig& config);

private:
    DapNotifyController* m_notifyController = nullptr;

    DapNetworksManagerBase* m_networksManager = nullptr;
    DapWalletsManager* m_walletsManager = nullptr;
    DapFeeManagerBase* m_feeManager = nullptr;

    NodeConfig m_nodeConfig;
    stringCallback m_dataPathCallback = nullptr;
};
