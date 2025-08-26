#ifndef TESTCLIENT_H
#define TESTCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QUrlQuery>
#include <QTimer>
#include <QDebug>

// Include our copied dependencies
#include "DapWebSecureClient.h"

/**
 * @brief Simple implementation of key provider for testing
 */
class TestKeyProvider : public IDapWeb3ClientKeyProvider
{
public:
    TestKeyProvider() = default;
    
    // Client key management - stub implementation for testing
    QString getClientPrivateKeyPath() override {
        return "./test_client_key.pem"; // For testing purposes
    }
    
    QString getClientPublicKeyHex() override {
        // Return a dummy hex key for testing
        return "0x1234567890abcdef1234567890abcdef1234567890abcdef1234567890abcdef";
    }
    
    QString getClientKeyPassword() override {
        return ""; // No password for testing
    }
    
    // Server verification - stub implementation
    QString getServerPublicKeyHex() override {
        return "0xabcdef1234567890abcdef1234567890abcdef1234567890abcdef1234567890";
    }
    
    bool isServerKeyTrusted(const QString& serverPublicKeyHex) override {
        Q_UNUSED(serverPublicKeyHex);
        return true; // Trust all keys for testing
    }
};

/**
 * @brief Test client for Web3 API testing
 */
class TestClient : public QObject
{
    Q_OBJECT

public:
    explicit TestClient(QObject *parent = nullptr);
    ~TestClient();
    
    // Test methods
    void startTesting();
    void testConnectRequest();
    void testHandshakeFlow();

private slots:
    void onConnectRequestFinished();
    void onSecureClientStateChanged(DapWeb3ClientState newState, DapWeb3ClientState oldState);
    void onHandshakeCompleted(const QString& sessionToken);
    void onRequestCompleted(const QString& method, const QJsonObject& response);
    void onRequestFailed(const QString& method, const QString& error);

private:
    void makeSimpleHttpRequest(const QString& method);
    void processConnectResponse(const QJsonObject& response);
    void setupSecureClient();
    void cleanup();

private:
    QNetworkAccessManager* m_networkManager;
    DapWebSecureClient* m_secureClient;
    TestKeyProvider* m_keyProvider;
    QTimer* m_testTimer;
    
    QString m_serverUrl;
    QString m_clientId;              // ID получаемый из Connect ответа
    bool m_connectTestComplete;
    bool m_handshakeTestComplete;
    
    static constexpr const char* DEFAULT_SERVER_URL = "http://127.0.0.1:8045";
};

#endif // TESTCLIENT_H
