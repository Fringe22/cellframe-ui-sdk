#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxCond transaction composer
 * 
 * Tests cover conditional transaction specific parameters
 */
class DapTxCondUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["tokenTicker"] = "CELL";
        params["amount"] = "100";
        params["fee"] = "1000000000000000";
        params["unit"] = "1";
        params["srvUid"] = "0x0000000000000001";
        params["certName"] = "test_cert";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== Cond-specific Parameter Tests ====================

    void test_hasRequiredParam_unit()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "unit"));
    }

    void test_hasRequiredParam_srvUid()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "srvUid"));
    }

    void test_hasRequiredParam_certName()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "certName"));
    }

    void test_missingUnit()
    {
        auto params = createValidParams();
        params.remove("unit");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "unit"));
    }

    void test_missingSrvUid()
    {
        auto params = createValidParams();
        params.remove("srvUid");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "srvUid"));
    }

    // ==================== Mock Tests ====================

    void test_txCondCreate_success()
    {
        MockDapCompose::instance().setNextResult(R"({"tx_hash":"0xcond123","status":"ok"})");
        
        QString error;
        auto result = MockDapCompose::instance().txCondCreate(createValidParams(), error);
        
        QVERIFY(!result.isEmpty());
        QVERIFY(error.isEmpty());
        QVERIFY(MockDapCompose::instance().wasCalledWith("tx_cond_create"));
    }

    void test_txCondCreate_failure()
    {
        MockDapCompose::instance().setNextError("Invalid certificate");
        
        QString error;
        auto result = MockDapCompose::instance().txCondCreate(createValidParams(), error);
        
        QVERIFY(result.isEmpty());
        QCOMPARE(error, QString("Invalid certificate"));
    }

    void test_lastCall_params()
    {
        auto params = createValidParams();
        QString error;
        MockDapCompose::instance().txCondCreate(params, error);
        
        auto lastCall = MockDapCompose::instance().lastCall();
        QCOMPARE(lastCall.functionName, QString("tx_cond_create"));
    }
};

QTEST_APPLESS_MAIN(DapTxCondUnit)
#include "DapTxCond_unit_test.moc"

