#include "DapWebSecureClient.h"
#include "dap_cert.h"
#include <QDebug>
#include <QTimer>
#include <QSslError>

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
    // connect(m_networkManager, &QNetworkAccessManager::finished,
    //         this, &DapWebSecureClient::onNetworkReplyFinished);
    // connect(m_networkManager, &QNetworkAccessManager::sslErrors,
    //         this, &DapWebSecureClient::onSslErrors);
    
    // Setup request timer
    m_requestTimer->setSingleShot(true);
    connect(m_requestTimer, &QTimer::timeout,
            this, &DapWebSecureClient::onRequestTimeout);
}

DapWebSecureClient::~DapWebSecureClient()
{
    if (m_clientPrivateKey) {
        dap_enc_key_delete(m_clientPrivateKey);
    }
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
    
    // Load client private key
    QString keyPath = m_keyProvider->getClientPrivateKeyPath();
    QString password = m_keyProvider->getClientKeyPassword();
    
    if (keyPath.isEmpty()) {
        WARNING << "Client private key path is empty";
        return false;
    }
    
    // Load certificate using DapCertificateInterface  
    // Note: Password support not implemented yet, using standard file loading
    auto certResult = DapCertificateInterface::loadCertificateFromFile(keyPath.toStdString());
    
    if (certResult.success && certResult.certificate) {
        m_clientPrivateKey = certResult.certificate->enc_key;
        // Prevent double deletion - certificate cleanup will be handled separately
        certResult.certificate->enc_key = nullptr;
        dap_cert_delete(certResult.certificate);
    } else {
        m_clientPrivateKey = nullptr;
    }
    
    if (!m_clientPrivateKey) {
        WARNING << "Failed to load client private key from" << keyPath 
                << "Error:" << QString::fromStdString(certResult.errorMessage);
        return false;
    }
    
    // Verify key has signing capability
    if (!m_clientPrivateKey->priv_key_data || m_clientPrivateKey->priv_key_data_size == 0) {
        WARNING << "Private key has no signing data";
        dap_enc_key_delete(m_clientPrivateKey);
        m_clientPrivateKey = nullptr;
        return false;
    }
    
    DEBUG << "✅ Client initialized successfully";
    DEBUG << "Server URL:" << m_serverUrl;
    DEBUG << "Key type:" << dap_enc_get_type_name(m_clientPrivateKey->type);
    
    return true;
}

void DapWebSecureClient::setKeyProvider(IDapWeb3ClientKeyProvider* keyProvider)
{
    m_keyProvider = keyProvider;
}

void DapWebSecureClient::setServerUrl(const QString& url)
{
    m_serverUrl = url;
}

void DapWebSecureClient::connectToServer()
{
    if (m_connectionState != DapWeb3ClientState::Disconnected) {
        DEBUG << "Already connecting or connected, state:" << static_cast<int>(m_connectionState);
        return;
    }
    
    if (!m_keyProvider || !m_clientPrivateKey) {
        handleConnectionError("Client not properly initialized");
        return;
    }
    
    DEBUG << "🔗 Connecting to server:" << m_serverUrl;
    setState(DapWeb3ClientState::Connecting);
    
    // Start handshake
    sendHandshakeRequest();
}

void DapWebSecureClient::disconnect()
{
    DEBUG << "🔌 Disconnecting from server";
    
    // Cancel pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        reply->abort();
    }
    m_pendingRequests.clear();
    
    // Reset state
    resetConnection();
    setState(DapWeb3ClientState::Disconnected);
    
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

// ============== API METHODS ==============

void DapWebSecureClient::getBalance(const QString& network, const QString& address)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed("GetBalance", "Not authenticated");
        return;
    }
    
    QMap<QString, QString> params;
    params["net"] = network;
    params["addr"] = address;
    
    QString url = createSecureUrl("GetBalance", params);
    if (!url.isEmpty()) {
        sendRequest(url, "GetBalance");
    }
}

void DapWebSecureClient::createTransaction(const QString& network, const QString& chain,
                                          const QString& fromWallet, const QString& toAddr,
                                          const QString& token, const QString& value)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed("TxCreate", "Not authenticated");
        return;
    }
    
    QMap<QString, QString> params;
    params["net"] = network;
    params["chain"] = chain;
    params["from_wallet"] = fromWallet;
    params["to_addr"] = toAddr;
    params["token"] = token;
    params["value"] = value;
    
    QString url = createSecureUrl("TxCreate", params);
    if (!url.isEmpty()) {
        sendRequest(url, "TxCreate");
    }
}

