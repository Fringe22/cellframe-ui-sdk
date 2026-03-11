#include "DapWalletCache.h"

#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonArray>
#include <QSaveFile>
#include <QDebug>

#define LOG_PREFIX "[DapWalletCache]"

DapWalletCache::DapWalletCache(const QString &cacheDirPath, QObject *parent)
    : QObject(parent)
    , m_cacheFilePath(cacheDirPath + QDir::separator() + CACHE_FILE_NAME)
{
    qDebug() << LOG_PREFIX << "Cache file path:" << m_cacheFilePath;
}

// ---------------------------------------------------------------------------
// load
// ---------------------------------------------------------------------------

QMap<QString, CommonWallet::WalletInfo> DapWalletCache::load()
{
    m_cachedData.clear();
    m_cacheFileCorrupted = false;

    QFile file(m_cacheFilePath);
    if (!file.exists())
    {
        m_loaded = true;
        return m_cachedData;
    }

    if (!file.open(QIODevice::ReadOnly))
    {
        qWarning() << LOG_PREFIX << "Failed to open cache file for reading:" << m_cacheFilePath;
        m_loaded = true;
        return m_cachedData;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError)
    {
        qWarning() << LOG_PREFIX << "Cache file corrupted, ignoring:" << parseError.errorString();
        m_cacheFileCorrupted = true;
        m_loaded = true;
        return m_cachedData;
    }

    QJsonObject walletsObj = doc.object().value("wallets").toObject();
    for (auto it = walletsObj.begin(); it != walletsObj.end(); ++it)
    {
        CommonWallet::WalletInfo walletInfo = walletInfoFromJson(it.value().toObject());
        if (!walletInfo.walletName.isEmpty())
        {
            m_cachedData.insert(walletInfo.walletName, walletInfo);
        }
    }

    // Remember what we loaded so first writeToDisk() can skip if nothing changed
    m_lastWrittenJson = data;
    m_loaded = true;

    qDebug() << LOG_PREFIX << "Loaded" << m_cachedData.size() << "wallets from cache";
    return m_cachedData;
}

// ---------------------------------------------------------------------------
// merge
// ---------------------------------------------------------------------------

void DapWalletCache::merge(const QMap<QString, CommonWallet::WalletInfo> &liveWallets)
{
    m_dirty = false;

    // 1. Remove wallets from cache that no longer exist in live data (wallet deleted)
    for (auto it = m_cachedData.begin(); it != m_cachedData.end(); )
    {
        if (!liveWallets.contains(it.key()))
        {
            qDebug() << LOG_PREFIX << "Removing deleted wallet from cache:" << it.key();
            it = m_cachedData.erase(it);
            m_dirty = true;
        }
        else
        {
            ++it;
        }
    }

    // 2. Merge valid data from live wallets into cache
    for (auto it = liveWallets.begin(); it != liveWallets.end(); ++it)
    {
        const CommonWallet::WalletInfo &liveInfo = it.value();

        // Skip wallets that have no local path AND are not already in cache.
        // In LOCAL mode, node wallets have empty path even though the .dwallet
        // file exists locally (path comes from the app manager).
        // If the wallet is already cached (e.g. from LIGHT mode), allow merging
        // to add networks from other modes.
        if (liveInfo.path.isEmpty() && !m_cachedData.contains(it.key()))
        {
            continue;
        }

        // Ensure wallet entry exists in cache
        if (!m_cachedData.contains(it.key()))
        {
            CommonWallet::WalletInfo entry;
            entry.walletName = liveInfo.walletName;
            entry.path = liveInfo.path;
            m_cachedData.insert(it.key(), entry);
            m_dirty = true;
        }

        // Update wallet metadata (always take latest)
        CommonWallet::WalletInfo &cached = m_cachedData[it.key()];

        if (cached.status != liveInfo.status)
        {
            cached.status = liveInfo.status;
            m_dirty = true;
        }
        // Preserve cached path if live wallet doesn't have one
        // (node wallets in LOCAL mode lack path, but app manager set it earlier)
        if (!liveInfo.path.isEmpty() && cached.path != liveInfo.path)
        {
            cached.path = liveInfo.path;
            m_dirty = true;
        }
        if (!liveInfo.publicKeyHash.isEmpty() && cached.publicKeyHash != liveInfo.publicKeyHash)
        {
            cached.publicKeyHash = liveInfo.publicKeyHash;
            m_dirty = true;
        }
        if (!liveInfo.walletSign.isEmpty() && cached.walletSign != liveInfo.walletSign)
        {
            cached.walletSign = liveInfo.walletSign;
            m_dirty = true;
        }
        if (cached.isSignDeprecated != liveInfo.isSignDeprecated)
        {
            cached.isSignDeprecated = liveInfo.isSignDeprecated;
            m_dirty = true;
        }
        if (cached.isNodeWallet != liveInfo.isNodeWallet)
        {
            cached.isNodeWallet = liveInfo.isNodeWallet;
            m_dirty = true;
        }
        if (cached.isMigrate != liveInfo.isMigrate)
        {
            cached.isMigrate = liveInfo.isMigrate;
            m_dirty = true;
        }

        // Merge network data — only overwrite with valid data.
        // Networks are NOT removed from cache because different node modes
        // expose different network sets (e.g. LIGHT: Backbone/KelVPN,
        // LOCAL: raiden/riemann/mileena). Cache accumulates across all modes.
        for (auto netIt = liveInfo.walletInfo.begin(); netIt != liveInfo.walletInfo.end(); ++netIt)
        {
            if (isNetworkDataValid(netIt.value()))
            {
                if (!m_dirty)
                {
                    if (!cached.walletInfo.contains(netIt.key()))
                    {
                        // New network — always dirty
                        m_dirty = true;
                    }
                    else
                    {
                        // Existing network — check if anything actually changed
                        const auto &old = cached.walletInfo.value(netIt.key());
                        const auto &neu = netIt.value();
                        if (old.address != neu.address
                            || old.networkInfo.size() != neu.networkInfo.size())
                        {
                            m_dirty = true;
                        }
                        else
                        {
                            for (int i = 0; i < old.networkInfo.size(); ++i)
                            {
                                const auto &ot = old.networkInfo[i];
                                const auto &nt = neu.networkInfo[i];
                                if (ot.tokenName != nt.tokenName
                                    || ot.value != nt.value
                                    || ot.datoshi != nt.datoshi
                                    || ot.ticker != nt.ticker
                                    || ot.network != nt.network
                                    || ot.availableDatoshi != nt.availableDatoshi
                                    || ot.availableCoins != nt.availableCoins)
                                {
                                    m_dirty = true;
                                    break;
                                }
                            }
                        }
                    }
                }
                cached.walletInfo.insert(netIt.key(), netIt.value());
            }
        }

        bool newIsLoad = !cached.walletInfo.isEmpty();
        if (cached.isLoad != newIsLoad)
        {
            cached.isLoad = newIsLoad;
            m_dirty = true;
        }
    }

    if (m_dirty)
    {
        writeToDisk();
    }
}

