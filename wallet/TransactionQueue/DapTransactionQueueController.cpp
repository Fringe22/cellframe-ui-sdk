#include "DapTransactionQueueController.h"
#include "UIFormatters/DapUIFormatterFactory.h"
#include "Helpers/OperationContext.h"
#include "handlers/DapRequestBoundary.h"
#include "DapPlatformNotifier.h"
#include <QVariant>
#include <QFile>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDir>
#include "../DapTypes/DapCoin.h"
#include "../DapTypes/DapExpConvert.h"
#include "CommandKeys.h"
#include "Factory/DapTaskRunner.h"
#include "Dispatcher/AppCommandRunner.h"
#include "handlers/Core/SessionRegistry.h"
#include "DataManager/DapDataManager.h"

#define INFO qInfo() << "[Queue]"
#define DEBUG qDebug() << "[Queue]"
#define WARNING qWarning() << "[Queue]"

namespace
{
using RemovalReason = DapTransactionQueueController::RemovalReason;

RemovalReason removalReasonFromString(const QString& value)
{
    const QString lower = value.toLower();
    if(lower == "no_hash") return RemovalReason::NoHash;
    if(lower == "invalid_hash") return RemovalReason::InvalidHash;
    if(lower == "creation_failed") return RemovalReason::CreationFailed;
    if(lower == "manual_request") return RemovalReason::ManualRequest;
    if(lower == "insufficient_funds") return RemovalReason::InsufficientFunds;
    if(lower == "ledger_cleanup") return RemovalReason::LedgerCleanup;
    if(lower == "timeout") return RemovalReason::Timeout;
    if(lower == "mempool_left") return RemovalReason::MempoolLeft;
    if(lower == "session_closed") return RemovalReason::SessionClosed;
    
    bool ok = false;
    const int numericValue = value.toInt(&ok);
    if(ok && numericValue >= 0 && numericValue <= static_cast<int>(RemovalReason::SessionClosed))
    {
        return static_cast<RemovalReason>(numericValue);
    }
    return RemovalReason::Unknown;
}

qint64 jsonValueToInt64(const QJsonValue& value)
{
    if(value.isDouble()) return static_cast<qint64>(value.toDouble());
    if(value.isString())
    {
        bool ok = false;
        qint64 parsed = value.toString().toLongLong(&ok);
        if(ok) return parsed;
    }
    return value.toVariant().toLongLong();
}
}

QString DapTransactionQueueController::removalReasonToString(RemovalReason reason)
{
    switch(reason)
    {
    case RemovalReason::NoHash: return "no_hash";
    case RemovalReason::InvalidHash: return "invalid_hash";
    case RemovalReason::CreationFailed: return "creation_failed";
    case RemovalReason::ManualRequest: return "manual_request";
    case RemovalReason::InsufficientFunds: return "insufficient_funds";
    case RemovalReason::LedgerCleanup: return "ledger_cleanup";
    case RemovalReason::Timeout: return "timeout";
    case RemovalReason::MempoolLeft: return "mempool_left";
    case RemovalReason::SessionClosed: return "session_closed";
    default: return "unknown";
    }
}

int DapTransactionQueueController::removalReasonToCode(RemovalReason reason)
{
    return static_cast<int>(reason);
}

DapTransactionQueueController* DapTransactionQueueController::s_instance = nullptr;

DapTransactionQueueController::DapTransactionQueueController(QObject* parent)
    : QObject(parent)
    , m_requestTimer(new QTimer())
{
}

DapTransactionQueueController::~DapTransactionQueueController()
{
    delete m_requestTimer;
}

DapTransactionQueueController* DapTransactionQueueController::getTransactionController()
{
    bool wasNull = !s_instance;
    if(!s_instance)
    {
        s_instance = new DapTransactionQueueController();
    }
    return s_instance;
}

void DapTransactionQueueController::deleteTransactionController()
{
    if(s_instance)
    {
        delete s_instance;
        s_instance = nullptr;
    }
}

void DapTransactionQueueController::onInit()
{
    DEBUG << "onInit";
    if(pruneRemovedHistory())
    {
        saveRemovedHistory();
    }
    if(!m_queue.isEmpty())
    {
        tryStartTransactions();
        tryUpdateInfo();
    }
    m_requestTimer->start(TIMEOUT_REQUEST);
    connect(m_requestTimer, &QTimer::timeout, this, &DapTransactionQueueController::updateInfoHash);
}

void DapTransactionQueueController::tryStartTransactions()
{
    for(const QString& walletAddr : m_queue.keys())
    {
        auto& list = m_queue[walletAddr];
        if(list.isEmpty())
        {
            WARNING << QString("Empty queue for wallet %1, removing").arg(walletAddr);
            m_queue.remove(walletAddr);
            continue;
        }
        
        QueuedOperation& op = list.first();
        if(op.txHash.empty())
        {
            clearCurrentOperation(walletAddr, RemovalReason::NoHash);
        }
    }
}

