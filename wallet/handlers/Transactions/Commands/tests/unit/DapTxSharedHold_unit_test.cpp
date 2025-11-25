#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxSharedHold transaction composer
 */
class DapTxSharedHoldUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["amount"] = "500";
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

    void test_missingAmount()
    {
        auto params = createValidParams();
        params.remove("amount");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    void test_validAmount()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("500"));
        QVERIFY(MockTransactionCommand::isValidAmount("0.5"));
    }
};

QTEST_APPLESS_MAIN(DapTxSharedHoldUnit)
#include "DapTxSharedHold_unit_test.moc"

