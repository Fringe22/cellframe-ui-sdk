#include "DapWebSecureClient.h"
#include <QDebug>
#include <QTimer>
#include <QSslError>
#include <QUrl>
#include <QNetworkRequest>
#include <QJsonDocument>
// Use real interface from cpp-cellframe/SDKInterface (included via CMake)
#include <DapCertificateInterface.h>

#define DEBUG qDebug() << "[Web3Client] [" << __func__ << "] "
#define WARNING qWarning() << "[Web3Client] [" << __func__ << "] "

DapWebSecureClient::DapWebSecureClient(QObject *parent)
    : DapWebSecurityBase{parent}
    , m_keyProvider(nullptr)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_clientPrivateKey(nullptr)
    , m_connectionState(DapWeb3ClientState::Disconnected)
    , m_serverUrl(DEFAULT_SERVER_URL)
    , m_requestTimeoutMs(DEFAULT_REQUEST_TIMEOUT_MS)
    , m_autoReconnectEnabled(false)
    , m_requestTimer(new QTimer(this))
{
    // Setup network manager
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &DapWebSecureClient::onNetworkReplyFinished);
    DEBUG << "Network manager connected to onNetworkReplyFinished slot";
    
    // Setup timeout timer
    m_requestTimer->setSingleShot(true);
    connect(m_requestTimer, &QTimer::timeout, this, &DapWebSecureClient::onRequestTimeout);
    
    DEBUG << "DapWebSecureClient created (STUB VERSION)";
}

DapWebSecureClient::~DapWebSecureClient()
{
    // Simplified cleanup for stub version
    if (m_clientPrivateKey) {
        // Note: In stub version, we don't actually manage real keys
        m_clientPrivateKey = nullptr;
    }
    
    DEBUG << "DapWebSecureClient destroyed";
}

bool DapWebSecureClient::initialize(IDapWeb3ClientKeyProvider* keyProvider, const QString& serverUrl)
{
    if (!keyProvider) {
        WARNING << "Key provider is null";
        return false;
    }
    
    m_keyProvider = keyProvider;
    
    if (!serverUrl.isEmpty()) {
        m_serverUrl = serverUrl;
    }
    
    DEBUG << "Initialized with server URL:" << m_serverUrl;
    DEBUG << "Client public key:" << m_keyProvider->getClientPublicKeyHex().left(32) + "...";
    
    // For stub version, we simulate successful key loading
    // In real implementation, this would load and validate actual keys
    m_clientPrivateKey = (dap_enc_key_t*)0x12345678; // Dummy pointer for stub
    
    DEBUG << "Client initialized successfully (STUB)";
    return true;
}

void DapWebSecureClient::setKeyProvider(IDapWeb3ClientKeyProvider* keyProvider)
{
    m_keyProvider = keyProvider;
}

void DapWebSecureClient::setServerUrl(const QString& url)
{
    m_serverUrl = url;
    DEBUG << "Server URL set to:" << m_serverUrl;
}

void DapWebSecureClient::setClientId(const QString& clientId)
{
    m_clientId = clientId;
    DEBUG << "Client ID set to:" << m_clientId;
}

void DapWebSecureClient::setCertificatePath(const QString& certificatePath)
{
    m_certificatePath = certificatePath;
    DEBUG << "Certificate path set to:" << m_certificatePath;
}

void DapWebSecureClient::connectToServer()
{
    if (m_connectionState != DapWeb3ClientState::Disconnected) {
        WARNING << "Already connected or connecting";
        return;
    }
    
    DEBUG << "Connecting to server:" << m_serverUrl;
    setState(DapWeb3ClientState::Connecting);
    
    // Start handshake process
    sendHandshakeRequest();
}

void DapWebSecureClient::disconnect()
{
    DEBUG << "Disconnecting from server";
    
    setState(DapWeb3ClientState::Disconnected);
    m_sessionToken.clear();
    m_serverPublicKey.clear();
    
    // Cancel any pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        reply->abort();
        reply->deleteLater();
    }
    m_pendingRequests.clear();
    
    emit disconnected("User requested disconnect");
}