void DapTransactionQueueController::updateInfoHash()
{
    using namespace CommandExecution;
    
    for(const QString& walletAddr : m_queue.keys())
    {
        QueuedOperation& op = m_queue[walletAddr].first();
        if(!op.txHash.empty())
        {
            if(!REGULAR_HASH.match(QString::fromStdString(op.txHash)).hasMatch())
            {
                WARNING << QString("Invalid hash for %1 on wallet %2")
                           .arg(QString::fromStdString(op.commandName), walletAddr);
                clearCurrentOperation(walletAddr, RemovalReason::InvalidHash);
            }
            else
            {
                auto netIt = op.effectiveParams.find(Dap::KeysParam::NETWORK_NAME);
                QString network = (netIt != op.effectiveParams.end()) ? QString::fromStdString(netIt->second) : QString();
                QVariantMap request = {
                    {Dap::KeysParam::NETWORK_NAME, network},
                    {Dap::KeysParam::TX_HASH, QString::fromStdString(op.txHash)},
                    {Dap::KeysParam::NODE_URL, QString::fromStdString(op.nodeUrl)}
                };

                // Get session from operation or fallback to System session
                // (this is background monitoring, not user-initiated)
                auto* session = SessionRegistry::instance()->findSession(op.sessionId);
                if(!session)
                {
                    session = SessionRegistry::instance()->systemSession();
                }
                
                // Execute mempool check via dispatcher for history recording
                AppCommandRunner::runWithSession("MempoolCheckCommand", request, session,
                    this, &DapTransactionQueueController::transactionDataReceived);
            }
        }
    }
}

// ==================== Serialization ====================

QJsonDocument DapTransactionQueueController::getJsonQueue() const
{
    QJsonArray mainArray;
    for(auto it = m_queue.constBegin(); it != m_queue.constEnd(); ++it)
    {
        QJsonObject walletObj;
        walletObj["walletAddress"] = it.key();
        
        QJsonArray opsArray;
        for(const QueuedOperation& op : it.value())
        {
            // Skip external operations - they are in-memory only
            if(op.isExternal) continue;
            
            QJsonObject obj = QJsonDocument::fromJson(QByteArray::fromStdString(op.toJsonString())).object();
            opsArray.append(obj);
        }
        walletObj["operations"] = opsArray;
        mainArray.append(walletObj);
    }
    return QJsonDocument(mainArray);
}

void DapTransactionQueueController::queueFromJson(const QJsonDocument& document)
{
    m_queue.clear();
    if(document.isEmpty() || !document.isArray()) return;
    
    auto* sessionRegistry = CommandExecution::SessionRegistry::instance();
    const QJsonArray mainArray = document.array();
    
    for(const QJsonValue& walletValue : mainArray)
    {
        QJsonObject walletObj = walletValue.toObject();
        QString walletAddr = walletObj["walletAddress"].toString();
        if(walletAddr.isEmpty()) continue;
        
        QVector<QueuedOperation> ops;
        QJsonArray opsArray = walletObj["operations"].toArray();
        
        for(const QJsonValue& opValue : opsArray)
        {
            QByteArray jsonBytes = QJsonDocument(opValue.toObject()).toJson(QJsonDocument::Compact);
            QueuedOperation op = OperationContext::fromJsonString(std::string(jsonBytes.constData(), jsonBytes.size()));

            // Session validation on restore
            bool sessionValid = true;
            if(!op.sessionId.empty() &&
                op.sessionId != CommandExecution::SessionRegistry::UI_SESSION_ID)
            {
                // Web3 session - check if still active
                if(!sessionRegistry->isSessionActive(op.sessionId))
                {
                    INFO << "Session" << QString::fromStdString(op.sessionId) << "closed, cancelling operation:" << QString::fromStdString(op.queueHash);
                    sessionValid = false;
                    
                    // Record as removed
                    RemovedOperation removed;
                    removed.commandName = QString::fromStdString(op.commandName);
                    removed.queueHash = QString::fromStdString(op.queueHash);
                    removed.sessionId = QString::fromStdString(op.sessionId);
                    removed.walletAddress = QString::fromStdString(op.walletAddress);
                    removed.createdAt = op.createdAt;
                    removed.removedAt = QDateTime::currentSecsSinceEpoch();
                    removed.reason = RemovalReason::SessionClosed;
                    m_removedHistory[walletAddr].append(removed);
                }
            }
            
            if(sessionValid)
            {
                ops.append(op);
            }
        }
        
        if(!ops.isEmpty())
        {
            m_queue.insert(walletAddr, ops);
        }
    }
}

