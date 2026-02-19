#include "test_GetSrvDexPairsCommand.h"
#include <QSignalSpy>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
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

void TestGetSrvDexPairsCommand::initTestCase()
{
    qDebug() << "\n=== DapGetSrvDexPairsCommand Test Initialization ===";
    qDebug() << "Initializing SrvDex pairs command tests...";
    
    // Initialize DAP SDK components
    QVERIFY2(dap_common_init("srv_dex_test", NULL) == 0,
             "Failed to initialize common module");
    QVERIFY2(dap_events_init(1, 0) == 0,
             "Failed to initialize events module");
    dap_client_http_set_params(20000, 60000, 8192);
    dap_events_start();
    
    m_testCommand = nullptr;
    
    qDebug() << "Test initialization completed";
}

void TestGetSrvDexPairsCommand::cleanupTestCase()
{
    qDebug() << "\n=== DapGetSrvDexPairsCommand Test Cleanup ===";
    
    if (m_testCommand)
    {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    
    // Release DAP SDK resources
    dap_common_deinit();
    
    qDebug() << "Test cleanup completed";
}

void TestGetSrvDexPairsCommand::testBasicPairsList()
{
    qDebug() << "\n=== Testing Basic Pairs List Retrieval ===";

    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");

    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");

    QJsonObject response = doc.object();
    qDebug() << "Response:" << doc.toJson(QJsonDocument::Compact);
    
    // MUST have result key
    QVERIFY2(response.contains("result"), "Response MUST contain 'result' key");
    
    QJsonObject resultObj = response["result"].toObject();
    
    // Result should contain network key with pairs data
    QString network = testData[Dap::KeysParam::NETWORK_NAME].toString();
    QVERIFY2(resultObj.contains(network), 
             QString("Result should contain data for network '%1'").arg(network).toLocal8Bit());
    
    QJsonObject networkData = resultObj[network].toObject();
    
    // Validate pairs structure
    QVERIFY2(networkData.contains("pairs"), "Network data MUST contain 'pairs' key");
    QVERIFY2(networkData["pairs"].isArray(), "'pairs' MUST be an array");
    QVERIFY2(networkData.contains("count"), "Network data MUST contain 'count' key");
    
    int count = networkData["count"].toInt();
    int pairsSize = networkData["pairs"].toArray().size();
    qDebug() << "Pairs count:" << pairsSize << "Server reported:" << count;
    
    QVERIFY2(pairsSize == count, "Pairs array size must match count");
    
    // Validate pair structure if pairs exist
    if (pairsSize > 0)
    {
        QJsonObject firstPair = networkData["pairs"].toArray().first().toObject();
        QVERIFY2(firstPair.contains("base_token"), "Pair must have 'base_token'");
        QVERIFY2(firstPair.contains("quote_token"), "Pair must have 'quote_token'");
        qDebug() << "First pair:" << firstPair["base_token"].toString() 
                 << "/" << firstPair["quote_token"].toString();
    }
    
    delete command;
}

void TestGetSrvDexPairsCommand::testEmptyParametersHandling()
{
    qDebug() << "\n=== Testing Empty Parameters Handling ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap emptyData;
    DapJsonObject jsonParams = Dap::toJsonObject(emptyData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");

    // With empty params, should have error or empty result
    QJsonObject response = doc.object();
    qDebug() << "Empty params response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexPairsCommand::testWeb3Response()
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

    // Parse JSON response
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    qDebug() << "Web3 response:" << doc.toJson(QJsonDocument::Compact);
    
    // Web3 response should have result
    QVERIFY2(response.contains("result"), "Web3 response MUST contain 'result' key");
    
    delete command;
}

void TestGetSrvDexPairsCommand::testMissingNetwork()
{
    qDebug() << "\n=== Testing Missing Network Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    // Missing NETWORK_NAME
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing network response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexPairsCommand::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing Missing Node URL Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    // Missing NODE_URL
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    // Should have error about missing node URL
    QJsonObject response = doc.object();
    qDebug() << "Missing nodeUrl response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexPairsCommand::testValidParameters()
{
    qDebug() << "\n=== Testing Valid Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    
    // Verify all required parameters are present
    QVERIFY2(testData.contains(Dap::KeysParam::NETWORK_NAME), "Should contain network name");
    QVERIFY2(testData.contains(Dap::KeysParam::NODE_URL), "Should contain node URL");

    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Valid params MUST return 'result'");
    
    delete command;
}

void TestGetSrvDexPairsCommand::testInvalidNetworkName()
{
    qDebug() << "\n=== Testing Invalid Network Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::NETWORK_NAME] = "InvalidNetworkName123";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");

    qDebug() << "Invalid network response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

// Helper method implementations
QVariantMap TestGetSrvDexPairsCommand::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = "raiden";
    data[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    return data;
}

QVariantMap TestGetSrvDexPairsCommand::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getSrvDexPairs";
    return data;
}

DapGetSrvDexPairsCommand* TestGetSrvDexPairsCommand::createTestCommand(const QString &serviceName)
{
    return new DapGetSrvDexPairsCommand(serviceName.toStdString());
}

void TestGetSrvDexPairsCommand::validateSuccessResponse(const QJsonObject &response)
{
    qDebug() << "Validating success response...";
    
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    qDebug() << "Success response validation passed";
}

void TestGetSrvDexPairsCommand::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
{
    qDebug() << "Validating error response...";
    
    if (response.contains("error") && !expectedError.isEmpty())
    {
        QString errorMessage = response["error"].toObject()["errorMessage"].toString();
        QVERIFY2(errorMessage.contains(expectedError, Qt::CaseInsensitive), 
                 QString("Error message should contain '%1'").arg(expectedError).toLocal8Bit());
    }
    
    qDebug() << "Error response validation passed";
}

void TestGetSrvDexPairsCommand::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
    
    qDebug() << "Web3 response validation passed";
}

QTEST_MAIN(TestGetSrvDexPairsCommand)












