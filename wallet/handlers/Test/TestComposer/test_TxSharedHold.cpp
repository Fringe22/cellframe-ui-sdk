#include <QSignalSpy>
#include <QDebug>
#include "test_TxSharedHold.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxSharedHold::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxSharedHold::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxSharedHold::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TOKEN_TICKER] = DEFAULT_TOKEN;
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::SIGNS_MINIMUM] = "2";
    data[Dap::KeysParam::PKEY_HASHES] = "test_hash1,test_hash2";
    data[Dap::KeysParam::TAG] = "test_tag";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxSharedHold::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "network");
}

void TestTxSharedHold::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "wallet address");
}

void TestTxSharedHold::testMissingToken()
{
    qDebug() << "\n=== Testing missing token parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TOKEN_TICKER);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "token");
}

void TestTxSharedHold::testMissingAmount()
{
    qDebug() << "\n=== Testing missing amount parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "value");
}

void TestTxSharedHold::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "fee");
}

void TestTxSharedHold::testMissingSignsMinimum()
{
    qDebug() << "\n=== Testing missing signs minimum parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::SIGNS_MINIMUM);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "signs_minimum");
}

void TestTxSharedHold::testMissingPkeyHashes()
{
    qDebug() << "\n=== Testing missing pkey hashes parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::PKEY_HASHES);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "pkey_hashes");
}

void TestTxSharedHold::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "sourceUrl");
}

void TestTxSharedHold::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 3: Just a colon
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = ":";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedHold::testInvalidNetwork()
{
    qDebug() << "\n=== Testing invalid network names ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random symbols
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "@#$%^&*()";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: Special characters and spaces
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "test network!@#";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedHold::testZeroValues()
{
    qDebug() << "\n=== Testing zero and edge values for amount and fee ===";
    
    auto txSharedHold = createTestWrapper();
    QString errorMessage;
    
    // Test zero amount
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test zero fee
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::FEE] = "0.0";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test zero signs minimum
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::SIGNS_MINIMUM] = "0";
        
        QByteArray result = txSharedHold.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

QTEST_MAIN(TestTxSharedHold)
#include "test_TxSharedHold.moc"
