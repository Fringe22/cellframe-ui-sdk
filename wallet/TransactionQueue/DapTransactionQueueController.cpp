#include "DapTransactionQueueController.h"
#include "UIFormatters/DapUIFormatterFactory.h"
#include <QVariant>
#include <QFile>
#include <QDateTime>
#include <QJsonObject>
#include <QDir>
#include "../DapTypes/DapCoin.h"
#include "../DapTypes/DapExpConvert.h"
#include "CommandKeys.h"
#include "Factory/DapTaskRunner.h"
#include "Dispatcher/AppCommandDispatcher.h"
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
    if (lower == "no_hash") return RemovalReason::NoHash;
    if (lower == "invalid_hash") return RemovalReason::InvalidHash;
    if (lower == "creation_failed") return RemovalReason::CreationFailed;
    if (lower == "manual_request") return RemovalReason::ManualRequest;
    if (lower == "insufficient_funds") return RemovalReason::InsufficientFunds;
    if (lower == "ledger_cleanup") return RemovalReason::LedgerCleanup;
    if (lower == "timeout") return RemovalReason::Timeout;
    if (lower == "mempool_left") return RemovalReason::MempoolLeft;
    if (lower == "session_closed") return RemovalReason::SessionClosed;
    
    bool ok = false;
    const int numericValue = value.toInt(&ok);
    if (ok && numericValue >= 0 && numericValue <= static_cast<int>(RemovalReason::SessionClosed)) {
        return static_cast<RemovalReason>(numericValue);
    }
    return RemovalReason::Unknown;
}

qint64 jsonValueToInt64(const QJsonValue& value)
{
    if (value.isDouble()) return static_cast<qint64>(value.toDouble());
    if (value.isString()) {
        bool ok = false;
        qint64 parsed = value.toString().toLongLong(&ok);
        if (ok) return parsed;
    }
    return value.toVariant().toLongLong();
}
}