QJsonDocument DapTransactionQueueController::getRemovedHistoryJson() const
{
    QJsonArray mainArray;
    for(auto it = m_removedHistory.constBegin(); it != m_removedHistory.constEnd(); ++it)
    {
        QJsonObject walletObj;
        walletObj["walletAddress"] = it.key();
        
        QJsonArray removedArray;
        for(const RemovedOperation& item : it.value())
        {
            QJsonObject entry;
            entry["commandName"] = item.commandName;
            entry["queueHash"] = item.queueHash;
            entry["sessionId"] = item.sessionId;
            entry["txHash"] = item.txHash;
            entry["walletAddress"] = item.walletAddress;
            entry["createdAt"] = item.createdAt;
            entry["removedAt"] = item.removedAt;
            entry["reason"] = removalReasonToString(item.reason);
            removedArray.append(entry);
        }
        walletObj["removed"] = removedArray;
        mainArray.append(walletObj);
    }
    return QJsonDocument(mainArray);
}

void DapTransactionQueueController::removedHistoryFromJson(const QJsonDocument& document)
{
    m_removedHistory.clear();
    if(document.isEmpty() || !document.isArray()) return;
    
    for(const QJsonValue& walletValue : document.array())
    {
        QJsonObject walletObj = walletValue.toObject();
        QString walletAddr = walletObj["walletAddress"].toString();
        if(walletAddr.isEmpty()) continue;
        
        QVector<RemovedOperation> history;
        for(const QJsonValue& entryValue : walletObj["removed"].toArray())
        {
            QJsonObject entry = entryValue.toObject();
            RemovedOperation removed;
            removed.commandName = entry["commandName"].toString();
            removed.queueHash = entry["queueHash"].toString();
            removed.sessionId = entry["sessionId"].toString();
            removed.txHash = entry["txHash"].toString();
            removed.walletAddress = entry["walletAddress"].toString();
            removed.createdAt = jsonValueToInt64(entry["createdAt"]);
            removed.removedAt = jsonValueToInt64(entry["removedAt"]);
            removed.reason = removalReasonFromString(entry["reason"].toString());
            history.append(removed);
        }
        m_removedHistory.insert(walletAddr, history);
    }
}

bool DapTransactionQueueController::pruneRemovedHistory()
{
    bool changed = false;
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    
    for(auto it = m_removedHistory.begin(); it != m_removedHistory.end();)
    {
        auto& items = it.value();
        for(int i = items.size() - 1; i >= 0; --i)
        {
            qint64 refTime = items[i].removedAt > 0 ? items[i].removedAt : items[i].createdAt;
            if(refTime > 0 && now - refTime > REMOVED_HISTORY_RETENTION_SECS)
            {
                items.remove(i);
                changed = true;
            }
        }
        if(items.isEmpty())
        {
            it = m_removedHistory.erase(it);
            changed = true;
        }
        else
        {
            ++it;
        }
    }
    return changed;
}

void DapTransactionQueueController::recordRemovedOperation(const QString& walletAddr, 
                                                           const QueuedOperation& op, 
                                                           RemovalReason reason)
{
    RemovedOperation removed;
    removed.commandName = QString::fromStdString(op.commandName);
    removed.queueHash = QString::fromStdString(op.queueHash);
    removed.sessionId = QString::fromStdString(op.sessionId);
    removed.txHash = QString::fromStdString(op.txHash);
    removed.walletAddress = QString::fromStdString(op.walletAddress);
    removed.createdAt = op.createdAt;
    removed.removedAt = QDateTime::currentSecsSinceEpoch();
    removed.reason = reason;
    m_removedHistory[walletAddr].append(removed);
}

// ==================== File Operations ====================

void DapTransactionQueueController::saveToFile()
{
    if(m_pathToSave.isEmpty())
    {
        DEBUG << "File path not set";
        return;
    }
    
    QFile file(m_pathToSave + "/" + FILE_NAME);
    if(!file.open(QIODevice::WriteOnly))
    {
        WARNING << "Cannot create queue file";
        return;
    }
    file.write(getJsonQueue().toJson());
    file.close();
}

void DapTransactionQueueController::loadFromFile()
{
    if(m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + FILE_NAME);
    if(!file.open(QIODevice::ReadOnly)) return;
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if(!doc.isNull())
    {
        queueFromJson(doc);
    }
}

void DapTransactionQueueController::saveRemovedHistory()
{
    if(m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + REMOVED_FILE_NAME);
    if(!file.open(QIODevice::WriteOnly))
    {
        WARNING << "Cannot create removed history file";
        return;
    }
    file.write(getRemovedHistoryJson().toJson());
    file.close();
}

void DapTransactionQueueController::loadRemovedHistory()
{
    m_removedHistory.clear();
    if(m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + REMOVED_FILE_NAME);
    if(!file.exists() || !file.open(QIODevice::ReadOnly)) return;
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if(!doc.isNull())
    {
        removedHistoryFromJson(doc);
    }
}

