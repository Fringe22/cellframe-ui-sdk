#pragma once

#include <QObject>
#include <QMap>
#include <QJsonObject>
#include <QJsonDocument>
#include "DataManager/WalletInfo.h"

class DapWalletCache : public QObject
{
public:
    explicit DapWalletCache(const QString &cacheDirPath, QObject *parent = nullptr);

    /// Load cached wallet data from disk into in-memory store. Returns the data.
    QMap<QString, CommonWallet::WalletInfo> load();

    /// Merge valid wallet data into cache and write to disk.
    /// Only data that passes validation (path, address, isLoad) is merged.
    /// Wallets not present in @p liveWallets are removed from cache.
    void merge(const QMap<QString, CommonWallet::WalletInfo> &liveWallets);

    /// Check if in-memory cache has data (or valid disk file exists before first load).
    bool hasCachedData() const;

private:
    /// Check if network data is valid for caching (loaded, has address).
    bool isNetworkDataValid(const CommonWallet::WalletNetworkInfo &netInfo) const;

    /// Write m_cachedData to disk only if data changed since last write.
    void writeToDisk();

    // Serialization helpers
    QJsonObject walletInfoToJson(const CommonWallet::WalletInfo &info) const;
    CommonWallet::WalletInfo walletInfoFromJson(const QJsonObject &obj) const;

    QJsonObject networkInfoToJson(const CommonWallet::WalletNetworkInfo &netInfo) const;
    CommonWallet::WalletNetworkInfo networkInfoFromJson(const QJsonObject &obj) const;

    QJsonObject tokenInfoToJson(const CommonWallet::WalletTokensInfo &tokenInfo) const;
    CommonWallet::WalletTokensInfo tokenInfoFromJson(const QJsonObject &obj) const;

    /// Build JSON document from m_cachedData.
    QJsonDocument buildDocument() const;

    QMap<QString, CommonWallet::WalletInfo> m_cachedData;
    QString m_cacheFilePath;
    QByteArray m_lastWrittenJson;      ///< Last written JSON bytes — skip write if unchanged.
    bool m_cacheFileCorrupted = false;  ///< Set if file exists but cannot be parsed.
    bool m_dirty = false;               ///< Set when m_cachedData is modified; cleared after write.
    bool m_loaded = false;              ///< Set after first load(); prevents redundant disk checks.

    static constexpr const char* CACHE_FILE_NAME = "wallet_cache.json";
};