// ---------------------------------------------------------------------------
// Validation
// ---------------------------------------------------------------------------

bool DapWalletCache::isNetworkDataValid(const CommonWallet::WalletNetworkInfo &netInfo) const
{
    return netInfo.isLoad
        && !netInfo.network.isEmpty()
        && !netInfo.address.isEmpty();
}

// ---------------------------------------------------------------------------
// hasCachedData
// ---------------------------------------------------------------------------

bool DapWalletCache::hasCachedData() const
{
    if (!m_cachedData.isEmpty())
    {
        return true;
    }
    // After load() has been called, trust m_cachedData — no need to re-check disk
    if (m_loaded)
    {
        return false;
    }
    // File exists on disk but hasn't been loaded yet — only trust it if not corrupted
    return !m_cacheFileCorrupted && QFile::exists(m_cacheFilePath);
}

// ---------------------------------------------------------------------------
// Disk I/O
// ---------------------------------------------------------------------------

QJsonDocument DapWalletCache::buildDocument() const
{
    QJsonObject walletsObj;
    for (auto it = m_cachedData.begin(); it != m_cachedData.end(); ++it)
    {
        walletsObj.insert(it.key(), walletInfoToJson(it.value()));
    }

    QJsonObject root;
    root.insert("version", 1);
    root.insert("wallets", walletsObj);

    return QJsonDocument(root);
}

void DapWalletCache::writeToDisk()
{
    // If all wallets were removed, delete the cache file
    if (m_cachedData.isEmpty())
    {
        if (QFile::exists(m_cacheFilePath))
        {
            QFile::remove(m_cacheFilePath);
            qDebug() << LOG_PREFIX << "All wallets removed — cache file deleted";
        }
        m_lastWrittenJson.clear();
        m_dirty = false;
        return;
    }

    QJsonDocument doc = buildDocument();
    QByteArray json = doc.toJson(QJsonDocument::Indented);

    // Skip write if content is identical to last written version
    if (json == m_lastWrittenJson)
    {
        return;
    }

    // Ensure directory exists before writing
    QFileInfo fileInfo(m_cacheFilePath);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists())
    {
        if (!dir.mkpath("."))
        {
            qWarning() << LOG_PREFIX << "Failed to create cache directory:" << dir.absolutePath();
            return;
        }
    }

    // Atomic write: write to temp file, then rename.
    // QSaveFile ensures the target is not corrupted if the app crashes mid-write.
    QSaveFile file(m_cacheFilePath);
    if (!file.open(QIODevice::WriteOnly))
    {
        qWarning() << LOG_PREFIX << "Failed to open cache file for writing:" << m_cacheFilePath
                    << "Error:" << file.errorString();
        return;
    }

    file.write(json);

    if (!file.commit())
    {
        qWarning() << LOG_PREFIX << "Failed to commit cache file:" << m_cacheFilePath;
        return;
    }

    m_lastWrittenJson = json;
    m_cacheFileCorrupted = false;
    m_dirty = false;
    qDebug() << LOG_PREFIX << "Cache updated:" << m_cachedData.size() << "wallets";
}

