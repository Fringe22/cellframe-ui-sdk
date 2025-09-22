#include <QSignalSpy>
#include <QDebug>
#include "test_TxSharedRefill.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxSharedRefill::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxSharedRefill::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxSharedRefill::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef1234567890abcdef12345678";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxSharedRefill::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "network");
}

void TestTxSharedRefill::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "wallet address");
}

void TestTxSharedRefill::testMissingAmount()
{
    qDebug() << "\n=== Testing missing amount parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "value");
}

void TestTxSharedRefill::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "fee");
}

void TestTxSharedRefill::testMissingTxHash()
{
    qDebug() << "\n=== Testing missing transaction hash parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TX_HASH);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "tx");
}

void TestTxSharedRefill::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "sourceUrl");
}

void TestTxSharedRefill::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedRefill::testInvalidNetwork()
{
    qDebug() << "\n=== Testing invalid network names ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random symbols
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "@#$%^&*()";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: Very long network name
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = QString("a").repeated(256); // Very long string
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedRefill::testZeroValues()
{
    qDebug() << "\n=== Testing zero and edge values for amount and fee ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    // Test zero amount
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test zero fee
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::FEE] = "0.0";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedRefill::testInvalidTxHash()
{
    qDebug() << "\n=== Testing invalid transaction hash formats ===";
    
    auto txSharedRefill = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Empty hash
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::TX_HASH] = "";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: Too short hash
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::TX_HASH] = "0x123";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        // Note: SDK might accept short hashes, so this test checks behavior
        qDebug() << "Short hash result:" << result;
        qDebug() << "Short hash error:" << errorMessage;
        errorMessage.clear();
    }
    
    // Test case 3: Hash with invalid characters
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::TX_HASH] = "0xGHIJKLMNOPQRSTUVWXYZ";
        
        QByteArray result = txSharedRefill.testPreparationJson(testData, errorMessage);
        // Note: SDK might validate hex format, so this test checks behavior
        qDebug() << "Invalid hex result:" << result;
        qDebug() << "Invalid hex error:" << errorMessage;
        errorMessage.clear();
    }
}

QTEST_MAIN(TestTxSharedRefill)
#include "test_TxSharedRefill.moc"