void DapWebSecureClient::getNetworkInfo(const QString& network)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed("GetNetInfo", "Not authenticated");
        return;
    }
    
    QMap<QString, QString> params;
    params["net"] = network;
    
    QString url = createSecureUrl("GetNetInfo", params);
    if (!url.isEmpty()) {
        sendRequest(url, "GetNetInfo");
    }
}

void DapWebSecureClient::customRequest(const QString& method, const QMap<QString, QString>& params)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed(method, "Not authenticated");
        return;
    }
    
    QString url = createSecureUrl(method, params);
    if (!url.isEmpty()) {
        sendRequest(url, method);
    }
}

void DapWebSecureClient::setRequestTimeout(int timeoutMs)
{
    m_requestTimeoutMs = timeoutMs;
}

void DapWebSecureClient::setAutoReconnect(bool enabled)
{
    m_autoReconnectEnabled = enabled;
}

// ============== HANDSHAKE PROTOCOL ==============

void DapWebSecureClient::sendHandshakeRequest()
{
    DEBUG << "🤝 Sending handshake request";
    setState(DapWeb3ClientState::HandshakeInProgress);
    
    // Generate security parameters
    QString timestamp = QString::number(QDateTime::currentMSecsSinceEpoch());
    QString nonce = generateSecureNonce();
    QString publicKey = getClientPublicKeyHex();
    
    if (publicKey.isEmpty()) {
        handleConnectionError("Failed to extract client public key");
        return;
    }
    
    // Create handshake data for signing
    QString handshakeData = QString("method=Handshake&publicKey=%1&timestamp=%2&nonce=%3")
                           .arg(publicKey, timestamp, nonce);
    QByteArray dataBytes = handshakeData.toUtf8();
    
    // Sign handshake data
    QByteArray signature = signRequestData("Handshake", {}, timestamp, nonce);
    if (signature.isEmpty()) {
        handleConnectionError("Failed to sign handshake data");
        return;
    }
    
    // Build handshake URL
    QUrlQuery query;
    query.addQueryItem("method", "Handshake");
    query.addQueryItem("publicKey", publicKey);
    query.addQueryItem("timestamp", timestamp);
    query.addQueryItem("nonce", nonce);
    query.addQueryItem("signature", signature.toHex());
    
    QString url = QString("%1/?%2").arg(m_serverUrl, query.toString());
    
    DEBUG << "Sending handshake to:" << m_serverUrl;
    sendRequest(url, "Handshake");
}

void DapWebSecureClient::processHandshakeResponse(const QJsonObject& response)
{
    DEBUG << "🤝 Processing handshake response";
    
    // Check response status
    QString status = response["status"].toString();
    if (status != "ok") {
        QString errorMsg = response["errorMsg"].toString();
        if (errorMsg.isEmpty()) {
            errorMsg = "Handshake failed with status: " + status;
        }
        handleConnectionError(errorMsg);
        return;
    }
    
    // Extract handshake data
    m_sessionToken = response["sessionToken"].toString();
    m_serverPublicKey = response["serverPublicKey"].toString();
    
    if (m_sessionToken.isEmpty() || m_serverPublicKey.isEmpty()) {
        handleConnectionError("Invalid handshake response: missing session token or server public key");
        return;
    }
    
    // Verify server response signature
    if (!verifyServerResponse(response)) {
        handleConnectionError("Server response signature verification failed");
        return;
    }
    
    // Verify server public key is trusted
    if (!m_keyProvider->isServerKeyTrusted(m_serverPublicKey)) {
        handleConnectionError("Server public key is not trusted");
        return;
    }
    
    // Handshake completed successfully
    setState(DapWeb3ClientState::Authenticated);
    emit handshakeCompleted(m_sessionToken);
    
    DEBUG << "✅ Handshake completed successfully";
    DEBUG << "Session token:" << m_sessionToken;
    DEBUG << "Server public key:" << m_serverPublicKey.left(16) + "...";
}

