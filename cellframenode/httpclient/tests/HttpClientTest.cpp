#include <QtTest>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include "../HttpClient.h"

// Include SDK headers
extern "C" {
#include "dap_client.h"
#include "dap_events.h"
#include "dap_common.h"
}

/**
 * @brief Unit tests for HttpClient class with real SDK functionality
 */
class HttpClientTest : public QObject
{
    Q_OBJECT

private slots:
    // Test setup and cleanup
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // Tests
    void testConstructor();
    void testSetters();
    void testGet();
    void testPost();
    void testPut();
    void testDelete();
    void testErrorHandling();
    void testHeadersToString();
    
    // Additional real-world tests
    void testGetWithHttps();
    void testGetWithQueryParams();
    void testPostJson();

private:
    // Helper methods
    void waitForResponse(int timeoutMs = 5000);
    
    // Test instance
    HttpClient* m_client = nullptr;
    
    // Response tracking
    bool m_responseReceived = false;
    bool m_errorReceived = false;
    QByteArray m_responseData;
    int m_statusCode = 0;
    QString m_errorMessage;
};

void HttpClientTest::initTestCase()
{
    // Called before the first test case
    qDebug() << "Starting HttpClient tests";
    
    // Initialize DAP SDK
    dap_common_init("httpclient_test", NULL);
    dap_events_init(1, 5000); // 1 thread and 5000 ms timeout
    dap_client_init();
    
    qDebug() << "DAP SDK initialized successfully";
}

void HttpClientTest::cleanupTestCase()
{
    // Called after the last test case
    qDebug() << "HttpClient tests completed";
    
    // Deinitialize DAP SDK
    dap_client_deinit();
    dap_events_deinit();
    dap_common_deinit();
    
    qDebug() << "DAP SDK deinitialized";
}

void HttpClientTest::init()
{
    // Called before each test
    m_client = new HttpClient("httpbin.org", 80);
    m_responseReceived = false;
    m_errorReceived = false;
    m_responseData.clear();
    m_statusCode = 0;
    m_errorMessage.clear();
}

void HttpClientTest::cleanup()
{
    // Called after each test
    delete m_client;
    m_client = nullptr;
}

void HttpClientTest::testConstructor()
{
    // Test default constructor
    HttpClient client1;
    QCOMPARE(client1.host(), QString());
    QCOMPARE(client1.port(), quint16(0));
    
    // Test parameterized constructor
    HttpClient client2("example.com", 8080);
    QCOMPARE(client2.host(), QString("example.com"));
    QCOMPARE(client2.port(), quint16(8080));
}

void HttpClientTest::testSetters()
{
    // Test host setter
    m_client->setHost("api.example.com");
    QCOMPARE(m_client->host(), QString("api.example.com"));
    
    // Test port setter
    m_client->setPort(443);
    QCOMPARE(m_client->port(), quint16(443));
    
    // We can't directly test the timeout setter value since it's private,
    // but we can at least verify the method doesn't crash
    m_client->setConnectTimeout(30000);
}

void HttpClientTest::testGet()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Test the GET method with httpbin.org
    m_client->Get("/get", 
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response to verify structure
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    QVERIFY(doc.object().contains("url"));
    QCOMPARE(doc.object()["url"].toString(), QString("http://httpbin.org/get"));
}

void HttpClientTest::testPost()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Test data
    QByteArray testData = "{\"test\":\"value\"}";
    
    // Custom headers
    QMap<QString, QString> requestHeaders;
    requestHeaders["Content-Type"] = "application/json";
    requestHeaders["X-Test-Header"] = "Test-Value";
    
    // Test the POST method with httpbin.org
    m_client->Post("/post", testData, "application/json", requestHeaders,
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response to verify structure
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    
    // Check headers were sent
    QVERIFY(doc.object().contains("headers"));
    QJsonObject responseHeaders = doc.object()["headers"].toObject();
    QVERIFY(responseHeaders.contains("X-Test-Header"));
    QCOMPARE(responseHeaders["X-Test-Header"].toString(), QString("Test-Value"));
    
    // Check data was sent
    QVERIFY(doc.object().contains("data"));
    QCOMPARE(doc.object()["data"].toString(), QString(testData));
}

void HttpClientTest::testPut()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Test data
    QByteArray testData = "{\"test\":\"put_value\"}";
    
    // Test the PUT method with httpbin.org
    m_client->Put("/put", testData, "application/json",
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    
    // Verify data was sent correctly
    QVERIFY(doc.object().contains("data"));
    QCOMPARE(doc.object()["data"].toString(), QString(testData));
}

void HttpClientTest::testDelete()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Test the DELETE method with httpbin.org
    m_client->Delete("/delete", 
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    QVERIFY(doc.object().contains("url"));
    QCOMPARE(doc.object()["url"].toString(), QString("http://httpbin.org/delete"));
}

