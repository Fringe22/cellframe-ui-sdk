#include "TestClient.h"
#include <QDebug>
#include <QCoreApplication>
#include <QUrl>

TestClient::TestClient(QObject *parent)
    : QObject{parent}
    , m_networkManager(nullptr)
    , m_secureClient(nullptr)
    , m_keyProvider(nullptr)
    , m_testTimer(new QTimer(this))
    , m_serverUrl(DEFAULT_SERVER_URL)
    , m_clientId("")                    // Инициализируем пустым, заполнится из Connect ответа
    , m_connectTestComplete(false)
    , m_handshakeTestComplete(false)
{
    // Initialize network manager
    m_networkManager = new QNetworkAccessManager(this);
    
    // Setup test timer for sequenced testing
    m_testTimer->setSingleShot(true);
    connect(m_testTimer, &QTimer::timeout, this, [this]() {
        qDebug() << "[TestClient] Timer fired - calling testHandshakeFlow";
        this->testHandshakeFlow();
    });
    
    qDebug() << "[TestClient] Initialized with server URL:" << m_serverUrl;
}

TestClient::~TestClient()
{
    cleanup();
}

void TestClient::startTesting()
{
    qDebug() << "[TestClient] ======= Starting Web3 API Test Suite =======";
    
    // Step 1: Test simple Connect request
    testConnectRequest();
}

void TestClient::testConnectRequest()
{
    qDebug() << "[TestClient] === Testing Connect Request ===";
    makeSimpleHttpRequest("Connect");
}

void TestClient::makeSimpleHttpRequest(const QString& method)
{
    QString url = QString("%1/?method=%2").arg(m_serverUrl).arg(method);
    
    qDebug() << "[TestClient] Making HTTP request to:" << url;
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "Web3TestClient/1.0");
    
    QNetworkReply* reply = m_networkManager->get(request);
    
    // Connect signals for this specific request
    connect(reply, &QNetworkReply::finished, this, &TestClient::onConnectRequestFinished);
    connect(reply, QOverload<QNetworkReply::NetworkError>::of(&QNetworkReply::errorOccurred),
            [this, method](QNetworkReply::NetworkError error) {
                qWarning() << "[TestClient] Network error for" << method << ":" << error;
            });
}

void TestClient::onConnectRequestFinished()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    reply->deleteLater();
    
    qDebug() << "[TestClient] Connect request finished";
    qDebug() << "[TestClient] HTTP Status:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    
    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "[TestClient] Connect request failed:" << reply->errorString();
        qWarning() << "[TestClient] Make sure server is running on" << m_serverUrl;
        
        // Still proceed to next test for demonstration
        qDebug() << "[TestClient] Proceeding to handshake test anyway...";
        m_testTimer->start(2000); // Wait 2 seconds before next test
        return;
    }
    
    // Parse response
    QByteArray responseData = reply->readAll();
    qDebug() << "[TestClient] Response data:" << responseData;
    
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isObject()) {
        QJsonObject response = doc.object();
        processConnectResponse(response);
    } else {
        qDebug() << "[TestClient] Response is not JSON, raw data:" << responseData;
    }
    
    m_connectTestComplete = true;
    
    // Wait a bit and then start handshake flow test
    qDebug() << "[TestClient] Connect test complete, starting handshake test in 2 seconds...";
    m_testTimer->start(2000);
}

void TestClient::processConnectResponse(const QJsonObject& response)
{
    qDebug() << "[TestClient] Processing Connect response...";
    qDebug() << "[TestClient] Response JSON:" << QJsonDocument(response).toJson(QJsonDocument::Compact);
    
    // Check for status = "ok" (новый формат ответа)
    if (response.contains("status") && response["status"].toString() == "ok") {
        qDebug() << "[TestClient] ✅ Connect request successful!";
        
        // Извлекаем ID из data.id
        if (response.contains("data")) {
            QJsonObject data = response["data"].toObject();
            if (data.contains("id")) {
                m_clientId = data["id"].toString();
                qDebug() << "[TestClient] Client ID received:" << m_clientId;
            } else {
                qWarning() << "[TestClient] No 'id' field in data object";
            }
        } else {
            qWarning() << "[TestClient] No 'data' field in response";
        }
        
        // Проверяем errorMsg
        if (response.contains("errorMsg")) {
            QString errorMsg = response["errorMsg"].toString();
            if (!errorMsg.isEmpty()) {
                qWarning() << "[TestClient] Server error message:" << errorMsg;
            }
        }
        
    } else if (response.contains("success") && response["success"].toBool()) {
        // Поддержка старого формата для обратной совместимости
        qDebug() << "[TestClient] ✅ Connect request successful! (legacy format)";
        
        if (response.contains("message")) {
            qDebug() << "[TestClient] Server message:" << response["message"].toString();
        }
        
        if (response.contains("serverInfo")) {
            QJsonObject serverInfo = response["serverInfo"].toObject();
            qDebug() << "[TestClient] Server info received:" << QJsonDocument(serverInfo).toJson(QJsonDocument::Compact);
        }
        
    } else {
        qDebug() << "[TestClient] ❌ Connect request failed";
        if (response.contains("error")) {
            qDebug() << "[TestClient] Error:" << response["error"].toString();
        }
        if (response.contains("errorMsg")) {
            qDebug() << "[TestClient] Error message:" << response["errorMsg"].toString();
        }
    }
}