// ==================== Queue Operations ====================

void DapTransactionQueueController::setTransactionHash(const QString& walletAddr, const QString& hash)
{
    if(!m_queue.contains(walletAddr)) return;
    
    if(!REGULAR_HASH.match(hash).hasMatch())
    {
        WARNING << "Invalid hash for wallet" << walletAddr;
        clearCurrentOperation(walletAddr, RemovalReason::InvalidHash);
        return;
    }

    m_queue[walletAddr][0].txHash = hash.toStdString();
    m_queue[walletAddr][0].startTime = QDateTime::currentSecsSinceEpoch();
    
    tryUpdateInfo();
    saveToFile();

    dapNotifyInfo(QObject::tr("Transaction sent to mempool (wallet %1)")
                      .arg(walletAddr));
}

bool DapTransactionQueueController::isReady(const QString& walletAddr)
{
    if(!m_queue.contains(walletAddr) || m_queue.value(walletAddr).isEmpty())
    {
        return true;
    }
    return m_queue.value(walletAddr).first().txHash.empty();
}

void DapTransactionQueueController::addOperation(const QueuedOperation& op, bool signalUpdate)
{
    QMutexLocker locker(&m_mutex);
    
    INFO << "Adding operation:" << QString::fromStdString(op.commandName) << "wallet:" << QString::fromStdString(op.walletAddress) << "hash:" << QString::fromStdString(op.queueHash);

    if(!op.txHash.empty() && !REGULAR_HASH.match(QString::fromStdString(op.txHash)).hasMatch())
    {
        WARNING << "[addOperation] Invalid hash in operation" << QString::fromStdString(op.queueHash);
        return;
    }

    QString walletAddr = QString::fromStdString(op.walletAddress);
    if(walletAddr.isEmpty())
    {
        WARNING << "[addOperation] No wallet address in operation";
        return;
    }
    
    if(m_queue.contains(walletAddr))
    {
        m_queue[walletAddr].append(op);
    }
    else
    {
        m_queue.insert(walletAddr, {op});
    }
    
    saveToFile();

    dapNotifyInfo(QObject::tr("Transaction queued for wallet %1")
                      .arg(walletAddr));

    if(signalUpdate)
    {
        tryUpdateInfo(walletAddr);
    }
}

void DapTransactionQueueController::executeNextOperation(const QString& walletAddr)
{
    if(m_queue.isEmpty() || !m_queue.contains(walletAddr)) return;
    
    QueuedOperation& op = m_queue[walletAddr].first();
    if(!op.txHash.empty() || op.isExecuting) return;

    op.isExecuting = true;

    // Find session
    auto* sessionRegistry = CommandExecution::SessionRegistry::instance();
    auto* session = sessionRegistry->findSession(op.sessionId);
    
    if(!session)
    {
        WARNING << "Session" << QString::fromStdString(op.sessionId) << "not found, cancelling operation";
        clearCurrentOperation(walletAddr, RemovalReason::SessionClosed);
        return;
    }

    INFO << "Executing queued operation:" << QString::fromStdString(op.commandName) << "for wallet:" << walletAddr;
    
    Q_ASSERT_X(m_dataManager, "DapTransactionQueueController", 
               "DataManager not set. Call setDataManager() before executing operations.");
    const auto& config = m_dataManager->nodeConfig();
    
    // Get wallet info - need wallet_name and network for proper token balance
    auto walletIt = op.effectiveParams.find(Dap::KeysParam::WALLET_NAME);
    auto networkIt = op.effectiveParams.find(Dap::KeysParam::NETWORK_NAME);
    QString walletName = (walletIt != op.effectiveParams.end()) ? QString::fromStdString(walletIt->second) : QString();
    QString network = (networkIt != op.effectiveParams.end()) ? QString::fromStdString(networkIt->second) : QString();
    
    QVariantMap request = {
        {Dap::KeysParam::WALLET_ADDRESS, walletAddr},
        {Dap::KeysParam::WALLET_NAME, walletName},
        {Dap::KeysParam::NETWORK_NAME, network}
    };
    
    AppCommandRunner::runWithSession("DapGetWalletInfoCommand", request, session,
        this, &DapTransactionQueueController::walletInfoReceived);
}

void DapTransactionQueueController::clearCurrentOperation(const QString& walletAddr, RemovalReason reason)
{
    INFO << "Removing operation from wallet" << walletAddr << "reason:" << removalReasonToString(reason);
    
    if(!m_queue.contains(walletAddr))
    {
        WARNING << "No queue for wallet" << walletAddr;
        return;
    }
    
    auto& queue = m_queue[walletAddr];
    if(queue.isEmpty())
    {
        WARNING << "Empty queue for wallet" << walletAddr;
        return;
    }
    
    recordRemovedOperation(walletAddr, queue.first(), reason);
    queue.removeFirst();
    
    if(queue.isEmpty())
    {
        m_queue.remove(walletAddr);
    }
    else
    {
        executeNextOperation(walletAddr);
    }
    
    saveToFile();
    saveRemovedHistory();
    tryUpdateInfo(walletAddr);
}