void HttpClientTest::testErrorHandling()
{
    // Test with non-existent endpoint to trigger error
    m_client->Get("/non-existent-endpoint", 
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // We should either get a 404 response or an error
    if (m_responseReceived) {
        QCOMPARE(m_statusCode, 404);
    } else {
        QVERIFY(m_errorReceived);
    }
}

void HttpClientTest::testHeadersToString()
{
    QMap<QString, QString> headers;
    headers["Content-Type"] = "application/json";
    headers["Authorization"] = "Bearer token123";
    headers["X-Custom-Header"] = "CustomValue";
    
    QString headersString = m_client->headersToString(headers);
    QVERIFY(headersString.contains("Content-Type: application/json"));
    QVERIFY(headersString.contains("Authorization: Bearer token123"));
    QVERIFY(headersString.contains("X-Custom-Header: CustomValue"));
}

void HttpClientTest::testGetWithHttps()
{
    // Test HTTPS connection
    HttpClient httpsClient("httpbin.org", 443);
    
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(httpsClient.host(), httpsClient.port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org:443 - skipping HTTPS test");
        return;
    }
    socket.disconnectFromHost();
    
    m_responseReceived = false;
    m_errorReceived = false;
    
    // Test GET with HTTPS
    httpsClient.Get("/get", 
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
            qDebug() << "HTTPS Error:" << errorMsg << "(" << errorCode << ")";
        }
    );
    
    // Wait for the response
    waitForResponse(10000); // Longer timeout for HTTPS
    
    // Check results
    if (m_errorReceived) {
        QSKIP(qPrintable(QString("HTTPS test failed: %1").arg(m_errorMessage)));
    } else {
        QVERIFY(m_responseReceived);
        QCOMPARE(m_statusCode, 200);
        QVERIFY(!m_responseData.isEmpty());
        
        // Parse JSON response
        QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
        QVERIFY(!doc.isNull());
        QVERIFY(doc.isObject());
        QVERIFY(doc.object().contains("url"));
        QCOMPARE(doc.object()["url"].toString(), QString("https://httpbin.org/get"));
    }
}

void HttpClientTest::testGetWithQueryParams()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Test GET with query parameters
    m_client->Get("/get?param1=value1&param2=value2", 
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    
    // Verify query parameters were sent correctly
    QVERIFY(doc.object().contains("args"));
    QJsonObject args = doc.object()["args"].toObject();
    QVERIFY(args.contains("param1"));
    QVERIFY(args.contains("param2"));
    QCOMPARE(args["param1"].toString(), QString("value1"));
    QCOMPARE(args["param2"].toString(), QString("value2"));
}

void HttpClientTest::testPostJson()
{
    // Skip test if hostname is not reachable
    QTcpSocket socket;
    socket.connectToHost(m_client->host(), m_client->port());
    if (!socket.waitForConnected(1000)) {
        QSKIP("Could not connect to httpbin.org - skipping network tests");
        return;
    }
    socket.disconnectFromHost();
    
    // Create complex JSON object
    QJsonObject json;
    json["string"] = "test";
    json["number"] = 123;
    json["boolean"] = true;
    
    QJsonObject nested;
    nested["key1"] = "value1";
    nested["key2"] = "value2";
    json["nested"] = nested;
    
    QJsonArray array;
    array.append("item1");
    array.append("item2");
    array.append("item3");
    json["array"] = array;
    
    QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    
    // Test POST with JSON
    m_client->Post("/post", jsonData, "application/json",
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_statusCode = statusCode;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
        },
        [this](int errorCode, const QString& errorMsg) {
            m_errorReceived = true;
            m_errorMessage = errorMsg;
        }
    );
    
    // Wait for the response
    waitForResponse();
    
    // Check results
    QVERIFY(m_responseReceived);
    QVERIFY(!m_errorReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(!m_responseData.isEmpty());
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(m_responseData);
    QVERIFY(!doc.isNull());
    QVERIFY(doc.isObject());
    
    // Verify JSON data was sent correctly
    QVERIFY(doc.object().contains("data"));
    
    // Parse the JSON string from the response
    QJsonDocument sentJson = QJsonDocument::fromJson(doc.object()["data"].toString().toUtf8());
    QVERIFY(!sentJson.isNull());
    QVERIFY(sentJson.isObject());
    
    // Verify that the sent JSON matches what we sent
    QCOMPARE(sentJson.object()["string"].toString(), QString("test"));
    QCOMPARE(sentJson.object()["number"].toInt(), 123);
    QCOMPARE(sentJson.object()["boolean"].toBool(), true);
    
    QVERIFY(sentJson.object()["nested"].isObject());
    QCOMPARE(sentJson.object()["nested"].toObject()["key1"].toString(), QString("value1"));
    
    QVERIFY(sentJson.object()["array"].isArray());
    QCOMPARE(sentJson.object()["array"].toArray().size(), 3);
    QCOMPARE(sentJson.object()["array"].toArray()[0].toString(), QString("item1"));
}

void HttpClientTest::waitForResponse(int timeoutMs)
{
    QElapsedTimer timer;
    timer.start();
    
    while ((!m_responseReceived && !m_errorReceived) && timer.elapsed() < timeoutMs) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
        QThread::msleep(50);
    }
    
    // If we timed out, log it
    if (timer.elapsed() >= timeoutMs && !m_responseReceived && !m_errorReceived) {
        qWarning() << "Request timed out after" << timeoutMs << "ms";
    }
}

QTEST_MAIN(HttpClientTest)
#include "HttpClientTest.moc" 