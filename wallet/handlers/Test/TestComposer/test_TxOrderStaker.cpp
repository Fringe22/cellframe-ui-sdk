#include <QSignalSpy>
#include <QDebug>
#include "test_TxOrderStaker.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxOrderStaker::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxOrderStaker::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxOrderStaker::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::TAX] = "10";  // 10% tax
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxOrderStaker::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxOrderStaker::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxOrderStaker::testMissingValue()
{
    qDebug() << "\n=== Testing missing value parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when value is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when value is missing");
}

void TestTxOrderStaker::testMissingTax()
{
    qDebug() << "\n=== Testing missing tax parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TAX);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when tax is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when tax is missing");
}

void TestTxOrderStaker::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxOrderStaker::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxOrderStaker::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txOrderStaker = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txOrderStaker.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
} 

QTEST_MAIN(TestTxOrderStaker)