void DapTransactionQueueController::addExternalMempoolOperation(const QString& walletAddr, const QString& txHash, 
                                                                 const QString& network, const QString& commandName)
{
    // Check if we already have this tx in queue (local or external)
    if(m_queue.contains(walletAddr))
    {
        for(const auto& op : m_queue[walletAddr])
        {
            if(QString::fromStdString(op.txHash) == txHash)
            {
                return; // Already tracked
            }
        }
    }
    
    // Create external operation (in-memory only)
    QueuedOperation op;
    op.commandName = commandName.toStdString();
    op.txHash = txHash.toStdString();
    op.walletAddress = walletAddr.toStdString();
    op.isExternal = true;  // Mark as external - won't be saved to file
    op.createdAt = QDateTime::currentSecsSinceEpoch();
    op.effectiveParams[Dap::KeysParam::NETWORK_NAME] = network.toStdString();
    
    m_queue[walletAddr].append(op);
    
    // NO saveToFile() - external operations are in-memory only
    emit queueUpdated(walletAddr);
}

void DapTransactionQueueController::clearExternalOperations(const QString& walletAddr)
{
    if(!m_queue.contains(walletAddr)) return;
    
    auto& queue = m_queue[walletAddr];
    queue.erase(
        std::remove_if(queue.begin(), queue.end(),
            [](const QueuedOperation& op) { return op.isExternal; }),
        queue.end());
    
    if(queue.isEmpty())
    {
        m_queue.remove(walletAddr);
    }
    
    // NO saveToFile() - external operations were never saved
    emit queueUpdated(walletAddr);
}

void DapTransactionQueueController::createTransactionRespond(const QVariant& rcvData)
{
    // Legacy: extract wallet address from response
    QJsonDocument doc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject obj = doc.object();
    
    if(obj.contains("error"))
    {
        DEBUG << "Transaction error:" << obj["error"];
    }
    
    QJsonObject result = obj["result"].toObject();
    QString walletAddr = result[Dap::KeysParam::WALLET_ADDRESS].toString();
    QString hash = result[Dap::KeysParam::TX_HASH].toString();
    
    if(walletAddr.isEmpty())
    {
        WARNING << "No wallet address in response";
        return;
    }
    
    if(hash.isEmpty())
    {
        if(m_queue.contains(walletAddr))
        {
            clearCurrentOperation(walletAddr, RemovalReason::CreationFailed);
        }
    }
    else
    {
        setTransactionHash(walletAddr, hash);
    }
}

void DapTransactionQueueController::createTransactionRespond(const QVariant& rcvData, 
                                                              const QueuedOperation& op)
{
    QJsonDocument doc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject obj = doc.object();
    
    if(obj.contains("error"))
    {
        DEBUG << "Transaction error:" << obj["error"];
    }

    QString walletAddr = QString::fromStdString(op.walletAddress);
    if(walletAddr.isEmpty())
    {
        WARNING << "walletAddress is empty in operation context, queueHash:" << QString::fromStdString(op.queueHash);
        return;
    }

    // Handle both object and array formats for "result"
    // (SrvDex commands return result as array)
    QJsonObject resultObj;
    QJsonValue resultValue = obj["result"];
    if(resultValue.isObject())
    {
        resultObj = resultValue.toObject();
    }
    else if(resultValue.isArray())
    {
        QJsonArray resultArray = resultValue.toArray();
        if(!resultArray.isEmpty())
        {
            resultObj = resultArray.first().toObject();
        }
    }

    QString hash = resultObj.value(Dap::KeysParam::TX_HASH).toString();

    INFO << "Transaction respond: wallet=" << walletAddr << "txHash=" << hash;

    if(hash.isEmpty())
    {
        if(m_queue.contains(walletAddr))
        {
            clearCurrentOperation(walletAddr, RemovalReason::CreationFailed);
        }
    }
    else
    {
        setTransactionHash(walletAddr, hash);
    }
}

void DapTransactionQueueController::tryUpdateInfo(const QString& addr)
{
    emit queueUpdated(addr);
}

QJsonArray DapTransactionQueueController::getHistoryInfo(const QString& addr)
{
    QJsonArray result;
    int position = 0;
    
    for(const QueuedOperation& op : m_queue.value(addr))
    {
        // Delegate formatting to UIFormatter - clean separation of concerns
        QJsonObject item = DapUIFormatterFactory::instance()->formatForQueueList(QString::fromStdString(op.commandName), op);

        // Add queue-specific fields (position, tx status)
        item["queue_position"] = position++;

        // Determine status: Pending (in mempool) vs Queued (waiting in queue)
        bool inMempool = !op.txHash.empty();
        item["tx_hash"] = inMempool ? QString::fromStdString(op.txHash) : "UNKNOWN";
        item["status"] = inMempool ? "Pending" : "Queued";

        result.append(item);
    }
    
    return result;
}

