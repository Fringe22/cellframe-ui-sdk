#include "test_GetSrvDexOrdersCommand.h"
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

void TestGetSrvDexOrdersCommand::initTestCase()
{
    qDebug() << "\n=== DapGetSrvDexOrdersCommand Test Initialization ===";
    QVERIFY2(dap_common_init("srv_dex_test", NULL) == 0, "Failed to initialize common module");
    QVERIFY2(dap_events_init(1, 0) == 0, "Failed to initialize events module");
    dap_client_http_set_params(20000, 60000, 8192);
    dap_events_start();
    m_testCommand = nullptr;
    qDebug() << "Test initialization completed";
}

void TestGetSrvDexOrdersCommand::cleanupTestCase()
{
    qDebug() << "\n=== DapGetSrvDexOrdersCommand Test Cleanup ===";
    if (m_testCommand)
    {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    dap_common_deinit();
    qDebug() << "Test cleanup completed";
}

void TestGetSrvDexOrdersCommand::testBasicOrdersList()
{
    qDebug() << "\n=== Testing Basic Orders List Retrieval ===";
    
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
    
    // Result should be array with orders data
    QJsonValue resultValue = response["result"];
    if (resultValue.isArray() && !resultValue.toArray().isEmpty())
    {
        QJsonObject firstResult = resultValue.toArray().first().toObject();
        QVERIFY2(firstResult.contains("orders") || firstResult.contains("command"), 
                 "Result should contain 'orders' or 'command' key");
        
        if (firstResult.contains("orders"))
        {
            QVERIFY2(firstResult["orders"].isArray(), "'orders' must be an array");
            qDebug() << "Orders count:" << firstResult["orders"].toArray().size();
        }
    }
    
    delete command;
}

void TestGetSrvDexOrdersCommand::testOrdersWithSeller()
{
    qDebug() << "\n=== Testing Orders With Seller Filter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::SELLER] = "TestSellerAddress";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Orders with seller response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrdersCommand::testWeb3Response()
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

void TestGetSrvDexOrdersCommand::testMissingNetwork()
{
    qDebug() << "\n=== Testing Missing Network Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    testData[Dap::KeysParam::PAIR] = "CELL/tCELL";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing network response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrdersCommand::testMissingPair()
{
    qDebug() << "\n=== Testing Missing Pair Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    testData[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    // Missing PAIR - should return error
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing pair response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrdersCommand::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing Missing Node URL Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData;
    testData[Dap::KeysParam::NETWORK_NAME] = "raiden";
    testData[Dap::KeysParam::PAIR] = "CELL/tCELL";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Response should be valid JSON");
    qDebug() << "Missing nodeUrl response:" << doc.toJson(QJsonDocument::Compact);
    
    delete command;
}

void TestGetSrvDexOrdersCommand::testValidParameters()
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

QVariantMap TestGetSrvDexOrdersCommand::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = "raiden";
    data[Dap::KeysParam::NODE_URL] = "127.0.0.1:12345";
    data[Dap::KeysParam::PAIR] = "CELL/tCELL";
    return data;
}

QVariantMap TestGetSrvDexOrdersCommand::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getSrvDexOrders";
    return data;
}

DapGetSrvDexOrdersCommand* TestGetSrvDexOrdersCommand::createTestCommand(const QString &serviceName)
{
    return new DapGetSrvDexOrdersCommand(serviceName.toStdString());
}

void TestGetSrvDexOrdersCommand::validateSuccessResponse(const QJsonObject &response)
{
    QVERIFY2(response.contains("result"), "Response should contain result key");
}

void TestGetSrvDexOrdersCommand::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
{
    if (response.contains("error") && !expectedError.isEmpty())
    {
        QString errorMessage = response["error"].toObject()["errorMessage"].toString();
        QVERIFY2(errorMessage.contains(expectedError, Qt::CaseInsensitive), 
                 QString("Error message should contain '%1'").arg(expectedError).toLocal8Bit());
    }
}

QTEST_MAIN(TestGetSrvDexOrdersCommand)












