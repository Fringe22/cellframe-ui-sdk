#ifndef DAPWEB3SECURITYMANAGER_H
#define DAPWEB3SECURITYMANAGER_H

#include <QDateTime>
#include <QSet>
#include <QMap>
#include <QUrlQuery>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QMutex>
#include <QStringList>
#include <QByteArray>
#include <QDataStream>
#include <QSettings>
#include <functional>

// Base class
#include "DapWebSecurityBase.h"

// Use DapCertificateInterface for certificate operations
#include "DapCertificateInterface.h"

// Forward declarations
class DapWebSecurityManager;



enum class DapWeb3SecurityResult {
    Success = 0,
    HandshakeRequired = 1,
    InvalidHandshake = 2,
    SessionNotFound = 3,
    InvalidSignature = 4,
    NonceAlreadyUsed = 5,
    RequestTooOld = 6,
    UnauthorizedKey = 7,
    MissingParameters = 8,
    InternalError = 9
};

/**
 * @brief Security quota information structure
 */
struct DapWeb3SecurityQuota {
    QString publicKey;                    // String representation of public key
    QString nonce;                        // Numeric format nonce for this quota
    QString applicationName;              // Name of the application using this quota
    QDateTime registrationTime;           // Time when quota was registered
    QDateTime firstAccessTime;           // Time of first access/request
    QDateTime reregistrationRequired;     // Time after which re-registration is needed
    QStringList allowedCommands;         // List of allowed commands for this quota
    int idUser = -1;                     // User ID associated with this quota (-1 = not set)
    
    // Default constructor
    DapWeb3SecurityQuota() = default;
    
    // Constructor with basic parameters
    explicit DapWeb3SecurityQuota(const QString& key, int userId = -1) 
        : publicKey(key)
        , registrationTime(QDateTime::currentDateTime())
        , reregistrationRequired(QDateTime::currentDateTime().addDays(30))
        , idUser(userId)
    {}
    
    // Full constructor
    DapWeb3SecurityQuota(const QString& key, const QString& app, const QStringList& commands, int userId = -1)
        : publicKey(key)
        , applicationName(app)
        , registrationTime(QDateTime::currentDateTime())
        , reregistrationRequired(QDateTime::currentDateTime().addDays(30))
        , allowedCommands(commands)
        , idUser(userId)
    {}
    
    // Check if re-registration is needed
    bool needsReregistration() const {
        return QDateTime::currentDateTime() > reregistrationRequired;
    }
    
    // Check if command is allowed
    bool isCommandAllowed(const QString& command) const {
        return allowedCommands.isEmpty() || allowedCommands.contains(command);
    }
    
    // Mark first access if not already set
    void markFirstAccess() {
        if (!firstAccessTime.isValid()) {
            firstAccessTime = QDateTime::currentDateTime();
        }
    }
};

class DapWebSecurityManager : public DapWebSecurityBase
{
    Q_OBJECT
    using HandshakeCallback = std::function<void(const QJsonObject& response, int idUser)>;
public:
    explicit DapWebSecurityManager(QObject *parent = nullptr);
    ~DapWebSecurityManager();
    
    
    // Main security verification
    DapWeb3SecurityResult verifyRequest(const QUrlQuery& query, QString& errorMessage);

    // Handshake management
    bool processHandshakeRequest(const QUrlQuery& query, int idUser, QString& errorMessage);
    void userHandshake(bool isOk, const QString &id);
    void setHandshakeUserRequestCallback(HandshakeCallback handler) { m_handshakeUserRequest = handler; }
    void setHandshakeUserRespondCallback(HandshakeCallback handler) { m_handshakeUserRespond = handler; }
    void setClientRequestCallback (HandshakeCallback handler) { m_toClientRequest = handler; }

    DapWeb3SecurityQuota getSecurityQuota(const QString& idHash);
    
    // Serialization for QSettings
    QByteArray serializeSecurityQuotas() const;
    bool deserializeSecurityQuotas(const QByteArray& data);
    
    // Convenience methods for QSettings integration
    void saveQuotasToSettings(const QString& settingsKey = "SecurityQuotas");
    bool loadQuotasFromSettings(const QString& settingsKey = "SecurityQuotas");
    

    
    // Response signing
    QJsonObject signServerResponse(const QJsonObject& response);
    
    // Configuration
    void setSessionTimeoutMs(qint64 timeoutMs);
    void setMaxNonceCacheSize(int maxSize);

signals:
    void securityEvent(const QString& event, int clientId, const QString& details);
    void handshakeCompleted(int clientId, const QString& clientPublicKey);
    void sessionExpired(int clientId, const QString& sessionToken);
    
    // Handshake signals
    void handshakeRequested(const QString& id, const QString& applicationName, 
                           const QStringList& requestedCommands, const QString& publicKey);

public slots:
    // Handshake response slots
    void approveHandshake(const QString& id, int validityDays = 30);
    void rejectHandshake(const QString& id, const QString& reason = "Handshake rejected");

private slots:
    void cleanupOldNonces();

private:
    // Core verification methods  
    bool verifySignature(const QByteArray& data, const QString& signatureHex,
                        const QString& publicKeyHex);
    bool verifyTimestamp(const QString& timestampStr);
    bool verifyNonce(const QString& nonce);
    void markNonceAsUsed(const QString& nonce);
       
    // Signature helpers
    QByteArray signDataWithServerKey(const QByteArray& data);
    
    // Cleanup helpers
    void cleanupExpiredItems();
    void cleanupExpiredHandshakes();

private:
    HandshakeCallback m_handshakeUserRequest = nullptr;
    HandshakeCallback m_handshakeUserRespond = nullptr;
    HandshakeCallback m_toClientRequest = nullptr;

    // Security quota management
    QMap<QString, DapWeb3SecurityQuota> m_securityQuotas;  // id hash -> security quota info
    
    // Security tracking
    QSet<QString> m_usedNonces;
    QMap<QString, QDateTime> m_nonceTimestamps;
    
    
    // Thread safety
    QMutex m_sessionMutex;
    QMutex m_nonceMutex;
    
    // Constants
    static constexpr qint64 DEFAULT_MAX_REQUEST_AGE_MS = 300000;    // 5 minutes
    static constexpr qint64 DEFAULT_SESSION_TIMEOUT_MS = 3600000;  // 1 hour
    static constexpr int DEFAULT_MAX_NONCE_CACHE_SIZE = 10000;

    const qint64 MAX_REQUEST_AGE = 60000;
};

#endif // DAPWEB3SECURITYMANAGER_H 