void DapTransactionQueueController::transactionDataReceived(const QVariant& requestData)
{
    QJsonDocument doc = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject result = doc.object()["result"].toObject();
    
    if(!(result.contains("datum_hash") || result.contains("hash")) || !result.contains("net"))
    {
        WARNING << "Incorrect transaction data";
        return;
    }
    
    QString networkName = result["net"].toString();
    QString hash = result.contains("datum_hash") ? result["datum_hash"].toString() : result["hash"].toString();
    QString source = result["source"].toString();
    
    bool inMempool = (source == "mempool");
    QString noErrorText = result["ledger_response_code"].toString("No error");
    bool isError = !noErrorText.contains("No error");
    
    if(isError)
    {
        INFO << "Transaction" << hash << "rejected:" << noErrorText;
        dapNotifyError(QObject::tr("Transaction %1 rejected: %2")
                           .arg(hash, noErrorText));
    }
    else if(!inMempool)
    {
        INFO << "Transaction" << hash << "from" << networkName << "left mempool, proceeding to next";
        dapNotifyInfo(QObject::tr("Transaction confirmed in %1")
                          .arg(networkName));
    }
    else
    {
        INFO << "Transaction" << hash << "from" << networkName << "still in mempool";
    }
    
    qint64 currentTime = QDateTime::currentSecsSinceEpoch();  // Use seconds to match TIMEOUT_TRANSACTION
    for(const QString& walletAddr : m_queue.keys())
    {
        const auto& ops = m_queue[walletAddr];
        if(ops.isEmpty())
        {
            m_queue.remove(walletAddr);
            continue;
        }
        
        const QueuedOperation& op = ops.first();
        if(hash != QString::fromStdString(op.txHash)) continue;
        
        if(!inMempool || isError || currentTime - op.startTime >= TIMEOUT_TRANSACTION)
        {
            if(isCurrentTransaction(walletAddr, hash))
            {
                RemovalReason reason = inMempool ? RemovalReason::Timeout : RemovalReason::MempoolLeft;
                clearCurrentOperation(walletAddr, reason);
            }
        }
    }
}