bool DapWebSecureClient::verifyServerResponse(const QJsonObject& response)
{
    QString serverSignatureHex = response["serverSignature"].toString();
    if (serverSignatureHex.isEmpty()) {
        WARNING << "No server signature in response";
        return false;
    }
    
    // Create response copy without signature for verification
    QJsonObject responseForVerification = response;
    responseForVerification.remove("serverSignature");
    
    QByteArray responseData = QJsonDocument(responseForVerification).toJson(QJsonDocument::Compact);
    QByteArray serverSignature = QByteArray::fromHex(serverSignatureHex.toUtf8());
    
    if (serverSignature.size() < sizeof(dap_sign_hdr_t)) {
        WARNING << "Invalid server signature size";
        return false;
    }
    
    // Create dap_sign_t from signature bytes
    dap_sign_t* signature = (dap_sign_t*)DAP_NEW_SIZE(char, serverSignature.size());
    if (!signature) {
        return false;
    }
    
    memcpy(signature, serverSignature.constData(), serverSignature.size());
    
    // Verify signature
    int result = dap_sign_verify(signature, responseData.constData(), responseData.size());
    
    DAP_DELETE(signature);
    
    bool verified = (result == 0);
    emit serverResponseVerified(verified);
    
    if (verified) {
        DEBUG << "✅ Server response signature verified";
    } else {
        WARNING << "❌ Server response signature verification failed, code:" << result;
    }
    
    return verified;
}

// ============== REQUEST CREATION ==============

QString DapWebSecureClient::createSecureUrl(const QString& method, const QMap<QString, QString>& params)
{
    if (!m_clientPrivateKey) {
        emit requestFailed(method, "Client not initialized");
        return QString();
    }
    
    if (m_sessionToken.isEmpty()) {
        emit requestFailed(method, "No active session");
        return QString();
    }
    
    // Generate security parameters
    QString timestamp = QString::number(QDateTime::currentMSecsSinceEpoch());
    QString nonce = generateSecureNonce();
    QString publicKey = getClientPublicKeyHex();
    
    // Sign request data
    QByteArray signature = signRequestData(method, params, timestamp, nonce);
    if (signature.isEmpty()) {
        emit requestFailed(method, "Failed to create signature");
        return QString();
    }
    
    // Build URL with parameters
    QUrlQuery query;
    query.addQueryItem("method", method);
    
    // Add business parameters
    for (auto it = params.begin(); it != params.end(); ++it) {
        query.addQueryItem(it.key(), it.value());
    }
    
    // Add security parameters
    query.addQueryItem("timestamp", timestamp);
    query.addQueryItem("nonce", nonce);
    query.addQueryItem("publicKey", publicKey);
    query.addQueryItem("sessionToken", m_sessionToken);
    query.addQueryItem("signature", signature.toHex());
    
    QString url = QString("%1/?%2").arg(m_serverUrl, query.toString());
    
    DEBUG << "🔐 Created secure URL for method:" << method;
    return url;
}

QByteArray DapWebSecureClient::signRequestData(const QString& method, 
                                               const QMap<QString, QString>& params,
                                               const QString& timestamp, 
                                               const QString& nonce)
{
    // Prepare data map for signing
    QMap<QString, QString> dataMap = params;
    dataMap["method"] = method;
    dataMap["timestamp"] = timestamp;
    dataMap["nonce"] = nonce;
    dataMap["publicKey"] = getClientPublicKeyHex();
    
    // Add session token for authenticated requests (not for handshake)
    if (method != "Handshake" && !m_sessionToken.isEmpty()) {
        dataMap["sessionToken"] = m_sessionToken;
    }
    
    // Use base class method to reconstruct signed data
    QByteArray dataBytes = reconstructSignedData(dataMap);
    
    DEBUG << "Signing data:" << QString::fromUtf8(dataBytes).left(100) + "...";
    
    // Create signature
    dap_sign_t* signature = dap_sign_create(m_clientPrivateKey, 
                                          dataBytes.constData(), 
                                          dataBytes.size());
    
    if (!signature) {
        WARNING << "Failed to create signature";
        return QByteArray();
    }
    
    uint64_t signatureSize = dap_sign_get_size(signature);
    QByteArray result(reinterpret_cast<const char*>(signature), signatureSize);
    
    DAP_DELETE(signature);
    
    DEBUG << "✅ Signature created, size:" << result.size() << "bytes";
    return result;
}

// ============== HELPERS ==============

// generateNonce method moved to DapWebSecurityBase as generateSecureNonce

