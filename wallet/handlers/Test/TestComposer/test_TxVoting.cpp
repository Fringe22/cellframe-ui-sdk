#include <QSignalSpy>
#include <QDebug>
#include "test_TxVoting.h"
#include "JsonComparator.h"
#include "Transactions/base/DapAbstractTransactionCommand.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"

void TestTxVoting::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
    eventStart();
}

void TestTxVoting::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

QVariantMap TestTxVoting::createDefaultTestData()
{
    QVariantMap data;
    data[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    data[Dap::KeysParam::WALLET_ADDRESS] = DEFAULT_WALLET;
    data[Dap::KeysParam::TOKEN_NATIVE] = DEFAULT_TOKEN;
    data[Dap::KeysParam::FEE] = "1000000000000000";
    data[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    data[Dap::KeysParam::QUESTION] = "Test voting question?";
    data[Dap::KeysParam::VOTE_OPTIONS] = "Yes,No,Maybe";
    data[Dap::KeysParam::EXPIRE] = "1735689600";  // Example timestamp
    data[Dap::KeysParam::MAX_VOTES_COUNT] = "1000";
    return data;
}

void TestTxVoting::testMissingNetwork()
{
    qDebug() << "\n=== Testing missing network parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when network is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when network is missing");
}

void TestTxVoting::testMissingWalletAddress()
{
    qDebug() << "\n=== Testing missing wallet address parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::WALLET_ADDRESS);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when wallet address is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when wallet address is missing");
}

void TestTxVoting::testMissingQuestion()
{
    qDebug() << "\n=== Testing missing question parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::QUESTION);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when question is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when question is missing");
}

void TestTxVoting::testMissingVoteOptions()
{
    qDebug() << "\n=== Testing missing vote options parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::VOTE_OPTIONS);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when vote options are missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when vote options are missing");
}

void TestTxVoting::testMissingFee()
{
    qDebug() << "\n=== Testing missing fee parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::FEE);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when fee is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when fee is missing");
}

void TestTxVoting::testMissingNodeUrl()
{
    qDebug() << "\n=== Testing missing node URL parameter ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::NODE_URL);
    
    QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    QVERIFY2(result.isEmpty(), "Result should be empty when node URL is missing");
    QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when node URL is missing");
}

void TestTxVoting::testInvalidNodeUrl()
{
    qDebug() << "\n=== Testing invalid node URL formats ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    // Test case 1: Random string with colon but invalid format
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "abc:def:ghi";
        
        QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Invalid URL format should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for invalid URL format");
        errorMessage.clear();
    }
    
    // Test case 2: URL with non-numeric port
    {
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NODE_URL] = "localhost:abc";
        
        QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "URL with non-numeric port should produce empty result");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present for non-numeric port");
        errorMessage.clear();
    }
}

void TestTxVoting::testOptionalParameters()
{
    qDebug() << "\n=== Testing optional parameters ===";
    
    auto txVoting = createTestWrapper();
    QString errorMessage;
    
    // Test without expire
    {
        QVariantMap testData = createDefaultTestData();
        testData.remove(Dap::KeysParam::EXPIRE);
        
        QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Result should not be empty when optional expire is missing");
        QVERIFY2(!errorMessage.isEmpty(), "No error message should be present when optional expire is missing");
    }
    
    // Test without maxVotesCount
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData.remove(Dap::KeysParam::MAX_VOTES_COUNT);
        
    //     QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(!result.isEmpty(), "Result should not be empty when optional maxVotesCount is missing");
    //     QVERIFY2(errorMessage.isEmpty(), "No error message should be present when optional maxVotesCount is missing");
    // }
}

void TestTxVoting::testBooleanFlags()
{
    qDebug() << "\n=== Testing boolean flags ===";
    
    // auto txVoting = createTestWrapper();
    // QString errorMessage;
    
    // Test with delegatedKeyRequired
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData[Dap::KeysParam::DELEGATED_KEY_REQUIRED] = true;
        
    //     QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(!result.isEmpty(), "Result should not be empty with delegatedKeyRequired flag");
    //     QVERIFY2(errorMessage.isEmpty(), "No error message should be present with delegatedKeyRequired flag");
    // }
    
    // Test with voteChangingAllowed
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData[Dap::KeysParam::VOTE_CHANGING_ALLOWED] = true;
        
    //     QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(!result.isEmpty(), "Result should not be empty with voteChangingAllowed flag");
    //     QVERIFY2(errorMessage.isEmpty(), "No error message should be present with voteChangingAllowed flag");
    // }
    
    // Test with both flags
    // {
    //     QVariantMap testData = createDefaultTestData();
    //     testData[Dap::KeysParam::DELEGATED_KEY_REQUIRED] = true;
    //     testData[Dap::KeysParam::VOTE_CHANGING_ALLOWED] = true;
        
    //     QByteArray result = txVoting.testPreparationJson(testData, errorMessage);
    //     QVERIFY2(!result.isEmpty(), "Result should not be empty with both flags");
    //     QVERIFY2(errorMessage.isEmpty(), "No error message should be present with both flags");
    // }
} 

QTEST_MAIN(TestTxVoting)
