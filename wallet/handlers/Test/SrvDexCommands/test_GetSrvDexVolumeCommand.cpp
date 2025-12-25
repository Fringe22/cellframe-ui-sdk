#include "test_GetSrvDexVolumeCommand.h"
#include <QDebug>
#include <QEventLoop>
#include <QTimer>
#include "Helpers/CommandKeys.h"

extern "C" {
#include "dap_common.h"
#include "dap_events.h"
#include "dap_client_http.h"
}

void TestGetSrvDexVolumeCommand::initTestCase()
{
    qDebug() << "\n=== DapGetSrvDexVolumeCommand Test Initialization ===";
    QVERIFY2(dap_common_init("srv_dex_test", NULL) == 0, "Failed to initialize common module");
    QVERIFY2(dap_events_init(1, 0) == 0, "Failed to initialize events module");
    dap_client_http_set_params(20000, 60000, 8192);
    dap_events_start();
    m_testCommand = nullptr;
}

void TestGetSrvDexVolumeCommand::cleanupTestCase()
{
    qDebug() << "\n=== DapGetSrvDexVolumeCommand Test Cleanup ===";
    if (m_testCommand)
    {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    dap_common_deinit();
}

void TestGetSrvDexVolumeCommand::testBasicVolume()
{
    qDebug() << "\n=== Testing Basic Volume Retrieval ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    QVariant result = command->respondToClient(testData);
    
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    qDebug() << "Response:" << doc.toJson(QJsonDocument::Compact);
    
    QVERIFY2(response.contains("result"), "Response MUST contain 'result' key");
    
    // Validate volume structure
    QJsonValue resultValue = response["result"];
    if (resultValue.isArray() && !resultValue.toArray().isEmpty())
    {
        QJsonObject firstResult = resultValue.toArray().first().toObject();
        if (firstResult.contains("volume"))
        {
            qDebug() << "Volume value:" << firstResult["volume"].toString();
        }
    }
    
    delete command;
}

void TestGetSrvDexVolumeCommand::testVolumeWithTimeRange()
{
    qDebug() << "\n=== Testing Volume With Time Range ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::FROM] = "2024-01-01";
    testData[Dap::KeysParam::TO] = "2024-12-31";
    
    QVariant result = command->respondToClient(testData);
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Volume with time range:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexVolumeCommand::testVolumeWithBucket()
{
    qDebug() << "\n=== Testing Volume With Bucket ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::BUCKET] = "86400"; // 1 day
    
    QVariant result = command->respondToClient(testData);
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Volume with bucket:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexVolumeCommand::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    QVariant result = command->respondToClient(testData);
    
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Web3 response MUST contain 'result'");
    qDebug() << "Web3 response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexVolumeCommand::testMissingPair()
{
    qDebug() << "\n=== Testing Missing Pair Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    
    QVariant result = command->respondToClient(testData);
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing pair response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexVolumeCommand::testValidParameters()
{
    qDebug() << "\n=== Testing Valid Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    
    QVERIFY2(testData.contains(Dap::KeysParam::NETWORK_NAME), "Should contain network name");
    QVERIFY2(testData.contains(Dap::KeysParam::NODE_URL), "Should contain node URL");
    QVERIFY2(testData.contains(Dap::KeysParam::PAIR), "Should contain pair");
    
    QVariant result = command->respondToClient(testData);
    QVERIFY2(!result.toString().isEmpty(), "Result should not be empty");
    
    QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Valid params MUST return 'result'");
    qDebug() << "Valid params response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

QVariantMap TestGetSrvDexVolumeCommand::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = "raiden";
    data[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    data[Dap::KeysParam::PAIR] = "CELL/tCELL";
    return data;
}

QVariantMap TestGetSrvDexVolumeCommand::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getSrvDexVolume";
    return data;
}

DapGetSrvDexVolumeCommand* TestGetSrvDexVolumeCommand::createTestCommand(const QString &serviceName)
{
    return new DapGetSrvDexVolumeCommand(serviceName);
}

QTEST_MAIN(TestGetSrvDexVolumeCommand)












