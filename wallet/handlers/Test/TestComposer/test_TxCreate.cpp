#include <QSignalSpy>
#include <QDebug>
#include "test_TxCreate.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxCreate::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxCreate::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxCreate::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::ADDR_TO] = DEFAULT_ADDR_TO;
    data[Dap::KeysParam::AMOUNT] = "0.01";
    data[Dap::KeysParam::TOKEN_TICKER] = DEFAULT_TOKEN;
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return data;
}

void TestTxCreate::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxCreate::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxCreate::testMissingDestinationAddress()
{
    qDebug() << "\n=== Testing missing destination address parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::ADDR_TO);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    // For missing destination: SDK returns JSON with "destination address is invalid"
    validateJsonErrorResponse(result, errorMessage, "destination address");
}

void TestTxCreate::testMissingAmount()
{
    qDebug() << "\n=== Testing missing amount parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::AMOUNT);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    // For missing amount: SDK returns JSON with "requires parameter '-value' to be valid uint256"
    validateJsonErrorResponse(result, errorMessage, "value");
}

void TestTxCreate::testMissingToken()
{
    qDebug() << "\n=== Testing missing token parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::TOKEN_TICKER);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when token is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when token is missing");
}

void TestTxCreate::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxCreate::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxCreate::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: URL without port (no colon)
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData[Dap::KeysParam::NODE_URL] = "localhost";
        
    //     QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(result.isEmpty(), "URL without port should produce empty result");
    //     QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for URL without port");
    //     errorMessage.clear();
    // }
    
    // Test case 2: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 3: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
    
    // Test case 4: URL with multiple colons but no valid port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "http://localhost:8080:extra";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with invalid format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 5: Just a colon
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = ":";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Single colon should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for single colon");
        errorMessage.clear();
    }
}

void TestTxCreate::testInvalidNetwork()
{
    qDebug() << "\n=== Testing invalid network names ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random symbols
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "@#$%^&*()";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid network name (random symbols) should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid network name");
        errorMessage.clear();
    }
    
    // Test case 2: Special characters and spaces
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "test network!@#";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid network name (with spaces and special chars) should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid network name");
        errorMessage.clear();
    }
    
    // Test case 3: Very long network name
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = QString("a").repeated(256); // Very long string
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Too long network name should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for too long network name");
        errorMessage.clear();
    }
}

void TestTxCreate::testZeroValues()
{
    qDebug() << "\n=== Testing zero and edge values for amount and fee ===";
    
    auto txCreate = createTestWrapper();
    QString errorMessage;
    
    // Test cases for amount
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        validateJsonErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0.0";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        validateJsonErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "1";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(!result.isEmpty(), "Amount of 1 should be valid");
        QVERIFY2(errorMessage.isEmpty(), "No error message should be present for valid amount");
        errorMessage.clear();
    }
    
    // Test cases for fee
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData[Dap::KeysParam::FEE] = "0";
        
    //     QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(result.isEmpty(), "Zero fee should produce empty result");
    //     QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for zero fee");
    //     errorMessage.clear();
    // }
    
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::FEE] = "0.0";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        validateJsonErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
    
    // Test both zero amount and fee
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        testData[Dap::KeysParam::FEE] = "0";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        validateJsonErrorResponse(result, errorMessage);
        errorMessage.clear();
    }
}

void TestTxCreate::testLockBeforeParameter()
{
    qDebug() << "\n=== Testing lock_before parameter ===";

    auto txCreate = createTestWrapper();
    QString errorMessage;

    // Test with valid lock_before parameter (RFC822 format)
    {
        QVariantMap testData = createDefaultTestData();
        testData["lock_before"] = "Fri, 31 Dec 2025 23:59:59 +0000";  // RFC822 format

        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(!result.isEmpty(), "Result should not be empty when lock_before is provided");
        QVERIFY2(errorMessage.isEmpty(), "Error message should be empty when lock_before is valid");

        // Check that the JSON contains lock_before parameter
        QJsonDocument doc = QJsonDocument::fromJson(result);
        QVERIFY2(doc.isObject(), "Result should be valid JSON object");

        QJsonObject obj = doc.object();
        QVERIFY2(obj.contains("command"), "JSON should contain command field");

        QString command = obj.value("command").toString();
        QVERIFY2(command.contains("-lock_before"), "Command should contain -lock_before parameter");
        QVERIFY2(command.contains("Fri, 31 Dec 2025 23:59:59 +0000"), "Command should contain the lock_before timestamp");
    }

    // Test without lock_before parameter (should work as before)
    {
        QVariantMap testData = createDefaultTestData();
        // Don't add lock_before

        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(!result.isEmpty(), "Result should not be empty without lock_before");
        QVERIFY2(errorMessage.isEmpty(), "Error message should be empty without lock_before");

        QJsonDocument doc = QJsonDocument::fromJson(result);
        QJsonObject obj = doc.object();
        QString command = obj.value("command").toString();
        QVERIFY2(!command.contains("-lock_before"), "Command should not contain -lock_before when not provided");
    }

    // Test with empty lock_before (should be ignored)
    {
        QVariantMap testData = createDefaultTestData();
        testData["lock_before"] = "";  // Empty string

        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(!result.isEmpty(), "Result should not be empty with empty lock_before");
        QVERIFY2(errorMessage.isEmpty(), "Error message should be empty with empty lock_before");

        QJsonDocument doc = QJsonDocument::fromJson(result);
        QJsonObject obj = doc.object();
        QString command = obj.value("command").toString();
        QVERIFY2(!command.contains("-lock_before"), "Command should not contain -lock_before when empty");
    }
}

QTEST_MAIN(TestTxCreate)