// ---------------------------------------------------------------------------
// Serialization helpers
// ---------------------------------------------------------------------------

QJsonObject DapWalletCache::walletInfoToJson(const CommonWallet::WalletInfo &info) const
{
    QJsonObject obj;
    obj.insert("walletName", info.walletName);
    obj.insert("status", info.status);
    obj.insert("path", info.path);
    obj.insert("publicKeyHash", info.publicKeyHash);
    obj.insert("walletSign", info.walletSign);
    obj.insert("isSignDeprecated", info.isSignDeprecated);
    obj.insert("isNodeWallet", info.isNodeWallet);
    obj.insert("isMigrate", info.isMigrate);

    QJsonObject networksObj;
    for (auto it = info.walletInfo.begin(); it != info.walletInfo.end(); ++it)
    {
        networksObj.insert(it.key(), networkInfoToJson(it.value()));
    }
    obj.insert("networks", networksObj);

    return obj;
}

CommonWallet::WalletInfo DapWalletCache::walletInfoFromJson(const QJsonObject &obj) const
{
    CommonWallet::WalletInfo info;
    info.walletName = obj.value("walletName").toString();
    info.status = obj.value("status").toString();
    info.path = obj.value("path").toString();
    info.publicKeyHash = obj.value("publicKeyHash").toString();
    info.walletSign = obj.value("walletSign").toString();
    info.isSignDeprecated = obj.value("isSignDeprecated").toBool();
    info.isNodeWallet = obj.value("isNodeWallet").toBool();
    info.isMigrate = obj.value("isMigrate").toBool();

    QJsonObject networksObj = obj.value("networks").toObject();
    for (auto it = networksObj.begin(); it != networksObj.end(); ++it)
    {
        CommonWallet::WalletNetworkInfo netInfo = networkInfoFromJson(it.value().toObject());
        info.walletInfo.insert(it.key(), netInfo);
    }

    info.isLoad = !info.walletInfo.isEmpty();
    return info;
}

QJsonObject DapWalletCache::networkInfoToJson(const CommonWallet::WalletNetworkInfo &netInfo) const
{
    QJsonObject obj;
    obj.insert("network", netInfo.network);
    obj.insert("address", netInfo.address);

    QJsonArray tokensArr;
    for (const auto &token : netInfo.networkInfo)
    {
        tokensArr.append(tokenInfoToJson(token));
    }
    obj.insert("tokens", tokensArr);

    return obj;
}

CommonWallet::WalletNetworkInfo DapWalletCache::networkInfoFromJson(const QJsonObject &obj) const
{
    CommonWallet::WalletNetworkInfo netInfo;
    netInfo.network = obj.value("network").toString();
    netInfo.address = obj.value("address").toString();
    netInfo.isLoad = true;

    QJsonArray tokensArr = obj.value("tokens").toArray();
    for (const auto &tokenVal : tokensArr)
    {
        netInfo.networkInfo.append(tokenInfoFromJson(tokenVal.toObject()));
    }

    return netInfo;
}

QJsonObject DapWalletCache::tokenInfoToJson(const CommonWallet::WalletTokensInfo &tokenInfo) const
{
    QJsonObject obj;
    obj.insert("tokenName", tokenInfo.tokenName);
    obj.insert("value", tokenInfo.value);
    obj.insert("datoshi", tokenInfo.datoshi);
    obj.insert("ticker", tokenInfo.ticker);
    obj.insert("network", tokenInfo.network);
    obj.insert("availableDatoshi", tokenInfo.availableDatoshi);
    obj.insert("availableCoins", tokenInfo.availableCoins);
    return obj;
}

CommonWallet::WalletTokensInfo DapWalletCache::tokenInfoFromJson(const QJsonObject &obj) const
{
    CommonWallet::WalletTokensInfo tokenInfo;
    tokenInfo.tokenName = obj.value("tokenName").toString();
    tokenInfo.value = obj.value("value").toString();
    tokenInfo.datoshi = obj.value("datoshi").toString();
    tokenInfo.ticker = obj.value("ticker").toString();
    tokenInfo.network = obj.value("network").toString();
    tokenInfo.availableDatoshi = obj.value("availableDatoshi").toString();
    tokenInfo.availableCoins = obj.value("availableCoins").toString();
    tokenInfo.isLoad = true;
    return tokenInfo;
}