DapWeb3ClientState DapWebSecureClient::getConnectionState() const
{
    return m_connectionState;
}

QString DapWebSecureClient::getSessionToken() const
{
    return m_sessionToken;
}

void DapWebSecureClient::sendHandshakeRequest()
{
    if (!m_keyProvider) {
        handleConnectionError("No key provider configured");
        return;
    }
    
    DEBUG << "Sending handshake request";
    setState(DapWeb3ClientState::HandshakeInProgress);
    
    // Create handshake URL with parameters
    QUrlQuery query;
    query.addQueryItem("method", "Handshake");
    
    // Используем динамический client ID, полученный из Connect ответа
    QString clientId = m_clientId.isEmpty() ? "test_client_fallback_001" : m_clientId;
    DEBUG << "Using client ID for handshake:" << clientId;
    query.addQueryItem("id", clientId);
    
    query.addQueryItem("publicKey", m_keyProvider->getClientPublicKeyHex());
    query.addQueryItem("applicationName", "Web3TestClient");
    
    // Store commands for later use in ConfirmHandshake
    m_allowedCommands = QStringList{"getBalance", "getNetworkInfo"};
    QString commandsStr = m_allowedCommands.join(",");
    query.addQueryItem("allowedCommands", commandsStr);
    
    QString url = m_serverUrl + "/?" + query.toString();
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "DapWebSecureClient/1.0 (Stub)");
    
    QNetworkReply* reply = m_networkManager->get(request);
    reply->setProperty("method", "Handshake"); // Set method for proper response handling
    m_pendingRequests.insert(reply);
    
    // Start timeout timer
    m_requestTimer->start(m_requestTimeoutMs);
    
    DEBUG << "Handshake request sent to:" << url;
}

void DapWebSecureClient::processHandshakeResponse(const QJsonObject& response)
{
    DEBUG << "Processing handshake response";
    
    // Check response status
    if (response["status"].toString() != "ok") {
        QString errorMsg = response["errorMsg"].toString();
        if (errorMsg.isEmpty()) {
            errorMsg = "Server returned non-ok status";
        }
        WARNING << "Handshake failed:" << errorMsg;
        handleConnectionError("Handshake failed: " + errorMsg);
        return;
    }
    
    // Extract data object
    QJsonObject data = response["data"].toObject();
    if (data.isEmpty()) {
        WARNING << "Handshake failed: no data object in response";
        handleConnectionError("Handshake failed: no data object in response");
        return;
    }
    
    if (data["success"].toBool()) {
        // Extract handshake data for ConfirmHandshake
        QString nonce = data["nonce"].toString();
        int idUser = data["idUser"].toInt();
        QString serverPublicKey = data["serverPublicKey"].toString();
        
        if (!serverPublicKey.isEmpty()) {
            m_serverPublicKey = serverPublicKey;
        }
        
        DEBUG << "Handshake response received successfully!";
        DEBUG << "Nonce:" << nonce.left(16) + "...";
        DEBUG << "IdUser:" << idUser;
        
        // Don't complete handshake yet - need to send ConfirmHandshake
        DEBUG << "Proceeding to ConfirmHandshake...";
        sendConfirmHandshakeRequest(nonce, idUser);
        
    } else {
        QString error = data["error"].toString();
        if (error.isEmpty()) {
            error = "Handshake not successful";
        }
        
        WARNING << "Handshake failed:" << error;
        handleConnectionError("Handshake failed: " + error);
    }
}

