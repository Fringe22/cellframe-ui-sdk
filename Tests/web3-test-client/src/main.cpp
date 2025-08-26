#include <QCoreApplication>
#include <QDebug>
#include <QLoggingCategory>
#include <QCommandLineParser>
#include <QCommandLineOption>

#include "TestClient.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    // Set application information
    QCoreApplication::setApplicationName("Web3 Test Client");
    QCoreApplication::setApplicationVersion("1.0.0");
    QCoreApplication::setOrganizationName("Cellframe");
    
    // Enable debug output
    QLoggingCategory::setFilterRules("*.debug=true");
    
    // Setup command line parser
    QCommandLineParser parser;
    parser.setApplicationDescription("Test client for Cellframe Web3 API");
    parser.addHelpOption();
    parser.addVersionOption();
    
    // Add server URL option
    QCommandLineOption serverUrlOption(QStringList() << "u" << "url",
                                      "Server URL to connect to (default: http://127.0.0.1:8045)",
                                      "url");
    parser.addOption(serverUrlOption);
    
    // Add test mode option
    QCommandLineOption testModeOption(QStringList() << "t" << "test",
                                     "Test mode: 'connect', 'handshake', or 'all' (default: all)",
                                     "mode");
    parser.addOption(testModeOption);
    
    // Process command line arguments
    parser.process(app);
    
    // Print header
    qDebug() << "==========================================";
    qDebug() << "   Cellframe Web3 API Test Client";
    qDebug() << "   Version:" << QCoreApplication::applicationVersion();
    qDebug() << "==========================================";
    
    // Get options
    QString serverUrl = parser.value(serverUrlOption);
    QString testMode = parser.value(testModeOption);
    
    if (serverUrl.isEmpty()) {
        serverUrl = "http://127.0.0.1:8045";
    }
    
    if (testMode.isEmpty()) {
        testMode = "all";
    }
    
    qDebug() << "Server URL:" << serverUrl;
    qDebug() << "Test mode:" << testMode;
    qDebug() << "";
    
    // Create and start test client
    TestClient* testClient = new TestClient(&app);
    
    // Start testing
    QTimer::singleShot(100, testClient, &TestClient::startTesting);
    
    // Run the application
    int result = app.exec();
    
    qDebug() << "";
    qDebug() << "==========================================";
    qDebug() << "   Test client finished";
    qDebug() << "   Exit code:" << result;
    qDebug() << "==========================================";
    
    return result;
}

