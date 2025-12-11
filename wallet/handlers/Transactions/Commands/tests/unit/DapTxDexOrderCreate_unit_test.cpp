#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxDexOrderCreate transaction composer
 */
class DapTxDexOrderCreateUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["tokenSell"] = "CELL";
        params["tokenBuy"] = "KEL";
        params["amountSell"] = "100";
        params["amountBuy"] = "200";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== DEX Order Parameter Tests ====================

    void test_hasRequiredParam_tokenSell()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "tokenSell"));
    }

    void test_hasRequiredParam_tokenBuy()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "tokenBuy"));
    }

    void test_hasRequiredParam_amountSell()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "amountSell"));
    }

    void test_hasRequiredParam_amountBuy()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "amountBuy"));
    }

    void test_missingTokenSell()
    {
        auto params = createValidParams();
        params.remove("tokenSell");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "tokenSell"));
    }

    void test_missingTokenBuy()
    {
        auto params = createValidParams();
        params.remove("tokenBuy");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "tokenBuy"));
    }

    // ==================== Mock Tests ====================

    void test_orderCreate_success()
    {
        MockDapCompose::instance().setNextResult(R"({"order_hash":"0xorder123","status":"ok"})");
        
        QString error;
        auto result = MockDapCompose::instance().orderCreate(createValidParams(), error);
        
        QVERIFY(!result.isEmpty());
        QVERIFY(error.isEmpty());
        QVERIFY(MockDapCompose::instance().wasCalledWith("order_create"));
    }

    void test_orderCreate_failure()
    {
        MockDapCompose::instance().setNextError("Invalid token pair");
        
        QString error;
        auto result = MockDapCompose::instance().orderCreate(createValidParams(), error);
        
        QVERIFY(result.isEmpty());
        QCOMPARE(error, QString("Invalid token pair"));
    }
};

QTEST_APPLESS_MAIN(DapTxDexOrderCreateUnit)
#include "DapTxDexOrderCreate_unit_test.moc"