void DapWebSecureClient::sendConfirmHandshakeRequest(const QString& nonce, int idUser)
{
    if (m_certificatePath.isEmpty()) {
        handleConnectionError("Certificate path not set for ConfirmHandshake");
        return;
    }
    
    DEBUG << "Sending ConfirmHandshake request";
    DEBUG << "Nonce:" << nonce.left(16) + "...";
    DEBUG << "IdUser:" << idUser;
    DEBUG << "Certificate path:" << m_certificatePath;
    
    // Prepare data for signing: nonce + timestamp + commands
    QString timestamp = QString::number(QDateTime::currentSecsSinceEpoch());
    QString commandsStr = m_allowedCommands.join(",");
    
    // Create data string to sign (nonce + timestamp + commands)
    QString dataToSign = nonce + timestamp + commandsStr;
    QByteArray dataToSignBytes = dataToSign.toUtf8();
    std::vector<uint8_t> dataBytes(dataToSignBytes.begin(), dataToSignBytes.end());
    
    DEBUG << "Data to sign:" << dataToSign;
    DEBUG << "Commands:" << commandsStr;
    DEBUG << "Timestamp:" << timestamp;
    
    // Sign data using certificate
    std::vector<uint8_t> signature;
    DapCertificateInterface::OperationResult signResult = 
        DapCertificateInterface::signData(m_certificatePath.toStdString(), dataBytes, signature);
    
    if (!signResult.success) {
        QString error = QString("Failed to sign data: %1").arg(QString::fromStdString(signResult.errorMessage));
        WARNING << error;
        handleConnectionError(error);
        return;
    }
    
    // Convert signature to hex
    QByteArray signatureHex = QByteArray(reinterpret_cast<const char*>(signature.data()), 
                                        static_cast<int>(signature.size())).toHex();
    
    DEBUG << "Signature created successfully, size:" << signature.size() << "bytes";
    
    // Create ConfirmHandshake request
    QUrlQuery query;
    query.addQueryItem("method", "ConfirmHandshake");
    query.addQueryItem("nonce", nonce);
    query.addQueryItem("timestamp", timestamp);
    query.addQueryItem("commands", commandsStr);
    query.addQueryItem("signature", signatureHex);
    query.addQueryItem("idUser", QString::number(idUser));
    
    QString url = m_serverUrl + "/?" + query.toString();
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "DapWebSecureClient/1.0 (ConfirmHandshake)");
    
    QNetworkReply* reply = m_networkManager->get(request);
    reply->setProperty("method", "ConfirmHandshake"); // Set method for proper response handling
    m_pendingRequests.insert(reply);
    
    // Start timeout timer
    m_requestTimer->start(m_requestTimeoutMs);
    
    DEBUG << "ConfirmHandshake request sent to:" << url;
}

void DapWebSecureClient::processConfirmHandshakeResponse(const QJsonObject& response)
{
    DEBUG << "Processing ConfirmHandshake response";
    
    if (response["success"].toBool()) {
        // ConfirmHandshake successful - now we're fully authenticated
        m_sessionToken = response["sessionToken"].toString();
        if (m_sessionToken.isEmpty()) {
            m_sessionToken = response["nonce"].toString(); // Fallback to nonce
        }
        
        setState(DapWeb3ClientState::Authenticated);
        
        DEBUG << "ConfirmHandshake successful! Full authentication completed.";
        DEBUG << "Session token:" << m_sessionToken.left(16) + "...";
        
        emit handshakeCompleted(m_sessionToken);
        
    } else {
        QString error = response["error"].toString();
        if (error.isEmpty()) {
            error = "Unknown ConfirmHandshake error";
        }
        
        WARNING << "ConfirmHandshake failed:" << error;
        handleConnectionError("ConfirmHandshake failed: " + error);
    }
}

bool DapWebSecureClient::verifyServerResponse(const QJsonObject& response)
{
    // Stub implementation - always verify successfully for testing
    Q_UNUSED(response);
    
    DEBUG << "Server response verified (STUB - always true)";
    emit serverResponseVerified(true);
    return true;
}

void DapWebSecureClient::getBalance(const QString& network, const QString& address)
{
    QMap<QString, QString> params;
    params["network"] = network;
    params["address"] = address;
    
    customRequest("getBalance", params);
}

