#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxStakeDelegate transaction composer
 */
class DapTxStakeDelegateUnit : public QObject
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
        params["fee"] = "1000000000000000";
        params["orderHash"] = "0xstakeorder123";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== Stake Delegate Parameter Tests ====================

    void test_hasRequiredParam_amount()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    void test_hasRequiredParam_orderHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    void test_missingAmount()
    {
        auto params = createValidParams();
        params.remove("amount");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "amount"));
    }

    // ==================== Mock Tests ====================

    void test_stakeDelegate_success()
    {
        MockDapCompose::instance().setNextResult(R"({"tx_hash":"0xstake123","status":"ok"})");
        
        QString error;
        auto result = MockDapCompose::instance().stakeDelegate(createValidParams(), error);
        
        QVERIFY(!result.isEmpty());
        QVERIFY(error.isEmpty());
        QVERIFY(MockDapCompose::instance().wasCalledWith("stake_delegate"));
    }

    void test_stakeDelegate_failure()
    {
        MockDapCompose::instance().setNextError("Stake order not found");
        
        QString error;
        auto result = MockDapCompose::instance().stakeDelegate(createValidParams(), error);
        
        QVERIFY(result.isEmpty());
        QCOMPARE(error, QString("Stake order not found"));
    }
};

QTEST_APPLESS_MAIN(DapTxStakeDelegateUnit)
#include "DapTxStakeDelegate_unit_test.moc"

