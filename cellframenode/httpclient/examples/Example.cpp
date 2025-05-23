#include <QCoreApplication>
#include <QDebug>
#include <QEventLoop>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QThread>
#include "HttpClient.h"

// Class for testing HttpClient
class HttpClientTest : public QObject {
    Q_OBJECT
public:
    HttpClientTest() {
        // We don't initialize DAP SDK in the test example
        qDebug() << "HttpClientTest created";
    }
    
    ~HttpClientTest() {
        qDebug() << "HttpClientTest destroyed";
    }
    
    void runTest() {
        qDebug() << "\n===== HttpClient Test =====";
        qDebug() << "Creating HttpClient instance...";
        
        // Use local echo server for testing
        HttpClient client("localhost", 8080);
        
        QByteArray testData = "{\"test\":\"Hello World\",\"value\":42}";
        QMap<QString, QString> headers;
        headers["Content-Type"] = "application/json";
        headers["User-Agent"] = "HttpClient/Test";
        
        qDebug() << "Setting up data and headers...";
        qDebug() << "Test data:" << testData;
        
        // Output a message that no real request will be sent
        qDebug() << "\nNOTE: This is just a demonstration of the API usage.";
        qDebug() << "      No actual HTTP request will be made since we don't have a running server.";
        qDebug() << "      For real testing, use the mock tests in HttpClientMockTest.cpp";
        
        // Emulating HttpClient usage
        qDebug() << "\nHTTP Client API usage example:";
        qDebug() << "- GET request:  client.Get(\"/api/data\", headers, successCb, errorCb);";
        qDebug() << "- POST request: client.Post(\"/api/data\", jsonData, \"application/json\", headers, successCb, errorCb);";
        qDebug() << "- PUT request:  client.Put(\"/api/data/1\", jsonData, \"application/json\", headers, successCb, errorCb);";
        qDebug() << "- DELETE req:   client.Delete(\"/api/data/1\", headers, successCb, errorCb);";
        
        qDebug() << "\nCallback handling:";
        qDebug() << "- Success: [](const void* data, size_t size, int statusCode) { /* process response */ }";
        qDebug() << "- Error:   [](int errorCode, const QString& errorMsg) { /* handle error */ }";
        
        // Information about how to test the library
        qDebug() << "\nTo test the library for real:";
        qDebug() << "1. Run the mock tests: build with -DBUILD_HTTPCLIENT_TESTS=ON and run ./httpclient_mock_tests";
        qDebug() << "2. Integration tests: if DAP SDK properly initialized, run ./httpclient_tests";
        
        emit testCompleted();
    }
    
signals:
    void testCompleted();
};

// We need this macro because of Q_OBJECT in HttpClientTest
#include "Example.moc"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    // Create test object
    HttpClientTest tester;
    
    // Connect test completion signal to application quit
    QObject::connect(&tester, &HttpClientTest::testCompleted, &app, &QCoreApplication::quit);
    
    // Run test with small delay
    QTimer::singleShot(100, &tester, &HttpClientTest::runTest);
    
    return app.exec();
} 