void DapWebSecureClient::createTransaction(const QString& network, const QString& chain,
                                         const QString& fromWallet, const QString& toAddr,
                                         const QString& token, const QString& value)
{
    QMap<QString, QString> params;
    params["network"] = network;
    params["chain"] = chain;
    params["fromWallet"] = fromWallet;
    params["toAddr"] = toAddr;
    params["token"] = token;
    params["value"] = value;
    
    customRequest("createTransaction", params);
}

void DapWebSecureClient::getNetworkInfo(const QString& network)
{
    QMap<QString, QString> params;
    params["network"] = network;
    
    customRequest("getNetworkInfo", params);
}

void DapWebSecureClient::customRequest(const QString& method, const QMap<QString, QString>& params)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed(method, "Not authenticated");
        return;
    }
    
    DEBUG << "Making custom request:" << method;
    
    QString url = createSecureUrl(method, params);
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "DapWebSecureClient/1.0 (Stub)");
    
    QNetworkReply* reply = m_networkManager->get(request);
    m_pendingRequests.insert(reply);
    
    // Store method name for response processing
    reply->setProperty("method", method);
    
    DEBUG << "Request sent:" << url;
}

QString DapWebSecureClient::createSecureUrl(const QString& method, const QMap<QString, QString>& params)
{
    QUrlQuery query;
    query.addQueryItem("method", method);
    
    // Add all parameters
    for (auto it = params.begin(); it != params.end(); ++it) {
        query.addQueryItem(it.key(), it.value());
    }
    
    // Add authentication parameters
    if (!m_sessionToken.isEmpty()) {
        query.addQueryItem("sessionToken", m_sessionToken);
    }
    
    // Add timestamp
    query.addQueryItem("timestamp", QString::number(QDateTime::currentMSecsSinceEpoch()));
    
    // Add nonce
    query.addQueryItem("nonce", generateSecureNonce());
    
    return m_serverUrl + "/?" + query.toString();
}

QByteArray DapWebSecureClient::signRequestData(const QString& method, const QMap<QString, QString>& params,
                                              const QString& timestamp, const QString& nonce)
{
    // Stub implementation - return dummy signature
    Q_UNUSED(method);
    Q_UNUSED(params);
    Q_UNUSED(timestamp);
    Q_UNUSED(nonce);
    
    DEBUG << "Creating request signature (STUB)";
    
    // Return dummy signature bytes
    return QByteArray::fromHex("aabbccddeeff1122334455667788990011223344556677889900aabbccddeeff");
}

void DapWebSecureClient::setState(DapWeb3ClientState newState)
{
    if (m_connectionState != newState) {
        DapWeb3ClientState oldState = m_connectionState;
        m_connectionState = newState;
        
        emit connectionStateChanged(newState, oldState);
    }
}

void DapWebSecureClient::handleConnectionError(const QString& error)
{
    WARNING << "Connection error:" << error;
    
    setState(DapWeb3ClientState::Error);
    emit requestFailed("connection", error);
    
    if (m_autoReconnectEnabled) {
        DEBUG << "Auto-reconnect enabled, will retry in 5 seconds";
        QTimer::singleShot(5000, this, &DapWebSecureClient::connectToServer);
    }
}

void DapWebSecureClient::resetConnection()
{
    DEBUG << "Resetting connection";
    
    m_sessionToken.clear();
    m_serverPublicKey.clear();
    setState(DapWeb3ClientState::Disconnected);
}

void DapWebSecureClient::onNetworkReplyFinished(QNetworkReply* reply)
{
    DEBUG << "=== onNetworkReplyFinished called ===";
    if (!reply) {
        DEBUG << "Reply parameter is null! Returning.";
        return;
    }
    
    DEBUG << "Reply URL:" << reply->url().toString();
    DEBUG << "Reply error:" << reply->error();
    DEBUG << "Pending requests count before removing:" << m_pendingRequests.size();
    
    m_pendingRequests.remove(reply);
    reply->deleteLater();
    
    // Stop timeout timer if no more pending requests
    if (m_pendingRequests.isEmpty()) {
        m_requestTimer->stop();
        DEBUG << "Request timer stopped - no more pending requests";
    }
    
    QString method = reply->property("method").toString();
    DEBUG << "Method from property:" << method;
    
    if (method.isEmpty()) {
        // Try to determine method from URL
        QString url = reply->url().toString();
        if (url.contains("ConfirmHandshake")) {
            method = "ConfirmHandshake";
        } else {
            method = "Handshake"; // Default for handshake responses
        }
        DEBUG << "Method determined from URL:" << method;
    }
    
    DEBUG << "Calling processResponse with method:" << method;
    processResponse(reply, method);
}

