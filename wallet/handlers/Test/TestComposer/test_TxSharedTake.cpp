#include <QSignalSpy>
#include <QDebug>
#include "test_TxSharedTake.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxSharedTake::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxSharedTake::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxSharedTake::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef1234567890abcdef12345678";
    data[Dap::KeysParam::ADDR] = DEFAULT_ADDR_TO;
    data[Dap::KeysParam::AMOUNT] = "1000.0";
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxSharedTake::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "network");
}

void TestTxSharedTake::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "wallet address");
}

void TestTxSharedTake::testMissingTxHash()
{
    qDebug() << "\n=== Testing missing transaction hash parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TX_HASH);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "tx");
}

void TestTxSharedTake::testMissingToAddress()
{
    qDebug() << "\n=== Testing missing to address parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::ADDR);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "to_addr");
}

void TestTxSharedTake::testMissingAmount()
{
    qDebug() << "\n=== Testing missing amount parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "value");
}

void TestTxSharedTake::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "fee");
}

void TestTxSharedTake::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "sourceUrl");
}

void TestTxSharedTake::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedTake::testInvalidNetwork()
{
    qDebug() << "\n=== Testing invalid network names ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random symbols
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "@#$%^&*()";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: Special characters and spaces
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "test network!@#";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedTake::testZeroValues()
{
    qDebug() << "\n=== Testing zero and edge values for amount and fee ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    // Test zero amount
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test zero fee
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::FEE] = "0.0";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test both zero amount and fee
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        testData[Dap::KeysParam::FEE] = "0";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedTake::testInvalidTxHash()
{
    qDebug() << "\n=== Testing invalid transaction hash formats ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Empty hash
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::TX_HASH] = "";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedTake::testInvalidAddresses()
{
    qDebug() << "\n=== Testing invalid address formats ===";
    
    auto txSharedTake = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Empty wallet address
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::WALLET_ADDRESS] = "";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: Empty to address
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::ADDR] = "";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 3: Too short address
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::WALLET_ADDRESS] = "short";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        // Note: SDK might validate address format, so this test checks behavior
        qDebug() << "Short wallet address result:" << result;
        qDebug() << "Short wallet address error:" << errorMessage;
        errorMessage.clear();
    }
    
    // Test case 4: Invalid characters in address
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::ADDR] = "invalid@address#with$special%chars";
        
        QByteArray result = txSharedTake.testPreparationJson(testData, errorMessage);
        // Note: SDK might validate address format, so this test checks behavior
        qDebug() << "Invalid to address result:" << result;
        qDebug() << "Invalid to address error:" << errorMessage;
        errorMessage.clear();
    }
}

QTEST_MAIN(TestTxSharedTake)
#include "test_TxSharedTake.moc"