QString DapWebSecureClient::getClientPublicKeyHex()
{
    if (!m_clientPrivateKey) {
        return QString();
    }
    
    size_t pubKeySize = 0;
    uint8_t* pubKeyData = dap_enc_key_serialize_pub_key(m_clientPrivateKey, &pubKeySize);
    
    if (!pubKeyData || pubKeySize == 0) {
        WARNING << "Failed to serialize public key";
        return QString();
    }
    
    QByteArray pubKeyArray(reinterpret_cast<const char*>(pubKeyData), pubKeySize);
    QString result = pubKeyArray.toHex();
    
    DAP_DELETE(pubKeyData);
    return result;
}

bool DapWebSecureClient::verifyOwnSignature(const QByteArray& data, const QByteArray& signature)
{
    if (signature.size() < sizeof(dap_sign_hdr_t)) {
        return false;
    }
    
    dap_sign_t* sign = reinterpret_cast<dap_sign_t*>(const_cast<char*>(signature.constData()));
    int result = dap_sign_verify(sign, data.constData(), data.size());
    
    return (result == 0);
}

void DapWebSecureClient::setState(DapWeb3ClientState newState)
{
    if (m_connectionState != newState) {
        DapWeb3ClientState oldState = m_connectionState;
        m_connectionState = newState;
        emit connectionStateChanged(newState, oldState);
        
        DEBUG << "Connection state changed:" << static_cast<int>(oldState) 
              << "→" << static_cast<int>(newState);
    }
}

void DapWebSecureClient::handleConnectionError(const QString& error)
{
    WARNING << "Connection error:" << error;
    setState(DapWeb3ClientState::Error);
    emit requestFailed("Connection", error);
    
    if (m_autoReconnectEnabled) {
        DEBUG << "Auto-reconnect enabled, will retry in 5 seconds";
        QTimer::singleShot(5000, this, &DapWebSecureClient::connectToServer);
    }
}

void DapWebSecureClient::resetConnection()
{
    m_sessionToken.clear();
    m_serverPublicKey.clear();
    m_usedNonces.clear();
}

// ============== NETWORK HANDLING ==============

void DapWebSecureClient::sendRequest(const QString& url, const QString& method)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setRawHeader("User-Agent", "CellframeWeb3SecureClient/1.0");
    request.setRawHeader("Accept", "application/json");
    
    QNetworkReply* reply = m_networkManager->get(request);
    reply->setProperty("method", method);
    
    m_pendingRequests.insert(reply);
    
    // Start request timeout
    m_requestTimer->start(m_requestTimeoutMs);
    
    DEBUG << "📡 HTTP request sent for method:" << method;
}

void DapWebSecureClient::processResponse(QNetworkReply* reply, const QString& method)
{
    m_pendingRequests.remove(reply);
    
    if (reply->error() != QNetworkReply::NoError) {
        QString errorMsg = reply->errorString();
        WARNING << "Network error for method" << method << ":" << errorMsg;
        
        if (method == "Handshake") {
            handleConnectionError(errorMsg);
        } else {
            emit requestFailed(method, errorMsg);
        }
        return;
    }
    
    QByteArray responseData = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    
    if (doc.isNull()) {
        QString errorMsg = "Invalid JSON response";
        WARNING << errorMsg << "for method" << method;
        
        if (method == "Handshake") {
            handleConnectionError(errorMsg);
        } else {
            emit requestFailed(method, errorMsg);
        }
        return;
    }
    
    QJsonObject response = doc.object();
    
    DEBUG << "✅ Response received for method" << method;
    
    // Handle handshake response specially
    if (method == "Handshake") {
        processHandshakeResponse(response);
    } else {
        // Verify server signature for regular responses
        if (verifyServerResponse(response)) {
            emit requestCompleted(method, response);
        } else {
            emit requestFailed(method, "Server response signature verification failed");
        }
    }
}

void DapWebSecureClient::onNetworkReplyFinished()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {
        return;
    }
    
    QString method = reply->property("method").toString();
    processResponse(reply, method);
    
    reply->deleteLater();
}

void DapWebSecureClient::onSslErrors(const QList<QSslError>& errors)
{
    for (const auto& error : errors) {
        WARNING << "SSL Error:" << error.errorString();
    }
}

void DapWebSecureClient::onRequestTimeout()
{
    WARNING << "Request timeout occurred";
    
    // Cancel all pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        QString method = reply->property("method").toString();
        emit requestFailed(method, "Request timeout");
        reply->abort();
    }
    m_pendingRequests.clear();
}