void TestClient::testHandshakeFlow()
{
    qDebug() << "[TestClient] === Testing Handshake Flow with DapWebSecureClient ===";
    
    // Проверяем что у нас есть Client ID из Connect ответа
    if (m_clientId.isEmpty()) {
        qWarning() << "[TestClient] No Client ID available from Connect response! Using default ID.";
        m_clientId = "test_client_default_001";
    } else {
        qDebug() << "[TestClient] Using Client ID from Connect response:" << m_clientId;
    }
    
    setupSecureClient();
    
    if (m_secureClient) {
        qDebug() << "[TestClient] Starting secure connection...";
        m_secureClient->connectToServer();
    }
}

void TestClient::setupSecureClient()
{
    if (m_secureClient) {
        delete m_secureClient;
    }
    
    if (!m_keyProvider) {
        m_keyProvider = new TestKeyProvider();
    }
    
    m_secureClient = new DapWebSecureClient(this);
    
    // Connect signals
    connect(m_secureClient, &DapWebSecureClient::connectionStateChanged,
            this, &TestClient::onSecureClientStateChanged);
    connect(m_secureClient, &DapWebSecureClient::handshakeCompleted,
            this, &TestClient::onHandshakeCompleted);
    connect(m_secureClient, &DapWebSecureClient::requestCompleted,
            this, &TestClient::onRequestCompleted);
    connect(m_secureClient, &DapWebSecureClient::requestFailed,
            this, &TestClient::onRequestFailed);
    
    // Initialize with our test key provider and server URL
    bool initResult = m_secureClient->initialize(m_keyProvider, m_serverUrl);
    
    if (initResult) {
        qDebug() << "[TestClient] DapWebSecureClient initialized successfully";
        
        // Устанавливаем Client ID, полученный из Connect ответа
        m_secureClient->setClientId(m_clientId);
        qDebug() << "[TestClient] Client ID set for handshake:" << m_clientId;
        
        // Устанавливаем путь к сертификату для подписи ConfirmHandshake
        QString certificatePath = "test_client_certificate";  // Имя тестового сертификата
        m_secureClient->setCertificatePath(certificatePath);
        qDebug() << "[TestClient] Certificate path set:" << certificatePath;
        
    } else {
        qWarning() << "[TestClient] Failed to initialize DapWebSecureClient";
    }
}

void TestClient::onSecureClientStateChanged(DapWeb3ClientState newState, DapWeb3ClientState oldState)
{
    qDebug() << "[TestClient] Client state changed from" << static_cast<int>(oldState) 
             << "to" << static_cast<int>(newState);
    
    switch (newState) {
    case DapWeb3ClientState::Disconnected:
        qDebug() << "[TestClient] 🔴 Client disconnected";
        break;
    case DapWeb3ClientState::Connecting:
        qDebug() << "[TestClient] 🟡 Client connecting...";
        break;
    case DapWeb3ClientState::HandshakeInProgress:
        qDebug() << "[TestClient] 🟠 Handshake in progress...";
        break;
    case DapWeb3ClientState::Authenticated:
        qDebug() << "[TestClient] 🟢 Client authenticated!";
        break;
    case DapWeb3ClientState::Error:
        qDebug() << "[TestClient] 🔴 Client error state";
        break;
    }
}

void TestClient::onHandshakeCompleted(const QString& sessionToken)
{
    qDebug() << "[TestClient] ✅ Handshake completed successfully!";
    qDebug() << "[TestClient] Session token:" << sessionToken.left(16) + "...";
    
    m_handshakeTestComplete = true;
    
    // Test some API calls
    qDebug() << "[TestClient] Testing API calls...";
    if (m_secureClient) {
        m_secureClient->getNetworkInfo("testnet");
    }
}

void TestClient::onRequestCompleted(const QString& method, const QJsonObject& response)
{
    qDebug() << "[TestClient] ✅ Request completed:" << method;
    qDebug() << "[TestClient] Response:" << QJsonDocument(response).toJson(QJsonDocument::Compact);
    
    // After testing, we can exit
    QTimer::singleShot(2000, [this]() {
        qDebug() << "[TestClient] ======= Test Suite Complete =======";
        qDebug() << "[TestClient] Connect test:" << (m_connectTestComplete ? "✅ PASSED" : "❌ FAILED");
        qDebug() << "[TestClient] Handshake test:" << (m_handshakeTestComplete ? "✅ PASSED" : "❌ FAILED");
        
        QCoreApplication::quit();
    });
}

void TestClient::onRequestFailed(const QString& method, const QString& error)
{
    qWarning() << "[TestClient] ❌ Request failed:" << method;
    qWarning() << "[TestClient] Error:" << error;
}

void TestClient::cleanup()
{
    if (m_secureClient) {
        m_secureClient->disconnect();
        m_secureClient->deleteLater();
        m_secureClient = nullptr;
    }
    
    if (m_keyProvider) {
        delete m_keyProvider;
        m_keyProvider = nullptr;
    }
}
