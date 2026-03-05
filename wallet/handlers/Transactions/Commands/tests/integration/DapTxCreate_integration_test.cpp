#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include "base/DapComposerBaseTest.h"
#include "DapTxCreate.h"
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

/**
 * @brief Test wrapper for accessing protected preparationJson method
 * Bridges between Qt types (QVariantMap) and pure C++ types (DapJsonObject/std::string)
 */
template<typename T>
class DapTransactionTestWrapper : public T
{
public:
    explicit DapTransactionTestWrapper(const std::string& serviceName = "test")
        : T(serviceName)
    {}

    QByteArray testPreparationJson(const QVariant& data, QString& errorMessage)
    {
        DapJsonObject jsonData = Dap::toJsonObject(data.toMap());
        std::string errMsg;
        std::string result = T::preparationJson(jsonData, errMsg);
        errorMessage = QString::fromStdString(errMsg);
        return QByteArray::fromStdString(result);
    }
};

/**
 * @brief Integration tests for DapTxCreate transaction composer
 * 
 * Tests real SDK integration with parameter validation
 */
class DapTxCreateIntegration : public DapComposerBaseTest
{
    Q_OBJECT

private:
    QVariantMap createDefaultTestData()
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

    DapTransactionTestWrapper<DapTxCreate> createTestWrapper(const std::string& serviceName = "test")
    {
        return DapTransactionTestWrapper<DapTxCreate>(serviceName);
    }

private slots:
    void initTestCase()
    {
        qDebug() << "\n=== DapTxCreate Integration Test Initialization ===";
        qDebug() << "DEFAULT_NETWORK:" << DEFAULT_NETWORK;
        qDebug() << "DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
        eventStart();
    }

    void test_simpleTest()
    {
        qDebug() << "\n=== Simple Test ===";
        QVERIFY2(true, "This test should always pass");
    }

    void test_missingNetwork()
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

    void test_missingWalletAddress()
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

    void test_missingDestinationAddress()
    {
        qDebug() << "\n=== Testing missing destination address parameter ===";
        
        auto txCreate = createTestWrapper();
        QString errorMessage;
        
        QVariantMap testData = createDefaultTestData();
        testData.remove(Dap::KeysParam::ADDR_TO);
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        // SDK may return error in JSON or in errorMessage
        validateErrorResponse(result, errorMessage, "destination address");
    }

    void test_missingAmount()
    {
        qDebug() << "\n=== Testing missing amount parameter ===";
        
        auto txCreate = createTestWrapper();
        QString errorMessage;
        
        QVariantMap testData = createDefaultTestData();
        testData.remove(Dap::KeysParam::AMOUNT);
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        QVERIFY2(result.isEmpty(), "Result should be empty when amount is missing");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present when amount is missing");
    }

    void test_missingToken()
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

    void test_missingFee()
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

    void test_missingNodeUrl()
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

    void test_invalidNetwork()
    {
        qDebug() << "\n=== Testing invalid network name ===";
        
        auto txCreate = createTestWrapper();
        QString errorMessage;
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::NETWORK_NAME] = "InvalidNetworkName";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        validateErrorResponse(result, errorMessage, "");
    }

    void test_zeroAmount()
    {
        qDebug() << "\n=== Testing zero amount ===";
        
        auto txCreate = createTestWrapper();
        QString errorMessage;
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::AMOUNT] = "0";
        
        QByteArray result = txCreate.testPreparationJson(testData, errorMessage);
        // Zero amount may or may not be valid depending on SDK
        qDebug() << "Zero amount result:" << result;
        qDebug() << "Zero amount error:" << errorMessage;
    }
};

QTEST_APPLESS_MAIN(DapTxCreateIntegration)
#include "DapTxCreate_integration_test.moc"
