#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxDexPurchase transaction composer
 */
class DapTxDexPurchaseUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["orderHash"] = "0xorder123456";
        params["amount"] = "50";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== Purchase Parameter Tests ====================

    void test_hasRequiredParam_orderHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    void test_hasRequiredParam_amount()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    void test_missingOrderHash()
    {
        auto params = createValidParams();
        params.remove("orderHash");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    void test_missingAmount()
    {
        auto params = createValidParams();
        params.remove("amount");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    // ==================== Amount Validation ====================

    void test_validAmount()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("50"));
        QVERIFY(MockTransactionCommand::isValidAmount("100.5"));
        QVERIFY(MockTransactionCommand::isValidAmount("0.001"));
    }

    void test_invalidAmount()
    {
        QVERIFY(!MockTransactionCommand::isValidAmount(""));
        QVERIFY(!MockTransactionCommand::isValidAmount("abc"));
    }
};

QTEST_APPLESS_MAIN(DapTxDexPurchaseUnit)
#include "DapTxDexPurchase_unit_test.moc"

