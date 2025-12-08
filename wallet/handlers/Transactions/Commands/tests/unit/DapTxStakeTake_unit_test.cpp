#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxStakeTake transaction composer
 */
class DapTxStakeTakeUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["stakeHash"] = "0xstaketake123";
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
};

QTEST_APPLESS_MAIN(DapTxStakeTakeUnit)
#include "DapTxStakeTake_unit_test.moc"

