#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxStakeLock transaction composer
 */
class DapTxStakeLockUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["amount"] = "1000";
        params["tokenTicker"] = "CELL";
        params["timelock"] = "31536000"; // 1 year in seconds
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

    void test_hasRequiredParam_timelock()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "timelock"));
    }

    void test_missingTimelock()
    {
        auto params = createValidParams();
        params.remove("timelock");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "timelock"));
    }

    void test_validTimelock()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("31536000"));
        QVERIFY(MockTransactionCommand::isValidAmount("86400"));
    }
};

QTEST_APPLESS_MAIN(DapTxStakeLockUnit)
#include "DapTxStakeLock_unit_test.moc"