void DapTransactionQueueController::walletInfoReceived(const QVariant& requestData)
{
    QJsonDocument doc = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject obj = doc.object();
    
    if(!obj.contains("result"))
    {
        WARNING << "No result in wallet info response";
        return;
    }
    
    QJsonObject result = obj["result"].toObject();
    QString walletAddr = result[Dap::JsonKeys::WALLET_ADDRESS].toString();
    
    if(!m_queue.contains(walletAddr))
    {
        return;
    }
    
    QueuedOperation& op = m_queue[walletAddr].first();
    op.isExecuting = false;
    
    // Try different JSON structures - command may return network as object or in networks array
    QJsonObject networks = result[Dap::JsonKeys::NETWORK].toObject();
    QJsonArray tokensArray = networks[Dap::JsonKeys::TOKENS].toArray();
    
    // If tokens not found in network object, try networks array
    if(tokensArray.isEmpty() && result.contains("networks"))
    {
        QJsonArray networksArr = result["networks"].toArray();
        auto netIt = op.effectiveParams.find(Dap::KeysParam::NETWORK_NAME);
        QString opNetwork = (netIt != op.effectiveParams.end()) ? QString::fromStdString(netIt->second) : QString();
        for(const QJsonValue& netVal : networksArr)
        {
            QJsonObject netObj = netVal.toObject();
            if(netObj["network"].toString() == opNetwork || netObj["name"].toString() == opNetwork)
            {
                tokensArray = netObj[Dap::JsonKeys::TOKENS].toArray();
                break;
            }
        }
    }
    
    if(tokensArray.isEmpty())
    {
        WARNING << "No tokens found for wallet" << walletAddr;
    }
    
    // Use effective params (contains enriched data)
    QVariantMap params = Dap::toVariantMap(op.effectiveParams);

    // Check balance
    QString tokenName = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString valueStr = params.value(Dap::KeysParam::AMOUNT).toString();
    QString nativeTicker = QString::fromStdString(op.nativeTicker);
    QString feeNet = QString::fromStdString(op.feeNet);
    
    // DIAGNOSTIC LOGGING: Operation context details
    DEBUG << "[walletInfoReceived] === BALANCE CHECK DIAGNOSTICS ===";
    DEBUG << "[walletInfoReceived] Operation:" << QString::fromStdString(op.commandName) << "queueHash:" << QString::fromStdString(op.queueHash);
    DEBUG << "[walletInfoReceived] tokenName (TOKEN_NAME):" << tokenName;
    DEBUG << "[walletInfoReceived] amount (raw):" << params.value(Dap::KeysParam::AMOUNT).toString();
    DEBUG << "[walletInfoReceived] nativeTicker (from op context):" << nativeTicker;
    DEBUG << "[walletInfoReceived] feeNet (from op context):" << feeNet;
    DEBUG << "[walletInfoReceived] fee (from params):" << params.value(Dap::KeysParam::FEE).toString();
    
    // Log all effective params for debugging
    DEBUG << "[walletInfoReceived] All effectiveParams keys:" << params.keys();
    
    if (DapExpConvert::isExp(valueStr.toStdString())) valueStr = QString::fromStdString(DapExpConvert::expToFixed(valueStr.toStdString()));
    if (DapExpConvert::isDatoshi(valueStr.toStdString())) valueStr = QString::fromStdString(DapExpConvert::datoshiToCoins(valueStr.toStdString()));

    DEBUG << "[walletInfoReceived] amount (converted):" << valueStr;

    QMap<QString, Dap::Coin> balances;
    for(const QJsonValue& tv : tokensArray)
    {
        QJsonObject t = tv.toObject();
        QString tName = t["tokenName"].toString();
        QString tBalance = t["balance"].toString();
        balances[tName] = Dap::Coin(tBalance.toStdString());
        DEBUG << "[walletInfoReceived]   - Token:" << tName << "balance:" << tBalance;
    }
    
    auto checkBalance = [&balances](const QString& ticker, const QString& amount) -> bool {
        if(!balances.contains(ticker))
        {
            return false;
        }
        Dap::Coin required(amount.toStdString());
        Dap::Coin available = balances[ticker];
        bool result = available > required;
        qDebug() << "[Queue] [checkBalance] Token:" << ticker
                 << "available:" << QString::fromStdString(available.toCoinsString())
                 << "required:" << QString::fromStdString(required.toCoinsString())
                 << "result (available > required):" << result;
        return result;
    };
    
    // Check main value
    DEBUG << "[walletInfoReceived] Checking main token balance...";
    if (!checkBalance(tokenName, valueStr)) {
        WARNING << "[walletInfoReceived] INSUFFICIENT FUNDS for token:" << tokenName
                << "required:" << valueStr
                << "available:" << (balances.contains(tokenName) ? QString::fromStdString(balances[tokenName].toCoinsString()) : "TOKEN NOT FOUND");
        clearCurrentOperation(walletAddr, RemovalReason::InsufficientFunds);
        return;
    }
    
    // Check fees
    DEBUG << "[walletInfoReceived] Checking fee balance... nativeTicker:" << nativeTicker << "feeNet:" << feeNet;
    if (!nativeTicker.isEmpty() && !feeNet.isEmpty()) {
        if (!checkBalance(nativeTicker, feeNet)) {
            WARNING << "[walletInfoReceived] INSUFFICIENT FUNDS for fee: nativeTicker:" << nativeTicker
                    << "required feeNet:" << feeNet
                    << "available:" << (balances.contains(nativeTicker) ? QString::fromStdString(balances[nativeTicker].toCoinsString()) : "TOKEN NOT FOUND");
            clearCurrentOperation(walletAddr, RemovalReason::InsufficientFunds);
            return;
        }
    }
    
    // Check fees
    if(!nativeTicker.isEmpty() && !feeNet.isEmpty())
    {
        if(!checkBalance(nativeTicker, feeNet))
        {
            WARNING << "Insufficient funds for fee:" << nativeTicker
                    << "required:" << feeNet << "wallet:" << walletAddr;
            clearCurrentOperation(walletAddr, RemovalReason::InsufficientFunds);
            return;
        }
    }
    
    INFO << "Executing" << QString::fromStdString(op.commandName) << "for wallet" << walletAddr;
    
    // Execute the command with effective params
    // Find session for execution
    auto* session = CommandExecution::SessionRegistry::instance()->findSession(op.sessionId);

    if(!session)
    {
        WARNING << "Session" << QString::fromStdString(op.sessionId) << "not found for execution, cancelling";
        clearCurrentOperation(walletAddr, RemovalReason::SessionClosed);
        return;
    }

    // op is already OperationContext - use it directly
    QueuedOperation opCopy = op;
    QPointer<DapTransactionQueueController> self = this;

    DapTaskRunner::run(op.commandName, Dap::toJsonObject(op.effectiveParams), op, session,
        [self, opCopy](const DapJsonValue& jsonResult)
        {
            if(self)
                self->createTransactionRespond(Dap::toQVariant(jsonResult), opCopy);
        });
}

