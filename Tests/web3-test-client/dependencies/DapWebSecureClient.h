#ifndef DAPWEB3SECURECLIENT_H
#define DAPWEB3SECURECLIENT_H

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QUrlQuery>
#include <QDateTime>
#include <QRandomGenerator>
#include <QTimer>
#include <QSet>

// Base class
#include "DapWebSecurityBase.h"

// Forward declare interface to avoid pulling SDK headers into MOC
class DapCertificateInterface;

// DAP SDK forward declarations only
extern "C" {
    typedef struct dap_enc_key dap_enc_key_t;
}

/**
 * @brief Client connection state
 */
enum class DapWeb3ClientState {
    Disconnected = 0,
    Connecting = 1,
    HandshakeInProgress = 2,
    Authenticated = 3,
    Error = 4
};

/**
 * @brief Interface for external key management
 */
class IDapWeb3ClientKeyProvider {
public:
    virtual ~IDapWeb3ClientKeyProvider() = default;
    
    // Client key management
    virtual QString getClientPrivateKeyPath() = 0;
    virtual QString getClientPublicKeyHex() = 0;
    virtual QString getClientKeyPassword() = 0;
    
    // Server verification
    virtual QString getServerPublicKeyHex() = 0;
    virtual bool isServerKeyTrusted(const QString& serverPublicKeyHex) = 0;
};

/**
 * @brief Secure Web3 API client with handshake protocol support
 */
class DapWebSecureClient : public DapWebSecurityBase
{
    Q_OBJECT

public:
    explicit DapWebSecureClient(QObject *parent = nullptr);
    ~DapWebSecureClient();
    
    // Initialization
    bool initialize(IDapWeb3ClientKeyProvider* keyProvider, const QString& serverUrl = "");
    void setKeyProvider(IDapWeb3ClientKeyProvider* keyProvider);
    void setServerUrl(const QString& url);
    void setClientId(const QString& clientId);
    void setCertificatePath(const QString& certificatePath);
    
    // Connection management
    void connectToServer();
    void disconnect();
    DapWeb3ClientState getConnectionState() const;
    QString getSessionToken() const;
    
    // API calls (require authentication)
    void getBalance(const QString& network, const QString& address);
    void createTransaction(const QString& network, const QString& chain, 
                          const QString& fromWallet, const QString& toAddr,
                          const QString& token, const QString& value);
    void getNetworkInfo(const QString& network);
    void customRequest(const QString& method, const QMap<QString, QString>& params);
    
    // Configuration
    void setRequestTimeout(int timeoutMs);
    void setAutoReconnect(bool enabled);

signals:
    void connectionStateChanged(DapWeb3ClientState newState, DapWeb3ClientState oldState);
    void handshakeCompleted(const QString& sessionToken);
    void requestCompleted(const QString& method, const QJsonObject& response);
    void requestFailed(const QString& method, const QString& error);
    void serverResponseVerified(bool verified);
    void disconnected(const QString& reason);

private slots:
    void onNetworkReplyFinished(QNetworkReply* reply);
    void onSslErrors(const QList<QSslError>& errors);
    void onRequestTimeout();

private:
    // Handshake protocol
    void sendHandshakeRequest();
    void processHandshakeResponse(const QJsonObject& response);
    void sendConfirmHandshakeRequest(const QString& nonce, int idUser);
    void processConfirmHandshakeResponse(const QJsonObject& response);
    bool verifyServerResponse(const QJsonObject& response);
    
    // Request creation
    QString createSecureUrl(const QString& method, const QMap<QString, QString>& params);
    QByteArray signRequestData(const QString& method, const QMap<QString, QString>& params,
                              const QString& timestamp, const QString& nonce);
    
    // Security helpers
    QString getClientPublicKeyHex();
    bool verifyOwnSignature(const QByteArray& data, const QByteArray& signature);
    
    // State management
    void setState(DapWeb3ClientState newState);
    void handleConnectionError(const QString& error);
    void resetConnection();
    
    // Network helpers
    void sendRequest(const QString& url, const QString& method = "");
    void processResponse(QNetworkReply* reply, const QString& method);

private:
    IDapWeb3ClientKeyProvider* m_keyProvider;
    QNetworkAccessManager* m_networkManager;
    dap_enc_key_t* m_clientPrivateKey;
    
    // Connection state
    DapWeb3ClientState m_connectionState;
    QString m_serverUrl;
    QString m_clientId;              // Client ID для handshake запросов
    QString m_sessionToken;
    QString m_serverPublicKey;
    
    // Certificate and commands data
    QString m_certificatePath;       // Path to certificate file for signing
    QStringList m_allowedCommands;   // Commands sent in handshake for ConfirmHandshake signing
    
    // Security tracking
    QSet<QString> m_usedNonces;
    QSet<QNetworkReply*> m_pendingRequests;
    
    // Configuration
    int m_requestTimeoutMs;
    bool m_autoReconnectEnabled;
    
    // Timers
    QTimer* m_requestTimer;
    
    // Constants
    static constexpr int DEFAULT_REQUEST_TIMEOUT_MS = 30000;
    static constexpr const char* DEFAULT_SERVER_URL = "http://localhost:8089";
};

#endif // DAPWEB3SECURECLIENT_H 