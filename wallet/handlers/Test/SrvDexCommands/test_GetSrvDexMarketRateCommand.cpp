#include "test_GetSrvDexMarketRateCommand.h"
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

void TestGetSrvDexMarketRateCommand::initTestCase()
{
    qDebug() << "\n=== DapGetSrvDexMarketRateCommand Test Initialization ===";
    QVERIFY2(dap_common_init("srv_dex_test", NULL) == 0, "Failed to initialize common module");
    QVERIFY2(dap_events_init(1, 0) == 0, "Failed to initialize events module");
    dap_client_http_set_params(20000, 60000, 8192);
    dap_events_start();
    m_testCommand = nullptr;
}

void TestGetSrvDexMarketRateCommand::cleanupTestCase()
{
    qDebug() << "\n=== DapGetSrvDexMarketRateCommand Test Cleanup ===";
    if (m_testCommand)
    {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    dap_common_deinit();
}

void TestGetSrvDexMarketRateCommand::testBasicMarketRate()
{
    qDebug() << "\n=== Testing Basic Market Rate Retrieval ===";
    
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
    
    // Validate market_rate structure
    QJsonValue resultValue = response["result"];
    if (resultValue.isArray() && !resultValue.toArray().isEmpty())
    {
        QJsonObject firstResult = resultValue.toArray().first().toObject();
        if (firstResult.contains("rate"))
        {
            qDebug() << "Market rate:" << firstResult["rate"].toDouble();
        }
    }
    
    delete command;
}

void TestGetSrvDexMarketRateCommand::testMarketRateWithTimeRange()
{
    qDebug() << "\n=== Testing Market Rate With Time Range ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::FROM] = "2024-01-01";
    testData[Dap::KeysParam::TO] = "2024-12-31";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "MarketRate with time range:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexMarketRateCommand::testMarketRateWithBucket()
{
    qDebug() << "\n=== Testing Market Rate With Bucket ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::BUCKET] = "3600"; // 1 hour
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "MarketRate with bucket:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexMarketRateCommand::testWeb3Response()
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

void TestGetSrvDexMarketRateCommand::testMissingPair()
{
    qDebug() << "\n=== Testing Missing Pair Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing pair response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexMarketRateCommand::testValidParameters()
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

QVariantMap TestGetSrvDexMarketRateCommand::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = "raiden";
    data[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    data[Dap::KeysParam::PAIR] = "CELL/tCELL";
    return data;
}

QVariantMap TestGetSrvDexMarketRateCommand::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getSrvDexMarketRate";
    return data;
}

DapGetSrvDexMarketRateCommand* TestGetSrvDexMarketRateCommand::createTestCommand(const QString &serviceName)
{
    return new DapGetSrvDexMarketRateCommand(serviceName.toStdString());
}

QTEST_MAIN(TestGetSrvDexMarketRateCommand)












