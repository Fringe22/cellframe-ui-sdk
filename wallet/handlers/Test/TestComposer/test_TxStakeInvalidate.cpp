#include <QSignalSpy>
#include <QDebug>
#include "test_TxStakeInvalidate.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxStakeInvalidate::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxStakeInvalidate::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxStakeInvalidate::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TX_HASH] = "0x6F6F129471590D2C91804C812B5750CD44CBDFB7238541C451E1EA2BC0193177";
    //data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef";  // Example hash
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxStakeInvalidate::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxStakeInvalidate::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxStakeInvalidate::testMissingTxHash()
{
    qDebug() << "\n=== Testing missing transaction hash parameter ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TX_HASH);
    
    QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when transaction hash is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when transaction hash is missing");
}

void TestTxStakeInvalidate::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxStakeInvalidate::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxStakeInvalidate::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txStakeInvalidate = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txStakeInvalidate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
}


QTEST_MAIN(TestTxStakeInvalidate)
