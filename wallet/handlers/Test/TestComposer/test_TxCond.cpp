#include <QSignalSpy>
#include <QDebug>
#include "test_TxCond.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"


void TestTxCond::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
}

void TestTxCond::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxCond::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TOKEN_TICKER] = "CELL";
    data[Dap::KeysParam::CERT_NAME] = "test_certificate";
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::UNIT] = "test_unit";
    data[Dap::KeysParam::SRV_UID] = "test_service";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxCond::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxCond::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxCond::testMissingTokenTicker()
{
    qDebug() << "\n=== Testing missing token ticker parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TOKEN_TICKER);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when token ticker is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when token ticker is missing");
}

void TestTxCond::testMissingCertificate()
{
    qDebug() << "\n=== Testing missing certificate parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when certificate is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when certificate is missing");
}

void TestTxCond::testMissingValue()
{
    qDebug() << "\n=== Testing missing value parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when value is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when value is missing");
}

void TestTxCond::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxCond::testMissingUnit()
{
    qDebug() << "\n=== Testing missing unit parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::UNIT);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when unit is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when unit is missing");
}

void TestTxCond::testMissingSrvUid()
{
    qDebug() << "\n=== Testing missing service UID parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::SRV_UID);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when service UID is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when service UID is missing");
}

void TestTxCond::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txCond.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxCond::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txCond = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txCond.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txCond.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
} 
QTEST_MAIN(TestTxCond)