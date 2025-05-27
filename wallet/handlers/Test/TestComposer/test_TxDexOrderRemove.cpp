#include <QSignalSpy>
#include <QDebug>
#include "test_TxDexOrderRemove.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxDexOrderRemove::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxDexOrderRemove::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxDexOrderRemove::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef"; // Example order hash
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxDexOrderRemove::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxDexOrderRemove::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxDexOrderRemove::testMissingTxHash()
{
    qDebug() << "\n=== Testing missing transaction hash parameter ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TX_HASH);
    
    QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when transaction hash is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when transaction hash is missing");
}

void TestTxDexOrderRemove::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxDexOrderRemove::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxDexOrderRemove::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txDexOrderRemove = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txDexOrderRemove.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
} 
QTEST_MAIN(TestTxDexOrderRemove)