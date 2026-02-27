#pragma once

#include "DapBaseManagerCommand.h"
#include "DataManager/WalletInfo.h"

/// Web3 wallet info command that uses manager cache first,
/// falls back to node request when cache is empty or stale,
/// and updates the manager with fresh data from node.
class DapGetWalletInfoManagerCommand : public DapBaseManagerCommand
{
    Q_OBJECT
public:
    DapGetWalletInfoManagerCommand(const QString &asServicename, QObject* dataManager = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QJsonObject buildNetworkJson(const CommonWallet::WalletNetworkInfo &netInfo) const;
    QJsonObject requestFromNode(const QString &walletName, const QString &walletAddress,
                                const QString &network, const QString &nodeUrl);
};