void DapWebSecureClient::processResponse(QNetworkReply* reply, const QString& method)
{
    DEBUG << "=== processResponse called for method:" << method << "===";
    
    if (reply->error() != QNetworkReply::NoError) {
        WARNING << "Network error for" << method << ":" << reply->errorString();
        emit requestFailed(method, reply->errorString());
        
        if (method == "Handshake") {
            handleConnectionError("Handshake network error: " + reply->errorString());
        } else if (method == "ConfirmHandshake") {
            handleConnectionError("ConfirmHandshake network error: " + reply->errorString());
        }
        return;
    }
    
    QByteArray responseData = reply->readAll();
    DEBUG << "Response received for" << method << ":" << responseData.size() << "bytes";
    DEBUG << "Response data:" << responseData;
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (!doc.isObject()) {
        WARNING << "Invalid JSON response for" << method;
        WARNING << "Raw response data was:" << responseData;
        emit requestFailed(method, "Invalid JSON response");
        return;
    }
    
    QJsonObject response = doc.object();
    
    // Handle handshake response specially
    if (method == "Handshake") {
        processHandshakeResponse(response);
    } else if (method == "ConfirmHandshake") {
        processConfirmHandshakeResponse(response);
    } else {
        // Verify server response (stub implementation)
        if (verifyServerResponse(response)) {
            emit requestCompleted(method, response);
        } else {
            emit requestFailed(method, "Server response verification failed");
        }
    }
}

void DapWebSecureClient::onSslErrors(const QList<QSslError>& errors)
{
    WARNING << "SSL errors occurred:";
    for (const QSslError& error : errors) {
        WARNING << " -" << error.errorString();
    }
    
    // For testing purposes, we might want to ignore SSL errors
    // In production, proper SSL verification should be implemented
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (reply) {
        reply->ignoreSslErrors();
    }
}

void DapWebSecureClient::onRequestTimeout()
{
    WARNING << "Request timeout occurred";
    
    // Cancel all pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        reply->abort();
    }
    
    if (m_connectionState == DapWeb3ClientState::HandshakeInProgress) {
        handleConnectionError("Handshake timeout");
    } else {
        emit requestFailed("timeout", "Request timeout");
    }
}

QString DapWebSecureClient::getClientPublicKeyHex()
{
    if (!m_keyProvider) {
        return QString();
    }
    
    return m_keyProvider->getClientPublicKeyHex();
}

bool DapWebSecureClient::verifyOwnSignature(const QByteArray& data, const QByteArray& signature)
{
    // Stub implementation - always verify successfully
    Q_UNUSED(data);
    Q_UNUSED(signature);
    
    DEBUG << "Own signature verified (STUB - always true)";
    return true;
}

void DapWebSecureClient::setRequestTimeout(int timeoutMs)
{
    m_requestTimeoutMs = timeoutMs;
    DEBUG << "Request timeout set to" << timeoutMs << "ms";
}

void DapWebSecureClient::setAutoReconnect(bool enabled)
{
    m_autoReconnectEnabled = enabled;
    DEBUG << "Auto-reconnect" << (enabled ? "enabled" : "disabled");
}

void DapWebSecureClient::sendRequest(const QString& url, const QString& method)
{
    Q_UNUSED(url);
    Q_UNUSED(method);
    // This method is implemented via other methods in our stub version
}

// Additional stub implementations for missing DAP functions
namespace {
    void stub_log_info(const QString& message) {
        qDebug() << "[DAP_STUB]" << message;
    }
}