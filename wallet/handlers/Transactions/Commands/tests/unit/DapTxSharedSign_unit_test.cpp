#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxSharedSign transaction composer
 */
class DapTxSharedSignUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["txHash"] = "0xtxhash123";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    void test_hasRequiredParam_txHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "txHash"));
    }

    void test_missingTxHash()
    {
        auto params = createValidParams();
        params.remove("txHash");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "txHash"));
    }

    void test_emptyTxHash()
    {
        auto params = createValidParams();
        params["txHash"] = "";
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "txHash"));
    }
};

QTEST_APPLESS_MAIN(DapTxSharedSignUnit)
#include "DapTxSharedSign_unit_test.moc"

