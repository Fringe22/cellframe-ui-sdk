#include "test_GetSrvDexOrderBookCommand.h"
#include <QDebug>
#include <QJsonArray>
#include <QEventLoop>
#include <QTimer>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

extern "C" {
#include "dap_common.h"
#include "dap_events.h"
#include "dap_client_http.h"
}

void TestGetSrvDexOrderBookCommand::initTestCase()
{
    qDebug() << "\n=== DapGetSrvDexOrderBookCommand Test Initialization ===";
    QVERIFY2(dap_common_init("srv_dex_test", NULL) == 0, "Failed to initialize common module");
    QVERIFY2(dap_events_init(1, 0) == 0, "Failed to initialize events module");
    dap_client_http_set_params(20000, 60000, 8192);
    dap_events_start();
    m_testCommand = nullptr;
}

void TestGetSrvDexOrderBookCommand::cleanupTestCase()
{
    qDebug() << "\n=== DapGetSrvDexOrderBookCommand Test Cleanup ===";
    if (m_testCommand)
    {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    dap_common_deinit();
}

void TestGetSrvDexOrderBookCommand::testBasicOrderBook()
{
    qDebug() << "\n=== Testing Basic Order Book Retrieval ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    qDebug() << "Response:" << doc.toJson(QJsonDocument::Compact);
    
    QVERIFY2(response.contains("result"), "Response MUST contain 'result' key");
    
    // Validate orderbook structure
    QJsonValue resultValue = response["result"];
    if (resultValue.isArray() && !resultValue.toArray().isEmpty())
    {
        QJsonObject firstResult = resultValue.toArray().first().toObject();
        if (firstResult.contains("bids") || firstResult.contains("asks"))
        {
            qDebug() << "OrderBook has bids/asks structure";
            if (firstResult.contains("bids"))
            {
                QVERIFY2(firstResult["bids"].isArray(), "'bids' must be an array");
            }
            if (firstResult.contains("asks"))
            {
                QVERIFY2(firstResult["asks"].isArray(), "'asks' must be an array");
            }
        }
    }
    
    delete command;
}

void TestGetSrvDexOrderBookCommand::testOrderBookWithDepth()
{
    qDebug() << "\n=== Testing Order Book With Custom Depth ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::DEPTH] = 20;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "OrderBook with depth 20:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrderBookCommand::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Web3 response MUST contain 'result'");
    qDebug() << "Web3 response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrderBookCommand::testMissingPair()
{
    qDebug() << "\n=== Testing Missing Pair Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    // Missing PAIR
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing pair response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrderBookCommand::testValidParameters()
{
    qDebug() << "\n=== Testing Valid Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    
    QVERIFY2(testData.contains(Dap::KeysParam::NETWORK_NAME), "Should contain network name");
    QVERIFY2(testData.contains(Dap::KeysParam::NODE_URL), "Should contain node URL");
    QVERIFY2(testData.contains(Dap::KeysParam::PAIR), "Should contain pair");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Valid params MUST return 'result'");
    qDebug() << "Valid params response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

QVariantMap TestGetSrvDexOrderBookCommand::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = "raiden";
    data[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    data[Dap::KeysParam::PAIR] = "CELL/tCELL";
    data[Dap::KeysParam::DEPTH] = 10;
    return data;
}

QVariantMap TestGetSrvDexOrderBookCommand::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getSrvDexOrderBook";
    return data;
}

DapGetSrvDexOrderBookCommand* TestGetSrvDexOrderBookCommand::createTestCommand(const QString &serviceName)
{
    return new DapGetSrvDexOrderBookCommand(serviceName.toStdString());
}

QTEST_MAIN(TestGetSrvDexOrderBookCommand)












