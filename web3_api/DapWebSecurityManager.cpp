#include "DapWebSecurityManager.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QCryptographicHash>
#include <QMutexLocker>
#include <QAbstractSocket>
#include <QDebug>
#include <QJsonArray>
#include "DapCertificateInterface.h"
#include "dap_cert.h"

#define DEBUG qDebug() << "[Web3Security] [" << __func__ << "] "
#define WARNING qWarning() << "[Web3Security] [" << __func__ << "] "

DapWebSecurityManager::DapWebSecurityManager(QObject *parent)
    : DapWebSecurityBase{parent}
{   
}

DapWebSecurityManager::~DapWebSecurityManager()
{
}

DapWeb3SecurityResult DapWebSecurityManager::verifyRequest(const QUrlQuery& query, QString& errorMessage)
{
    errorMessage.clear();

    QString timestamp = query.queryItemValue("timestamp");
    QString signatureHex = query.queryItemValue("signature");
    QString sessionToken = query.queryItemValue("sessionToken");
    QString id = query.queryItemValue("id");
    QString method = query.queryItemValue("method");
    
    if(timestamp.isEmpty() || signatureHex.isEmpty() ||
        sessionToken.isEmpty() || id.isEmpty())
    {
        errorMessage = "Missing required security parameters";
        return DapWeb3SecurityResult::MissingParameters;
    }

    if(!m_securityQuotas.contains(id))
    {
        errorMessage = "Security quota not found for provided ID";
        return DapWeb3SecurityResult::UnauthorizedKey;
    }
    
    DapWeb3SecurityQuota quota = m_securityQuotas.value(id);

    if(!quota.registrationTime.isValid())
    {
        errorMessage = "Invalid registration time for security quota";
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    if(quota.reregistrationRequired.isValid() && QDateTime::currentDateTime() > quota.reregistrationRequired)
    {
        errorMessage = "Security quota has expired, re-registration required";
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    if(!method.isEmpty() && !quota.allowedCommands.contains(method))
    {
        errorMessage = QString("Command '%1' is not allowed for this security quota").arg(method);
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    if(!quota.firstAccessTime.isValid())
    {
        m_securityQuotas[id].firstAccessTime = QDateTime::currentDateTime();
        DEBUG << "Marked first access for quota:" << id.left(16) + "...";
    }

    QString publicKeyString = quota.publicKey;
    if(publicKeyString.isEmpty())
    {
        errorMessage = "Public key not found for provided ID";
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    if(!verifyTimestamp(timestamp))
    {
        errorMessage = "Request timestamp too old";
        return DapWeb3SecurityResult::RequestTooOld;
    }

    dap_pkey_t* publicKey = convertStringToPublicKey(publicKeyString);
    if(!publicKey)
    {
        errorMessage = "Invalid public key format";
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    QByteArray signatureBytes = QByteArray::fromHex(signatureHex.toUtf8());
    if(signatureBytes.size() < sizeof(dap_sign_hdr_t))
    {
        errorMessage = "Invalid signature format";
        DAP_DELETE(publicKey);
        return DapWeb3SecurityResult::InvalidSignature;
    }
    
    dap_sign_t* signature = reinterpret_cast<dap_sign_t*>(signatureBytes.data());

    if(!verifyKeySignatureMatch(publicKey, signature))
    {
        errorMessage = "Public key does not match signature";
        DAP_DELETE(publicKey);
        return DapWeb3SecurityResult::UnauthorizedKey;
    }

    QMap<QString, QString> dataMap;
    QList<QPair<QString, QString>> allParams = query.queryItems();
    for (const auto& param : allParams)
    {
        dataMap[param.first] = param.second;
    }
    
    QByteArray dataBytes = reconstructSignedData(dataMap);

    if(!verifyDataSignature(dataBytes, signature))
    {
        errorMessage = "Data signature verification failed";
        DAP_DELETE(publicKey);
        return DapWeb3SecurityResult::InvalidSignature;
    }
    
    DAP_DELETE(publicKey);
    return DapWeb3SecurityResult::Success;
}

DapWeb3SecurityQuota DapWebSecurityManager::getSecurityQuota(const QString& idHash)
{
    if(idHash.isEmpty()) {
        return DapWeb3SecurityQuota();
    }
    
    return m_securityQuotas.value(idHash);
}

// Serialization methods for QSettings

QByteArray DapWebSecurityManager::serializeSecurityQuotas() const
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
       
    // Write number of quotas
    stream << static_cast<quint32>(m_securityQuotas.size());
    
    // Write each quota
    for (auto it = m_securityQuotas.begin(); it != m_securityQuotas.end(); ++it) {
        const QString& idHash = it.key();
        const DapWeb3SecurityQuota& quota = it.value();
        
        // Write ID hash
        stream << idHash;
        
        // Write quota fields
        stream << quota.publicKey;
        stream << quota.nonce;
        stream << quota.registrationTime;
        stream << quota.firstAccessTime;
        stream << quota.reregistrationRequired;
        stream << quota.allowedCommands;
        stream << quota.applicationName;
        stream << quota.idUser;
    }
    
    DEBUG << "Serialized" << m_securityQuotas.size() << "security quotas, size:" << data.size() << "bytes";
    return data;
}

bool DapWebSecurityManager::deserializeSecurityQuotas(const QByteArray& data)
{
    if(data.isEmpty()) {
        DEBUG << "Empty data provided for deserialization";
        return true; // Empty data is valid (no quotas)
    }
    
    QDataStream stream(data);
    
    // Read number of quotas
    quint32 quotaCount;
    stream >> quotaCount;
    
    if(quotaCount > 10000) { // Sanity check
        WARNING << "Too many quotas in serialized data:" << quotaCount;
        return false;
    }
    
    // Clear existing quotas
    m_securityQuotas.clear();
    
    // Read each quota
    for (quint32 i = 0; i < quotaCount; ++i) {
        QString idHash;
        DapWeb3SecurityQuota quota;
        
        // Read ID hash
        stream >> idHash;
        
        if(idHash.isEmpty()) {
            WARNING << "Empty ID hash in serialized data at position" << i;
            continue; // Skip invalid entries
        }
        
        // Read quota fields with error checking
        stream >> quota.publicKey;
        
        stream >> quota.nonce;
        stream >> quota.registrationTime;
        stream >> quota.firstAccessTime;
        stream >> quota.reregistrationRequired;
        stream >> quota.allowedCommands;
        stream >> quota.applicationName;
        stream >> quota.idUser;
        
        // Validate essential fields
        if(quota.publicKey.isEmpty()) {
            WARNING << "Empty public key in serialized data for ID:" << idHash.left(16) + "...";
            continue; // Skip invalid entries
        }
        
        // Set defaults for missing fields (backward compatibility)
        if(!quota.registrationTime.isValid()) {
            quota.registrationTime = QDateTime::currentDateTime();
        }
        
        if(!quota.reregistrationRequired.isValid()) {
            quota.reregistrationRequired = QDateTime::currentDateTime().addDays(30);
        }
        
        if(quota.nonce.isEmpty()) {
            quota.nonce = generateSecureNonce();
        }
        
        // Set default value for idUser if not properly read
        if(stream.status() != QDataStream::Ok && quota.idUser == 0) {
            quota.idUser = -1; // -1 indicates not set for backward compatibility
        }
        
        // Check for stream errors
        if(stream.status() != QDataStream::Ok) {
            WARNING << "Stream error while deserializing quota" << i << "status:" << stream.status();
            continue;
        }
        
        m_securityQuotas[idHash] = quota;
    }
    
    DEBUG << "Deserialized" << m_securityQuotas.size() << "security quotas from" << data.size() << "bytes";
    return true;
}

// Convenience methods for QSettings integration

void DapWebSecurityManager::saveQuotasToSettings(const QString& settingsKey)
{
    QSettings settings;
    QByteArray serializedData = serializeSecurityQuotas();
    
    settings.setValue(settingsKey, serializedData);
    settings.sync();
    
    DEBUG << "Saved security quotas to settings with key:" << settingsKey;
}

bool DapWebSecurityManager::loadQuotasFromSettings(const QString& settingsKey)
{
    QSettings settings;
    
    if(!settings.contains(settingsKey)) {
        DEBUG << "No security quotas found in settings with key:" << settingsKey;
        return true; // No data is not an error
    }
    
    QByteArray serializedData = settings.value(settingsKey).toByteArray();
    
    if(serializedData.isEmpty()) {
        DEBUG << "Empty security quotas data in settings with key:" << settingsKey;
        return true; // Empty data is valid
    }
    
    bool success = deserializeSecurityQuotas(serializedData);
    
    if(success) {
        DEBUG << "Loaded security quotas from settings with key:" << settingsKey;
    } else {
        WARNING << "Failed to load security quotas from settings with key:" << settingsKey;
    }
    
    return success;
}

// Handshake management

bool DapWebSecurityManager::processHandshakeRequest(const QUrlQuery& query, int idUser, QString& errorMessage)
{
    QString id = query.queryItemValue("id");
    QString publicKey = query.queryItemValue("publicKey");
    QString applicationName = query.queryItemValue("applicationName");
    QString commandsStr = query.queryItemValue("allowedCommands");
    
    if(id.isEmpty())
    {
        errorMessage = "Parameter 'id' is empty";
        return false;
    }
    
    if(publicKey.isEmpty())
    {
        errorMessage = "Parameter 'publicKey' is empty";
        return false;
    }
    
    if(applicationName.isEmpty())
    {
        errorMessage = "Parameter 'applicationName' is empty";
        return false;
    }
    
    if(commandsStr.isEmpty())
    {
        errorMessage = "Parameter 'allowedCommands' is empty";
        return false;
    }
    
    QStringList allowedCommands;
    QStringList rawCommands = commandsStr.split(',', Qt::SkipEmptyParts);
    for (const QString& cmd : rawCommands) {
        QString trimmed = cmd.trimmed();
        if(!trimmed.isEmpty()) {
            allowedCommands.append(trimmed);
        }
    }
    
    if(allowedCommands.isEmpty())
    {
        errorMessage = "No valid commands found in 'allowedCommands'";
        return false;
    }

    DapWeb3SecurityQuota quota;
    quota.publicKey = publicKey;
    quota.applicationName = applicationName;
    quota.firstAccessTime = QDateTime::currentDateTime();
    quota.allowedCommands = allowedCommands;
    quota.idUser = idUser;

    m_securityQuotas[id] = quota;

    QJsonObject handshakeData;
    handshakeData["id"] = id;
    handshakeData["publicKey"] = publicKey;
    handshakeData["applicationName"] = applicationName;
    handshakeData["allowedCommands"] = QJsonArray::fromStringList(allowedCommands);
    handshakeData["idUser"] = idUser;

    Q_ASSERT_X(m_handshakeUserRequest != nullptr, 
               "DapWebSecurityManager::processHandshakeRequest", 
               "Handshake user request callback is not set");

    m_handshakeUserRequest(handshakeData, idUser);
    
    DEBUG << "Handshake request processed to m_securityQuotas for ID:" << id.left(16) + "..."
          << "App:" << applicationName 
          << "Commands:" << allowedCommands.size()
          << "User:" << idUser;
    
    return true;
}

void DapWebSecurityManager::userHandshake(bool isOk, const QString &id)
{
    QJsonObject response;
    int idUser = -1;
    
    if(m_securityQuotas.contains(id))
    {
        idUser = m_securityQuotas.value(id).idUser;
        
        if(!isOk)
        {
            m_securityQuotas.remove(id);
            
            response["success"] = false;
            response["error"] = "User rejected the handshake request";
            
            DEBUG << "Handshake rejected by user. ID:" << id.left(16) + "..." << "idUser:" << idUser;
        } else {
            QString nonce = generateSecureNonce();
            m_securityQuotas[id].nonce = nonce;
            
            response["success"] = true;
            response["nonce"] = nonce;
            
            DEBUG << "Handshake approved by user. ID:" << id.left(16) + "..." << "idUser:" << idUser << "nonce:" << nonce.left(8) + "...";
        }
    }
    else
    {
        WARNING << "Handshake: ID not found in security quotas:" << id.left(16) + "...";
        
        response["success"] = false;
        response["error"] = "Internal error: handshake data not found";
        idUser = -1;
    }
    
    // Common response fields
    response["idUser"] = idUser;
    response["id"] = id;
       
    Q_ASSERT_X(m_handshakeUserRespond != nullptr, 
               "DapWebSecurityManager::userHandshake", 
               "Handshake user respond callback is not set");
    
    m_handshakeUserRespond(response, idUser);
}

void DapWebSecurityManager::approveHandshake(const QString& id, int validityDays)
{
    // auto it = m_pendingHandshakes.find(id);
    // if(it == m_pendingHandshakes.end()) {
    //     WARNING << "Attempted to approve non-existent handshake:" << id.left(16) + "...";
    //     return;
    // }
    
    // const DapWeb3PendingHandshake& pending = it.value();
    
    // Register security quota
    // registerSecurityQuota(id, pending.publicKey, pending.applicationName,
    //                      pending.allowedCommands, validityDays);
    
    // Generate nonce for response
    QString nonce = generateSecureNonce();
    
    // Create success response
    QJsonObject response;
    response["success"] = true;
    response["message"] = "Handshake approved";
    response["nonce"] = nonce;
    response["validityDays"] = validityDays;
    response["id"] = id;
    response["registrationTime"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    response["reregistrationRequired"] = QDateTime::currentDateTime().addDays(validityDays).toString(Qt::ISODate);
    
    // Add allowed commands to response
    // QJsonArray commandsArray;
    // for (const QString& cmd : pending.allowedCommands) {
    //     commandsArray.append(cmd);
    // }
    // response["allowedCommands"] = commandsArray;
    
    // // Call callback
    // if(pending.callback) {
    //     pending.callback(response);
    // }
    
    // // Remove from pending
    // m_pendingHandshakes.erase(it);
    
    // DEBUG << "Handshake approved for ID:" << id.left(16) + "..."
    //       << "Validity:" << validityDays << "days";
}

void DapWebSecurityManager::rejectHandshake(const QString& id, const QString& reason)
{
    // auto it = m_pendingHandshakes.find(id);
    // if(it == m_pendingHandshakes.end()) {
    //     WARNING << "Attempted to reject non-existent handshake:" << id.left(16) + "...";
    //     return;
    // }
    
    // const DapWeb3PendingHandshake& pending = it.value();
    
    // Create error response
    QJsonObject response;
    response["success"] = false;
    response["error"] = reason;
    response["code"] = static_cast<int>(DapWeb3SecurityResult::InvalidHandshake);
    response["id"] = id;
    
    // Call callback
    // if(pending.callback) {
    //     pending.callback(response);
    // }
    
    // Remove from pending
    // m_pendingHandshakes.erase(it);
    
    DEBUG << "Handshake rejected for ID:" << id.left(16) + "..." 
          << "Reason:" << reason;
}

QJsonObject DapWebSecurityManager::signServerResponse(const QJsonObject& response)
{
    // if(!m_serverPrivateKey) {
    //     WARNING << "Server private key not available for signing";
    //     return response;
    // }
    
    // Create a copy of the response
    QJsonObject signedResponse = response;
    
    // Add server timestamp
    signedResponse["serverTimestamp"] = QDateTime::currentMSecsSinceEpoch();
    
    // Serialize response for signing
    QByteArray responseData = QJsonDocument(signedResponse).toJson(QJsonDocument::Compact);
    
    // Sign the response
    QByteArray serverSignature = signDataWithServerKey(responseData);
    if(!serverSignature.isEmpty()) {
        signedResponse["serverSignature"] = QString(serverSignature.toHex());
    }
    
    return signedResponse;
}

// ============== PRIVATE METHODS ==============

bool DapWebSecurityManager::verifySignature(const QByteArray& data, 
                                            const QString& signatureHex,
                                            const QString& publicKeyHex)
{
    QByteArray signatureBytes = QByteArray::fromHex(signatureHex.toUtf8());
    if(signatureBytes.size() < sizeof(dap_sign_hdr_t)) {
        return false;
    }
    
    dap_sign_t* signature = createSignatureFromBytes(signatureBytes);
    if(!signature) {
        return false;
    }
    
    // Verify signature
    int result = dap_sign_verify(signature, data.constData(), data.size());
    
    DAP_DELETE(signature);
    
    return (result == 0);
}

bool DapWebSecurityManager::verifyTimestamp(const QString& timestampStr)
{
    bool ok;
    qint64 requestTime = timestampStr.toLongLong(&ok);
    if(!ok) {
        return false;
    }
    
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    return (currentTime - requestTime <= MAX_REQUEST_AGE);
}

bool DapWebSecurityManager::verifyNonce(const QString& nonce)
{
    QMutexLocker locker(&m_nonceMutex);
    return !m_usedNonces.contains(nonce);
}

void DapWebSecurityManager::markNonceAsUsed(const QString& nonce)
{
    QMutexLocker locker(&m_nonceMutex);
    m_usedNonces.insert(nonce);
    m_nonceTimestamps[nonce] = QDateTime::currentDateTime();
}

QByteArray DapWebSecurityManager::signDataWithServerKey(const QByteArray& data)
{
    // if(!m_serverPrivateKey) {
    //     return QByteArray();
    // }
    
    // dap_sign_t* signature = dap_sign_create(m_serverPrivateKey,
    //                                       data.constData(),
    //                                       data.size());
    
    // if(!signature) {
    //     return QByteArray();
    // }
    
    // uint64_t signatureSize = dap_sign_get_size(signature);
    QByteArray result;//(reinterpret_cast<const char*>(signature), signatureSize);
    
    // DAP_DELETE(signature);
    return result;
}

// Methods moved to DapWebSecurityBase

void DapWebSecurityManager::cleanupOldNonces()
{
    QMutexLocker locker(&m_nonceMutex);
    
    // if(m_usedNonces.size() <= m_maxNonceCacheSize) {
    //     return;
    // }
    
    // Simple cleanup: remove oldest nonces
    QDateTime cutoffTime = QDateTime::currentDateTime().addMSecs(-MAX_REQUEST_AGE);
    
    QStringList oldNonces;
    for (auto it = m_nonceTimestamps.begin(); it != m_nonceTimestamps.end(); ++it) {
        if(it.value() < cutoffTime) {
            oldNonces.append(it.key());
        }
    }
    
    for (const QString& nonce : oldNonces) {
        m_usedNonces.remove(nonce);
        m_nonceTimestamps.remove(nonce);
    }
    
    DEBUG << "Cleaned up" << oldNonces.size() << "old nonces";
}

void DapWebSecurityManager::cleanupExpiredItems()
{
    // Cleanup expired handshakes
    cleanupExpiredHandshakes();
    
    // Method for cleanup expired sessions/nonces etc.
    // Currently empty - implementation pending
}

void DapWebSecurityManager::cleanupExpiredHandshakes()
{
    const int HANDSHAKE_TIMEOUT_MINUTES = 5; // Timeout for pending handshakes
    QDateTime threshold = QDateTime::currentDateTime().addSecs(-HANDSHAKE_TIMEOUT_MINUTES * 60);
    
    // auto it = m_pendingHandshakes.begin();
    // while (it != m_pendingHandshakes.end()) {
    //     if(it.value().requestTime < threshold) {
    //         const QString& id = it.key();
    //         const DapWeb3PendingHandshake& pending = it.value();
            
    //         // Send timeout response to callback
    //         if(pending.callback) {
    //             QJsonObject timeoutResponse;
    //             timeoutResponse["success"] = false;
    //             timeoutResponse["error"] = "Handshake request timeout";
    //             timeoutResponse["code"] = static_cast<int>(DapWeb3SecurityResult::RequestTooOld);
    //             timeoutResponse["id"] = id;
                
    //             pending.callback(timeoutResponse);
    //         }
            
    //         DEBUG << "Cleaned up expired handshake for ID:" << id.left(16) + "...";
    //         it = m_pendingHandshakes.erase(it);
    //     } else {
    //         ++it;
    //     }
    // }
}

// Enhanced signature verification methods moved to DapWebSecurityBase
