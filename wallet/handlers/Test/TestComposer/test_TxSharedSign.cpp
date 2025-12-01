#include <QSignalSpy>
#include <QDebug>
#include "test_TxSharedSign.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxSharedSign::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxSharedSign::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxSharedSign::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_NAME] = "test_wallet";
    data[Dap::KeysParam::WALLET_PATH] = "/tmp/test_wallets";
    data[Dap::KeysParam::WALLET_PASSWORD] = "test_password";
    data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef1234567890abcdef12345678";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

QVariantMap TestTxSharedSign::createDefaultTestDataWithCert()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::CERT_NAME] = "test_certificate";
    data[Dap::KeysParam::WALLET_PATH] = "/tmp/test_certs";
    data[Dap::KeysParam::TX_HASH] = "0x1234567890abcdef1234567890abcdef12345678";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxSharedSign::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "network");
}

void TestTxSharedSign::testMissingWalletNameAndCert()
{
    qDebug() << "\n=== Testing missing both wallet name and certificate ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_NAME);
    // Don't add cert name either
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage);
}

void TestTxSharedSign::testMissingWalletPath()
{
    qDebug() << "\n=== Testing missing wallet path parameter ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_PATH);
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "wallet_path");
}

void TestTxSharedSign::testMissingTxHash()
{
    qDebug() << "\n=== Testing missing transaction hash parameter ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TX_HASH);
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "tx_in_hash");
}

void TestTxSharedSign::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    validateErrorResponse(result, errorMessage, "sourceUrl");
}

void TestTxSharedSign::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedSign::testInvalidNetwork()
{
    qDebug() << "\n=== Testing invalid network names ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random symbols
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "@#$%^&*()";
        
        QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedSign::testInvalidTxHash()
{
    qDebug() << "\n=== Testing invalid transaction hash formats ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Empty hash
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::TX_HASH] = "";
        
        QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxSharedSign::testWalletNameOnly()
{
    qDebug() << "\n=== Testing with wallet name only (no certificate) ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    // Only wallet name is provided, no cert name
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    // This should be valid - wallet name is provided
    qDebug() << "Wallet name only result:" << result;
    qDebug() << "Wallet name only error:" << errorMessage;
}

void TestTxSharedSign::testCertNameOnly()
{
    qDebug() << "\n=== Testing with certificate name only (no wallet) ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestDataWithCert();
    // Only cert name is provided, no wallet name
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    // This should be valid - cert name is provided
    qDebug() << "Cert name only result:" << result;
    qDebug() << "Cert name only error:" << errorMessage;
}

void TestTxSharedSign::testBothWalletAndCert()
{
    qDebug() << "\n=== Testing with both wallet name and certificate ===";
    
    auto txSharedSign = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_certificate";
    
    QByteArray result = txSharedSign.testPreparationJson(testData, errorMessage);
    // This should be valid - both wallet and cert are provided
    qDebug() << "Both wallet and cert result:" << result;
    qDebug() << "Both wallet and cert error:" << errorMessage;
}

QTEST_MAIN(TestTxSharedSign)
#include "test_TxSharedSign.moc"
