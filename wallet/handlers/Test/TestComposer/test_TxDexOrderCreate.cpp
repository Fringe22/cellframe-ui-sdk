#include <QSignalSpy>
#include <QDebug>
#include "test_TxDexOrderCreate.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxDexOrderCreate::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxDexOrderCreate::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxDexOrderCreate::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TOKEN_SELL] = "CELL";
    data[Dap::KeysParam::TOKEN_BUY] = "USDT";
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::RATE] = "1.5";
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxDexOrderCreate::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxDexOrderCreate::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxDexOrderCreate::testMissingTokenSell()
{
    qDebug() << "\n=== Testing missing token sell parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TOKEN_SELL);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when token sell is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when token sell is missing");
}

void TestTxDexOrderCreate::testMissingTokenBuy()
{
    qDebug() << "\n=== Testing missing token buy parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TOKEN_BUY);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when token buy is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when token buy is missing");
}

void TestTxDexOrderCreate::testMissingAmount()
{
    qDebug() << "\n=== Testing missing amount parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when amount is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when amount is missing");
}

void TestTxDexOrderCreate::testMissingRate()
{
    qDebug() << "\n=== Testing missing rate parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::RATE);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when rate is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when rate is missing");
}

void TestTxDexOrderCreate::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxDexOrderCreate::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxDexOrderCreate::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txDexOrderCreate = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txDexOrderCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
} 

QTEST_MAIN(TestTxDexOrderCreate)