QString DapTransactionQueueController::removalReasonToString(RemovalReason reason)
{
    switch (reason) {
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
    if (!s_instance) {
        s_instance = new DapTransactionQueueController();
    }
    return s_instance;
}

void DapTransactionQueueController::deleteTransactionController()
{
    if (s_instance) {
        delete s_instance;
        s_instance = nullptr;
    }
}

void DapTransactionQueueController::onInit()
{
    DEBUG << "onInit";
    if (pruneRemovedHistory()) {
        saveRemovedHistory();
    }
    if (!m_queue.isEmpty()) {
        tryStartTransactions();
        tryUpdateInfo();
    }
    m_requestTimer->start(TIMEOUT_REQUEST);
    connect(m_requestTimer, &QTimer::timeout, this, &DapTransactionQueueController::updateInfoHash);
}

void DapTransactionQueueController::tryStartTransactions()
{
    for (const QString& walletAddr : m_queue.keys()) {
        auto& list = m_queue[walletAddr];
        if (list.isEmpty()) {
            WARNING << QString("Empty queue for wallet %1, removing").arg(walletAddr);
            m_queue.remove(walletAddr);
            continue;
        }
        
        QueuedOperation& op = list.first();
        if (op.txHash.isEmpty()) {
            clearCurrentOperation(walletAddr, RemovalReason::NoHash);
        }
    }
}

void DapTransactionQueueController::updateInfoHash()
{
    using namespace CommandExecution;
    
    for (const QString& walletAddr : m_queue.keys()) {
        QueuedOperation& op = m_queue[walletAddr].first();
        if (!op.txHash.isEmpty()) {
            if (!op.txHash.contains(REGULAR_HASH)) {
                WARNING << QString("Invalid hash for %1 on wallet %2")
                           .arg(op.commandName, walletAddr);
                clearCurrentOperation(walletAddr, RemovalReason::InvalidHash);
            } else {
                QString network = op.effectiveParams.value(Dap::KeysParam::NETWORK_NAME).toString();
                QVariantMap request = {
                    {Dap::KeysParam::NETWORK_NAME, network},
                    {Dap::KeysParam::TX_HASH, op.txHash},
                    {Dap::KeysParam::NODE_URL, op.nodeUrl}
                };
                
                // Get session from operation or fallback to System session
                // (this is background monitoring, not user-initiated)
                auto* session = SessionRegistry::instance()->findSession(op.sessionId);
                if (!session) {
                    session = SessionRegistry::instance()->systemSession();
                }
                
                // Execute mempool check via dispatcher for history recording
                QPointer<DapTransactionQueueController> self = this;
                CommandExecution::AppCommandDispatcher::instance()->dispatch(
                    CommandExecution::CommandRequest::forSession("MempoolCheckCommand", request, session,
                    [self](const QVariant& result) {
                        if (self) self->transactionDataReceived(result);
                        },
                        nullptr));
            }
        }
    }
}

// ==================== Serialization ====================

QJsonDocument DapTransactionQueueController::getJsonQueue() const
{
    QJsonArray mainArray;
    for (auto it = m_queue.constBegin(); it != m_queue.constEnd(); ++it) {
        QJsonObject walletObj;
        walletObj["walletAddress"] = it.key();
        
        QJsonArray opsArray;
        for (const QueuedOperation& op : it.value()) {
            opsArray.append(op.toJson());
        }
        walletObj["operations"] = opsArray;
        mainArray.append(walletObj);
    }
    return QJsonDocument(mainArray);
}

void DapTransactionQueueController::queueFromJson(const QJsonDocument& document)
{
    m_queue.clear();
    if (document.isEmpty() || !document.isArray()) return;
    
    auto* sessionRegistry = CommandExecution::SessionRegistry::instance();
    const QJsonArray mainArray = document.array();
    
    for (const QJsonValue& walletValue : mainArray) {
        QJsonObject walletObj = walletValue.toObject();
        QString walletAddr = walletObj["walletAddress"].toString();
        if (walletAddr.isEmpty()) continue;
        
        QVector<QueuedOperation> ops;
        QJsonArray opsArray = walletObj["operations"].toArray();
        
        for (const QJsonValue& opValue : opsArray) {
            QueuedOperation op = QueuedOperation::fromJson(opValue.toObject());
            
            // Session validation on restore
            bool sessionValid = true;
            if (!op.sessionId.isEmpty() && 
                op.sessionId != CommandExecution::SessionRegistry::UI_SESSION_ID) {
                // Web3 session - check if still active
                if (!sessionRegistry->isSessionActive(op.sessionId)) {
                    INFO << "Session" << op.sessionId << "closed, cancelling operation:" << op.queueHash;
                    sessionValid = false;
                    
                    // Record as removed
                    RemovedOperation removed;
                    removed.commandName = op.commandName;
                    removed.queueHash = op.queueHash;
                    removed.sessionId = op.sessionId;
                    removed.walletAddress = op.walletAddress;
                    removed.createdAt = op.createdAt;
                    removed.removedAt = QDateTime::currentSecsSinceEpoch();
                    removed.reason = RemovalReason::SessionClosed;
                    m_removedHistory[walletAddr].append(removed);
                }
            }
            
            if (sessionValid) {
                ops.append(op);
            }
        }
        
        if (!ops.isEmpty()) {
            m_queue.insert(walletAddr, ops);
        }
    }
}

QJsonDocument DapTransactionQueueController::getRemovedHistoryJson() const
{
    QJsonArray mainArray;
    for (auto it = m_removedHistory.constBegin(); it != m_removedHistory.constEnd(); ++it) {
        QJsonObject walletObj;
        walletObj["walletAddress"] = it.key();
        
        QJsonArray removedArray;
        for (const RemovedOperation& item : it.value()) {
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
    if (document.isEmpty() || !document.isArray()) return;
    
    for (const QJsonValue& walletValue : document.array()) {
        QJsonObject walletObj = walletValue.toObject();
        QString walletAddr = walletObj["walletAddress"].toString();
        if (walletAddr.isEmpty()) continue;
        
        QVector<RemovedOperation> history;
        for (const QJsonValue& entryValue : walletObj["removed"].toArray()) {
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
    
    for (auto it = m_removedHistory.begin(); it != m_removedHistory.end();) {
        auto& items = it.value();
        for (int i = items.size() - 1; i >= 0; --i) {
            qint64 refTime = items[i].removedAt > 0 ? items[i].removedAt : items[i].createdAt;
            if (refTime > 0 && now - refTime > REMOVED_HISTORY_RETENTION_SECS) {
                items.remove(i);
                changed = true;
            }
        }
        if (items.isEmpty()) {
            it = m_removedHistory.erase(it);
            changed = true;
        } else {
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
    removed.commandName = op.commandName;
    removed.queueHash = op.queueHash;
    removed.sessionId = op.sessionId;
    removed.txHash = op.txHash;
    removed.walletAddress = op.walletAddress;
    removed.createdAt = op.createdAt;
    removed.removedAt = QDateTime::currentSecsSinceEpoch();
    removed.reason = reason;
    m_removedHistory[walletAddr].append(removed);
}

// ==================== File Operations ====================

void DapTransactionQueueController::saveToFile()
{
    if (m_pathToSave.isEmpty()) {
        DEBUG << "File path not set";
        return;
    }
    
    QFile file(m_pathToSave + "/" + FILE_NAME);
    if (!file.open(QIODevice::WriteOnly)) {
        WARNING << "Cannot create queue file";
        return;
    }
    file.write(getJsonQueue().toJson());
    file.close();
}

void DapTransactionQueueController::loadFromFile()
{
    if (m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + FILE_NAME);
    if (!file.open(QIODevice::ReadOnly)) return;
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (!doc.isNull()) {
        queueFromJson(doc);
    }
}

void DapTransactionQueueController::saveRemovedHistory()
{
    if (m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + REMOVED_FILE_NAME);
    if (!file.open(QIODevice::WriteOnly)) {
        WARNING << "Cannot create removed history file";
        return;
    }
    file.write(getRemovedHistoryJson().toJson());
    file.close();
}

void DapTransactionQueueController::loadRemovedHistory()
{
    m_removedHistory.clear();
    if (m_pathToSave.isEmpty()) return;
    
    QFile file(m_pathToSave + "/" + REMOVED_FILE_NAME);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) return;
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (!doc.isNull()) {
        removedHistoryFromJson(doc);
    }
}

// ==================== Queue Operations ====================

void DapTransactionQueueController::setTransactionHash(const QString& walletAddr, const QString& hash)
{
    if (!m_queue.contains(walletAddr)) return;
    
    if (!hash.contains(REGULAR_HASH)) {
        WARNING << "Invalid hash for wallet" << walletAddr;
        clearCurrentOperation(walletAddr, RemovalReason::InvalidHash);
        return;
    }
    
    m_queue[walletAddr][0].txHash = hash;
    m_queue[walletAddr][0].startTime = QDateTime::currentSecsSinceEpoch();
    tryUpdateInfo();
    saveToFile();
}

bool DapTransactionQueueController::isReady(const QString& walletAddr)
{
    if (!m_queue.contains(walletAddr) || m_queue.value(walletAddr).isEmpty()) {
        return true;
    }
    return m_queue.value(walletAddr).first().txHash.isEmpty();
}

void DapTransactionQueueController::addOperation(const QueuedOperation& op, bool signalUpdate)
{
    QMutexLocker locker(&m_mutex);
    
    DEBUG << "[addOperation] === ADDING OPERATION TO QUEUE ===";
    DEBUG << "[addOperation] commandName:" << op.commandName;
    DEBUG << "[addOperation] queueHash:" << op.queueHash;
    DEBUG << "[addOperation] sessionId:" << op.sessionId;
    DEBUG << "[addOperation] walletAddress:" << op.walletAddress;
    DEBUG << "[addOperation] nativeTicker:" << op.nativeTicker;
    DEBUG << "[addOperation] feeNet:" << op.feeNet;
    DEBUG << "[addOperation] nodeUrl:" << op.nodeUrl;
    DEBUG << "[addOperation] effectiveParams keys:" << op.effectiveParams.keys();
    
    // Log key effective params
    DEBUG << "[addOperation] effectiveParams[TOKEN_NAME]:" << op.effectiveParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    DEBUG << "[addOperation] effectiveParams[AMOUNT]:" << op.effectiveParams.value(Dap::KeysParam::AMOUNT).toString();
    DEBUG << "[addOperation] effectiveParams[FEE]:" << op.effectiveParams.value(Dap::KeysParam::FEE).toString();
    DEBUG << "[addOperation] effectiveParams[NETWORK_NAME]:" << op.effectiveParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    if (!op.txHash.isEmpty() && !op.txHash.contains(REGULAR_HASH)) {
        WARNING << "[addOperation] Invalid hash in operation" << op.queueHash;
        return;
    }
    
    QString walletAddr = op.walletAddress;
    if (walletAddr.isEmpty()) {
        WARNING << "[addOperation] No wallet address in operation";
        return;
    }
    
    if (m_queue.contains(walletAddr)) {
        m_queue[walletAddr].append(op);
        DEBUG << "[addOperation] Appended to existing queue, total ops:" << m_queue[walletAddr].size();
    } else {
        m_queue.insert(walletAddr, {op});
        DEBUG << "[addOperation] Created new queue for wallet";
    }
    
    DEBUG << "[addOperation] === OPERATION ADDED SUCCESSFULLY ===";
    
    saveToFile();
    if (signalUpdate) {
        tryUpdateInfo(walletAddr);
    }
}

void DapTransactionQueueController::executeNextOperation(const QString& walletAddr)
{
    if (m_queue.isEmpty() || !m_queue.contains(walletAddr)) return;
    
    QueuedOperation& op = m_queue[walletAddr].first();
    if (!op.txHash.isEmpty() || op.isExecuting) return;
    
    op.isExecuting = true;
    
    // Find session
    auto* sessionRegistry = CommandExecution::SessionRegistry::instance();
    auto* session = sessionRegistry->findSession(op.sessionId);
    
    if (!session) {
        WARNING << "Session" << op.sessionId << "not found, cancelling operation";
        clearCurrentOperation(walletAddr, RemovalReason::SessionClosed);
        return;
    }
    
    INFO << "Executing queued operation:" << op.commandName << "for wallet:" << walletAddr;
    
    Q_ASSERT_X(m_dataManager, "DapTransactionQueueController", 
               "DataManager not set. Call setDataManager() before executing operations.");
    const auto& config = m_dataManager->nodeConfig();
    
    // Get wallet info - need wallet_name and network for proper token balance
    QString walletName = op.effectiveParams.value(Dap::KeysParam::WALLET_NAME).toString();
    QString network = op.effectiveParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    DEBUG << "[executeNextOperation] Requesting wallet info:";
    DEBUG << "[executeNextOperation]   walletAddress:" << walletAddr;
    DEBUG << "[executeNextOperation]   walletName:" << walletName;
    DEBUG << "[executeNextOperation]   network:" << network;
    
    QVariantMap request = {
        {Dap::KeysParam::WALLET_ADDRESS, walletAddr},
        {Dap::KeysParam::WALLET_NAME, walletName},
        {Dap::KeysParam::NETWORK_NAME, network}
    };
    
    QPointer<DapTransactionQueueController> self = this;
    CommandExecution::AppCommandDispatcher::instance()->dispatch(
        CommandExecution::CommandRequest::forSession("DapGetWalletInfoCommand", request, session,
        [self](const QVariant& result) {
            if (self) self->walletInfoReceived(result);
            },
            nullptr));
}

void DapTransactionQueueController::clearCurrentOperation(const QString& walletAddr, RemovalReason reason)
{
    INFO << "Removing operation from wallet" << walletAddr << "reason:" << removalReasonToString(reason);
    
    if (!m_queue.contains(walletAddr)) {
        WARNING << "No queue for wallet" << walletAddr;
        return;
    }
    
    auto& queue = m_queue[walletAddr];
    if (queue.isEmpty()) {
        WARNING << "Empty queue for wallet" << walletAddr;
        return;
    }
    
    recordRemovedOperation(walletAddr, queue.first(), reason);
    queue.removeFirst();
    
    if (queue.isEmpty()) {
        m_queue.remove(walletAddr);
    } else {
        executeNextOperation(walletAddr);
    }
    
    saveToFile();
    saveRemovedHistory();
    tryUpdateInfo(walletAddr);
}

void DapTransactionQueueController::createTransactionRespond(const QVariant& rcvData)
{
    // Legacy: extract wallet address from response
    QJsonDocument doc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject obj = doc.object();
    
    if (obj.contains("error")) {
        DEBUG << "Transaction error:" << obj["error"];
    }
    
    QJsonObject result = obj["result"].toObject();
    QString walletAddr = result[Dap::KeysParam::WALLET_ADDRESS].toString();
    QString hash = result[Dap::KeysParam::TX_HASH].toString();
    
    if (walletAddr.isEmpty()) {
        WARNING << "No wallet address in response";
        return;
    }
    
    if (hash.isEmpty()) {
        if (m_queue.contains(walletAddr)) {
            clearCurrentOperation(walletAddr, RemovalReason::CreationFailed);
        }
    } else {
        setTransactionHash(walletAddr, hash);
    }
}

void DapTransactionQueueController::createTransactionRespond(const QVariant& rcvData, 
                                                              const QueuedOperation& op)
{
    QJsonDocument doc = QJsonDocument::fromJson(rcvData.toByteArray());
    QJsonObject obj = doc.object();
    
    if (obj.contains("error")) {
        DEBUG << "Transaction error:" << obj["error"];
    }
    
    QString walletAddr = op.walletAddress;
    QJsonObject result = obj["result"].toObject();
    QString hash = result[Dap::KeysParam::TX_HASH].toString();
    
    DEBUG << "Transaction respond: wallet=" << walletAddr 
          << "queueHash=" << op.queueHash 
          << "txHash=" << hash;
    
    if (hash.isEmpty()) {
        if (m_queue.contains(walletAddr)) {
            clearCurrentOperation(walletAddr, RemovalReason::CreationFailed);
        }
    } else {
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
    
    for (const QueuedOperation& op : m_queue.value(addr)) {
        // Delegate formatting to UIFormatter - clean separation of concerns
        QJsonObject item = DapUIFormatterFactory::instance()->formatForQueueList(op.commandName, op);
        
        // Add queue-specific fields (position, tx status)
        item["queue_position"] = position++;
        
        // Determine status: Pending (in mempool) vs Queued (waiting in queue)
        bool inMempool = !op.txHash.isEmpty();
        item["tx_hash"] = inMempool ? op.txHash : "UNKNOWN";
        item["status"] = inMempool ? "Pending" : "Queued";
        
        result.append(item);
    }
    
    return result;
}

void DapTransactionQueueController::transactionDataReceived(const QVariant& requestData)
{
    QJsonDocument doc = QJsonDocument::fromJson(requestData.toByteArray());
    QJsonObject result = doc.object()["result"].toObject();
    
    if (!(result.contains("datum_hash") || result.contains("hash")) || !result.contains("net")) {
        WARNING << "Incorrect transaction data";
        return;
    }
    
    QString networkName = result["net"].toString();
    QString hash = result.contains("datum_hash") ? result["datum_hash"].toString() : result["hash"].toString();
    QString source = result["source"].toString();
    
    bool inMempool = (source == "mempool");
    QString noErrorText = result["ledger_response_code"].toString("No error");
    bool isError = !noErrorText.contains("No error");
    
    if (!inMempool) {
        INFO << "Transaction" << hash << "from" << networkName << "left mempool";
    } else if (isError) {
        INFO << "Transaction" << hash << "rejected:" << noErrorText;
    }
    
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    for (const QString& walletAddr : m_queue.keys()) {
        const auto& ops = m_queue[walletAddr];
        if (ops.isEmpty()) {
            m_queue.remove(walletAddr);
            continue;
        }
        
        const QueuedOperation& op = ops.first();
        if (hash != op.txHash) continue;
        
        if (!inMempool || isError || currentTime - op.startTime <= TIMEOUT_TRANSACTION) {
            if (isCurrentTransaction(walletAddr, hash)) {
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
    
    DEBUG << "[walletInfoReceived] === RAW RESPONSE STRUCTURE ===";
    DEBUG << "[walletInfoReceived] Response keys:" << obj.keys();
    
    if (!obj.contains("result")) {
        WARNING << "No result in wallet info response";
        DEBUG << "[walletInfoReceived] Full response:" << QString(doc.toJson(QJsonDocument::Compact));
        return;
    }
    
    QJsonObject result = obj["result"].toObject();
    DEBUG << "[walletInfoReceived] result keys:" << result.keys();
    
    QString walletAddr = result[Dap::JsonKeys::WALLET_ADDRESS].toString();
    
    DEBUG << "[walletInfoReceived] Processing wallet:" << walletAddr;
    
    if (!m_queue.contains(walletAddr)) {
        DEBUG << "[walletInfoReceived] Wallet not in queue, skipping";
        return;
    }
    
    QueuedOperation& op = m_queue[walletAddr].first();
    op.isExecuting = false;
    
    // Try different JSON structures - command may return network as object or in networks array
    QJsonObject networks = result[Dap::JsonKeys::NETWORK].toObject();
    QJsonArray tokensArray = networks[Dap::JsonKeys::TOKENS].toArray();
    
    DEBUG << "[walletInfoReceived] NETWORK key:" << Dap::JsonKeys::NETWORK << "exists:" << result.contains(Dap::JsonKeys::NETWORK);
    DEBUG << "[walletInfoReceived] networks object keys:" << networks.keys();
    DEBUG << "[walletInfoReceived] TOKENS key:" << Dap::JsonKeys::TOKENS << "tokensArray size:" << tokensArray.size();
    
    // If tokens not found in network object, try networks array
    if (tokensArray.isEmpty() && result.contains("networks")) {
        QJsonArray networksArr = result["networks"].toArray();
        DEBUG << "[walletInfoReceived] Trying 'networks' array, size:" << networksArr.size();
        
        // Find network matching operation's network
        QString opNetwork = op.effectiveParams.value(Dap::KeysParam::NETWORK_NAME).toString();
        for (const QJsonValue& netVal : networksArr) {
            QJsonObject netObj = netVal.toObject();
            if (netObj["network"].toString() == opNetwork || netObj["name"].toString() == opNetwork) {
                tokensArray = netObj[Dap::JsonKeys::TOKENS].toArray();
                DEBUG << "[walletInfoReceived] Found network" << opNetwork << "tokens:" << tokensArray.size();
                break;
            }
        }
    }
    
    // Last resort - dump full result for debugging
    if (tokensArray.isEmpty()) {
        WARNING << "[walletInfoReceived] NO TOKENS FOUND! Full result structure:";
        DEBUG << "[walletInfoReceived] Result JSON:" << QString(QJsonDocument(result).toJson(QJsonDocument::Compact));
    }
    
    // Use effective params (contains enriched data)
    const QVariantMap& params = op.effectiveParams;
    
    // Check balance
    QString tokenName = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString valueStr = params.value(Dap::KeysParam::AMOUNT).toString();
    QString nativeTicker = op.nativeTicker;
    QString feeNet = op.feeNet;
    
    // DIAGNOSTIC LOGGING: Operation context details
    DEBUG << "[walletInfoReceived] === BALANCE CHECK DIAGNOSTICS ===";
    DEBUG << "[walletInfoReceived] Operation:" << op.commandName << "queueHash:" << op.queueHash;
    DEBUG << "[walletInfoReceived] tokenName (TOKEN_NAME):" << tokenName;
    DEBUG << "[walletInfoReceived] amount (raw):" << params.value(Dap::KeysParam::AMOUNT).toString();
    DEBUG << "[walletInfoReceived] nativeTicker (from op context):" << nativeTicker;
    DEBUG << "[walletInfoReceived] feeNet (from op context):" << feeNet;
    DEBUG << "[walletInfoReceived] fee (from params):" << params.value(Dap::KeysParam::FEE).toString();
    
    // Log all effective params for debugging
    DEBUG << "[walletInfoReceived] All effectiveParams keys:" << params.keys();
    
    if (DapExpConvert::isExp(valueStr)) valueStr = DapExpConvert::expToFixed(valueStr);
    if (DapExpConvert::isDatoshi(valueStr)) valueStr = DapExpConvert::datoshiToCoins(valueStr);
    
    DEBUG << "[walletInfoReceived] amount (converted):" << valueStr;
    
    QMap<QString, Dap::Coin> balances;
    DEBUG << "[walletInfoReceived] Available tokens in wallet:";
    for (const QJsonValue& tv : tokensArray) {
        QJsonObject t = tv.toObject();
        QString tName = t["tokenName"].toString();
        QString tBalance = t["balance"].toString();
        balances[tName] = Dap::Coin(tBalance);
        DEBUG << "[walletInfoReceived]   - Token:" << tName << "balance:" << tBalance;
    }
    
    auto checkBalance = [&balances](const QString& ticker, const QString& amount) -> bool {
        if (!balances.contains(ticker)) {
            qDebug() << "[Queue] [checkBalance] Token" << ticker << "NOT FOUND in balances!";
            return false;
        }
        Dap::Coin required(amount);
        Dap::Coin available = balances[ticker];
        bool result = available > required;
        qDebug() << "[Queue] [checkBalance] Token:" << ticker 
                 << "available:" << available.toCoinsString()
                 << "required:" << required.toCoinsString()
                 << "result (available > required):" << result;
        return result;
    };
    
    // Check main value (skip if amount is empty or zero - e.g., for CondRemove which returns funds)
    bool skipMainBalanceCheck = valueStr.isEmpty() || valueStr == "0" || valueStr == "0.0";
    if(skipMainBalanceCheck)
    {
        DEBUG << "[walletInfoReceived] Main balance check SKIPPED: amount is empty or zero (command:" << op.commandName << ")";
    }
    else
    {
        DEBUG << "[walletInfoReceived] Checking main token balance...";
        if(!checkBalance(tokenName, valueStr))
        {
            WARNING << "[walletInfoReceived] INSUFFICIENT FUNDS for token:" << tokenName
                    << "required:" << valueStr
                    << "available:" << (balances.contains(tokenName) ? balances[tokenName].toCoinsString() : "TOKEN NOT FOUND");
            clearCurrentOperation(walletAddr, RemovalReason::InsufficientFunds);
            return;
        }
    }
    
    // Check fees
    DEBUG << "[walletInfoReceived] Checking fee balance... nativeTicker:" << nativeTicker << "feeNet:" << feeNet;
    if (!nativeTicker.isEmpty() && !feeNet.isEmpty()) {
        if (!checkBalance(nativeTicker, feeNet)) {
            WARNING << "[walletInfoReceived] INSUFFICIENT FUNDS for fee: nativeTicker:" << nativeTicker
                    << "required feeNet:" << feeNet
                    << "available:" << (balances.contains(nativeTicker) ? balances[nativeTicker].toCoinsString() : "TOKEN NOT FOUND");
            clearCurrentOperation(walletAddr, RemovalReason::InsufficientFunds);
            return;
        }
    } else {
        DEBUG << "[walletInfoReceived] Fee check SKIPPED: nativeTicker.isEmpty()=" << nativeTicker.isEmpty() 
              << "feeNet.isEmpty()=" << feeNet.isEmpty();
    }
    
    DEBUG << "[walletInfoReceived] === BALANCE CHECK PASSED ===";
    
    INFO << "Executing" << op.commandName << "for wallet" << walletAddr;
    
    // Execute the command with effective params
    // Find session for execution
    auto* session = CommandExecution::SessionRegistry::instance()->findSession(op.sessionId);
    
    if (!session) {
        WARNING << "Session" << op.sessionId << "not found for execution, cancelling";
        clearCurrentOperation(walletAddr, RemovalReason::SessionClosed);
        return;
    }
    
    // op is already OperationContext - use it directly
    QueuedOperation opCopy = op;
    QPointer<DapTransactionQueueController> self = this;
    
    DapTaskRunner::runWithContext(op.commandName, op.effectiveParams, op, session,
        [self, opCopy](const QVariant& result) {
            if (self) self->createTransactionRespond(result, opCopy);
        });
}

void DapTransactionQueueController::updateInfoTransaction(const QString& walletAddr, 
                                                          const QString& hash, 
                                                          const QString& ledgerTs)
{
    if (!m_queue.contains(walletAddr)) return;
    
    const QString& firstHash = m_queue.value(walletAddr).first().txHash;
    if (firstHash == hash) {
        if (ledgerTs.isEmpty() || ledgerTs == "DAP_LEDGER_TX_ALREADY_CACHED") {
            INFO << "Ledger cleanup request for" << hash;
            if (isCurrentTransaction(walletAddr, hash)) {
                clearCurrentOperation(walletAddr, RemovalReason::LedgerCleanup);
            }
        }
    }
}

bool DapTransactionQueueController::isCurrentTransaction(const QString& walletAddr, const QString& hash) const
{
    if (!m_queue.contains(walletAddr)) return false;
    const auto& ops = m_queue.value(walletAddr);
    return !ops.isEmpty() && ops.first().txHash == hash && !hash.isEmpty();
}

QVector<Command::QueueInfoConteiner> DapTransactionQueueController::getTransactionsInfo(const QString& addr)
{
    QVector<Command::QueueInfoConteiner> result;
    
    DEBUG << "[getTransactionsInfo] === AVAILABLE BALANCE DIAGNOSTICS ===";
    DEBUG << "[getTransactionsInfo] Wallet address:" << addr;
    DEBUG << "[getTransactionsInfo] Queue contains wallet:" << m_queue.contains(addr);
    
    if (!m_queue.contains(addr)) {
        DEBUG << "[getTransactionsInfo] Wallet not in queue, returning empty list";
        return result;
    }
    
    const auto& operations = m_queue.value(addr);
    DEBUG << "[getTransactionsInfo] Total operations in queue for wallet:" << operations.size();
    
    int opIndex = 0;
    for (const QueuedOperation& op : operations) {
        DEBUG << "[getTransactionsInfo] Operation[" << opIndex << "]:"
              << "command:" << op.commandName
              << "queueHash:" << op.queueHash
              << "txHash:" << (op.txHash.isEmpty() ? "<empty>" : op.txHash);
        
        if (!op.txHash.isEmpty()) {
            DEBUG << "[getTransactionsInfo]   SKIPPED - has txHash (already in mempool)";
            opIndex++;
            continue;
        }
        
        // Use effective params
        const QVariantMap& params = op.effectiveParams;
        
        Command::QueueInfoConteiner info;
        QString valueStr = params.value(Dap::KeysParam::AMOUNT).toString();
        if (DapExpConvert::isExp(valueStr)) valueStr = DapExpConvert::expToFixed(valueStr);
        
        info.value = valueStr;
        info.ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
        info.fee = params.value(Dap::KeysParam::FEE).toString();
        info.netFee = op.feeNet;
        info.nativeTiker = op.nativeTicker;
        info.walletAddr = addr;
        
        DEBUG << "[getTransactionsInfo]   INCLUDED - ticker:" << info.ticker
              << "value:" << info.value
              << "fee:" << info.fee
              << "netFee:" << info.netFee
              << "nativeTicker:" << info.nativeTiker;
        
        result.append(info);
        opIndex++;
    }
    
    DEBUG << "[getTransactionsInfo] Returning" << result.size() << "operations for available balance calculation";
    DEBUG << "[getTransactionsInfo] === END AVAILABLE BALANCE DIAGNOSTICS ===";
    
    return result;
}

void DapTransactionQueueController::setPathToSaves(const QString& path, bool deferLoading)
{
    m_pathToSave = path;
    if (!deferLoading) {
        loadQueue();
    }
}

void DapTransactionQueueController::loadQueue()
{
    if (m_pathToSave.isEmpty()) {
        WARNING << "Cannot load queue: path not set";
        return;
    }
    
    loadFromFile();
    loadRemovedHistory();
    if (pruneRemovedHistory()) {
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
    
    if (walletAddr.isEmpty()) return error("Wallet address not specified");
    if (!m_queue.contains(walletAddr)) return error("Wallet not found in queue");
    
    QString addParam = params.value(Dap::KeysParam::ADD_PARAM).toString();
    bool isHard = (addParam == "hard");
    QString typeRemove = params.value(Dap::KeysParam::TYPE).toString();
    
    auto& queue = m_queue[walletAddr];
    
    if (typeRemove != "all") {
        if (queueHash.isEmpty()) return error("Hash not specified");
        
        for (int i = 0; i < queue.size(); ++i) {
            if (queue[i].queueHash != queueHash) continue;
            
            if (i == 0 && !isHard) {
                return error("Transaction in mempool, use 'hard' to force remove");
            }
            
            INFO << "Removing transaction" << queueHash;
            queue.remove(i);
            
            if (queue.isEmpty()) {
                m_queue.remove(walletAddr);
            }
            saveToFile();
            tryUpdateInfo(walletAddr);
            
            if (i == 0 && !queue.isEmpty()) {
                executeNextOperation(walletAddr);
            }
            
            return {{"message", "Transaction removed"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        }
        return error("Transaction not found: " + queueHash);
    } else {
        if (isHard) {
            queue.clear();
            m_queue.remove(walletAddr);
            return {{"message", "Queue cleared completely"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        } else {
            if (queue.size() > 1) {
                queue.remove(1, queue.size() - 1);
            }
            return {{"message", "Queue cleared except first"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
        }
    }
    saveToFile();
    tryUpdateInfo(walletAddr);
    return {{"message", "Done"}, {Dap::JsonKeys::RESULT_KEY, "Deleted"}};
}
