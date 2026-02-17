#pragma once

#include <QString>
#include <QJsonObject>
#include <QJsonArray>

#include "RequestValidator/Wallet/DapWalletInfoRequest.h"
#include "DataManager/WalletInfo.h"

/**
 * @brief Result of getNetworkObject - contains both
 *        WalletNetworkInfo for manager cache and QJsonObject for API response
 */
struct WalletNetworkFetchResult
{
    bool success = false;
    CommonWallet::WalletNetworkInfo networkInfo;
    QJsonObject networkJsonObject;
    QString walletSignType;
};

class DapWalletInfoResponse:public DapWalletInfoRequest
{
public:
    DapWalletInfoResponse(QObject *parent=nullptr);
    explicit DapWalletInfoResponse(const OperationContext& context, QObject *parent=nullptr);

    DapWalletSpace::WalletInfoType getWalletInfo(const QVariantMap& a_params);

    /**
     * @brief Unified method: fetch wallet info from node and build network object
     * 
     * Requests data from node via getWalletInfo(), then builds:
     * - CommonWallet::WalletNetworkInfo (for manager cache)
     * - QJsonObject (for JSON response to UI/Web3)
     * 
     * Used by both DapGetWalletInfoCommand and DapGetWalletInfoManager.
     * 
     * @param params Request params (WALLET_NAME, WALLET_ADDRESS, NETWORK_NAME, NODE_URL)
     * @return WalletNetworkFetchResult with networkInfo, JSON and success flag
     */
    WalletNetworkFetchResult getNetworkObject(const QVariantMap& params);
};
