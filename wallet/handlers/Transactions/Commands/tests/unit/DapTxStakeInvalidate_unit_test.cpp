#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxStakeInvalidate transaction composer
 */
class DapTxStakeInvalidateUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["stakeHash"] = "0xstakehash123";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    void test_hasRequiredParam_stakeHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "stakeHash"));
    }

    void test_missingStakeHash()
    {
        auto params = createValidParams();
        params.remove("stakeHash");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "stakeHash"));
    }

    void test_emptyStakeHash()
    {
        auto params = createValidParams();
        params["stakeHash"] = "";
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "stakeHash"));
    }
};

QTEST_APPLESS_MAIN(DapTxStakeInvalidateUnit)
#include "DapTxStakeInvalidate_unit_test.moc"

