#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxSharedTake transaction composer
 */
class DapTxSharedTakeUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["amount"] = "250";
        params["tokenTicker"] = "CELL";
        params["sharedAddress"] = "Rj7J7MjNgdr8DX5EB4cG1mouvXqqHDfa4kzXw9TwmBSwwNKRnG11w9Pqgye2XVwwaWcdcVWpoGLMMAZXNqi7HTfQDVmp3CjVTqETZie7";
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

    void test_hasRequiredParam_sharedAddress()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "sharedAddress"));
    }

    void test_missingAmount()
    {
        auto params = createValidParams();
        params.remove("amount");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    void test_missingSharedAddress()
    {
        auto params = createValidParams();
        params.remove("sharedAddress");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "sharedAddress"));
    }
};

QTEST_APPLESS_MAIN(DapTxSharedTakeUnit)
#include "DapTxSharedTake_unit_test.moc"