void DapTransactionQueueController::updateInfoTransaction(const QString& walletAddr, 
                                                          const QString& hash, 
                                                          const QString& ledgerTs)
{
    if(!m_queue.contains(walletAddr)) return;

    QString firstHash = QString::fromStdString(m_queue.value(walletAddr).first().txHash);
    if(firstHash == hash)
    {
        if(ledgerTs.isEmpty() || ledgerTs == "DAP_LEDGER_TX_ALREADY_CACHED")
        {
            INFO << "Ledger cleanup request for" << hash;
            if(isCurrentTransaction(walletAddr, hash))
            {
                clearCurrentOperation(walletAddr, RemovalReason::LedgerCleanup);
            }
        }
    }
}

bool DapTransactionQueueController::isCurrentTransaction(const QString& walletAddr, const QString& hash) const
{
    if(!m_queue.contains(walletAddr)) return false;
    const auto& ops = m_queue.value(walletAddr);
    return !ops.isEmpty() && QString::fromStdString(ops.first().txHash) == hash && !hash.isEmpty();
}


QVector<Command::QueueInfoConteiner> DapTransactionQueueController::getTransactionsInfo(const QString& addr)
{
    QVector<Command::QueueInfoConteiner> result;
    
    if(!m_queue.contains(addr))
    {
        return result;
    }
    
    const auto& operations = m_queue.value(addr);
    for(const QueuedOperation& op : operations)
    {
        if(!op.txHash.empty())
        {
            continue;
        }

        QVariantMap params = Dap::toVariantMap(op.effectiveParams);
        
        Command::QueueInfoConteiner info;
        QString valueStr = params.value(Dap::KeysParam::AMOUNT).toString();
        if (DapExpConvert::isExp(valueStr.toStdString())) valueStr = QString::fromStdString(DapExpConvert::expToFixed(valueStr.toStdString()));

        info.value = valueStr.toStdString();
        info.ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString().toStdString();
        info.fee = params.value(Dap::KeysParam::FEE).toString().toStdString();
        info.netFee = op.feeNet;
        info.nativeTiker = op.nativeTicker;
        info.walletAddr = addr.toStdString();
        
        result.append(info);
    }
    
    return result;
}

void DapTransactionQueueController::setPathToSaves(const QString& path, bool deferLoading)
{
    m_pathToSave = path;
    if(!deferLoading)
    {
        loadQueue();
    }
}

void DapTransactionQueueController::loadQueue()
{
    if(m_pathToSave.isEmpty())
    {
        WARNING << "Cannot load queue: path not set";
        return;
    }
    
    loadFromFile();
    loadRemovedHistory();
    if(pruneRemovedHistory())
    {
        saveRemovedHistory();
    }
}

void DapTransactionQueueController::addCommandWithoutInfoWallet(const QString& commandName)
{
    m_notChangeWalletInfoList.append(commandName);
}

QJsonObject DapTransactionQueueController::tryRemoveTransactions(const QVariant& transactions)
{
    QVariantMap params = transactions.toMap();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString queueHash = params.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    
    auto error = [](const QString& msg) -> QJsonObject {
        return {{Dap::JsonKeys::ERROR_KEY, msg}, {Dap::JsonKeys::RESULT_KEY, "Nothing deleted"}};
    };
    
    if(walletAddr.isEmpty()) return error("Wallet address not specified");
    if(!m_queue.contains(walletAddr)) return error("Wallet not found in queue");
    
    QString addParam = params.value(Dap::KeysParam::ADD_PARAM).toString();
    bool isHard = (addParam == "hard");
    QString typeRemove = params.value(Dap::KeysParam::TYPE).toString();
    
    auto& queue = m_queue[walletAddr];
    
    if(typeRemove != "all")
    {
        if(queueHash.isEmpty()) return error("Hash not specified");
        
        for(int i = 0; i < queue.size(); ++i)
        {
            if(QString::fromStdString(queue[i].queueHash) != queueHash) continue;
            
            if(i == 0 && !isHard)
            {
                return error("Transaction in mempool, use 'hard' to force remove");
            }
            
            INFO << "Removing transaction" << queueHash;
            queue.remove(i);
            
            if(queue.isEmpty())
            {
                m_queue.remove(walletAddr);
            }
            saveToFile();
            tryUpdateInfo(walletAddr);
            
            if(i == 0 && !queue.isEmpty())
            {
                executeNextOperation(walletAddr);
            }
            
            return {{"message", "Transaction removed"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        }
        return error("Transaction not found: " + queueHash);
    }
    else
    {
        if(isHard)
        {
            queue.clear();
            m_queue.remove(walletAddr);
            return {{"message", "Queue cleared completely"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        }
        else
        {
            if(queue.size() > 1)
            {
                queue.remove(1, queue.size() - 1);
            }
            return {{"message", "Queue cleared except first"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        }
    }
    saveToFile();
    tryUpdateInfo(walletAddr);
    return {{"message", "Done"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
}
