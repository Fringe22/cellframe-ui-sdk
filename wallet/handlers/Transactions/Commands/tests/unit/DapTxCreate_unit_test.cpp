#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxCreate transaction composer
 * 
 * Tests cover:
 * - Parameter validation
 * - Required fields checking
 * - Error handling for missing/invalid parameters
 */
class DapTxCreateUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["addressTo"] = "Rj7J7MjNgdr8DX5EB4cG1mouvXqqHDfa4kzXw9TwmBSwwNKRnG11w9Pqgye2XVwwaWcdcVWpoGLMMAZXNqi7HTfQDVmp3CjVTqETZie7";
        params["amount"] = "1.5";
        params["tokenTicker"] = "CELL";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== Required Parameters Tests ====================

    void test_hasRequiredParam_network()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "network"));
    }

    void test_hasRequiredParam_walletAddress()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "walletAddress"));
    }

    void test_hasRequiredParam_addressTo()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "addressTo"));
    }

    void test_hasRequiredParam_amount()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    void test_hasRequiredParam_tokenTicker()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "tokenTicker"));
    }

    void test_hasRequiredParam_missing()
    {
        QVariantMap params;
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "network"));
    }

    void test_hasRequiredParam_empty()
    {
        QVariantMap params;
        params["network"] = "";
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "network"));
    }

    // ==================== Network Validation Tests ====================

    void test_isValidNetwork_Backbone()
    {
        QVERIFY(MockTransactionCommand::isValidNetwork("Backbone"));
    }

    void test_isValidNetwork_KelVPN()
    {
        QVERIFY(MockTransactionCommand::isValidNetwork("KelVPN"));
    }

    void test_isValidNetwork_riemann()
    {
        QVERIFY(MockTransactionCommand::isValidNetwork("riemann"));
    }

    void test_isValidNetwork_invalid()
    {
        QVERIFY(!MockTransactionCommand::isValidNetwork("InvalidNetwork"));
    }

    void test_isValidNetwork_empty()
    {
        QVERIFY(!MockTransactionCommand::isValidNetwork(""));
    }

    // ==================== Wallet Address Validation Tests ====================

    void test_isValidWalletAddress_valid()
    {
        QString addr = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        QVERIFY(MockTransactionCommand::isValidWalletAddress(addr));
    }

    void test_isValidWalletAddress_tooShort()
    {
        QVERIFY(!MockTransactionCommand::isValidWalletAddress("Rj7J7MiX"));
    }

    void test_isValidWalletAddress_empty()
    {
        QVERIFY(!MockTransactionCommand::isValidWalletAddress(""));
    }

    // ==================== Amount Validation Tests ====================

    void test_isValidAmount_integer()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("100"));
    }

    void test_isValidAmount_decimal()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("1.5"));
    }

    void test_isValidAmount_zero()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("0"));
    }

    void test_isValidAmount_large()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("1000000000000000000"));
    }

    void test_isValidAmount_invalid()
    {
        QVERIFY(!MockTransactionCommand::isValidAmount("abc"));
    }

    void test_isValidAmount_empty()
    {
        QVERIFY(!MockTransactionCommand::isValidAmount(""));
    }

    // ==================== Token Validation Tests ====================

    void test_isValidToken_CELL()
    {
        QVERIFY(MockTransactionCommand::isValidToken("CELL"));
    }

    void test_isValidToken_KEL()
    {
        QVERIFY(MockTransactionCommand::isValidToken("KEL"));
    }

    void test_isValidToken_tCELL()
    {
        QVERIFY(MockTransactionCommand::isValidToken("tCELL"));
    }

    void test_isValidToken_custom()
    {
        QVERIFY(MockTransactionCommand::isValidToken("CUSTOM"));
    }

    // ==================== Mock Response Tests ====================

    void test_mockCompose_txCreate_success()
    {
        MockDapCompose::instance().setNextResult(R"({"tx_hash":"0x123","status":"ok"})");
        
        QString error;
        auto result = MockDapCompose::instance().txCreate(createValidParams(), error);
        
        QVERIFY(!result.isEmpty());
        QVERIFY(error.isEmpty());
        QVERIFY(MockDapCompose::instance().wasCalledWith("tx_create"));
    }

    void test_mockCompose_txCreate_failure()
    {
        MockDapCompose::instance().setNextError("Insufficient funds");
        
        QString error;
        auto result = MockDapCompose::instance().txCreate(createValidParams(), error);
        
        QVERIFY(result.isEmpty());
        QCOMPARE(error, QString("Insufficient funds"));
    }

    void test_mockCompose_callCount()
    {
        QString error;
        MockDapCompose::instance().txCreate({}, error);
        MockDapCompose::instance().txCreate({}, error);
        MockDapCompose::instance().txCreate({}, error);
        
        QCOMPARE(MockDapCompose::instance().callCount(), 3);
    }

    // ==================== Error JSON Tests ====================

    void test_createErrorJson()
    {
        auto json = MockTransactionCommand::createErrorJson("Test error");
        QVERIFY(json.contains("error"));
        QVERIFY(json.contains("Test error"));
    }

    void test_createSuccessJson()
    {
        auto json = MockTransactionCommand::createSuccessJson("0xabc123");
        QVERIFY(json.contains("tx_hash"));
        QVERIFY(json.contains("0xabc123"));
        QVERIFY(json.contains("ok"));
    }
};

QTEST_APPLESS_MAIN(DapTxCreateUnit)
#include "DapTxCreate_unit_test.moc"

