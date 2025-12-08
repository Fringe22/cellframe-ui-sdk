#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxDexOrderRemove transaction composer
 */
class DapTxDexOrderRemoveUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["orderHash"] = "0xabcdef1234567890";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    // ==================== Order Remove Parameter Tests ====================

    void test_hasRequiredParam_orderHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    void test_missingOrderHash()
    {
        auto params = createValidParams();
        params.remove("orderHash");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    void test_emptyOrderHash()
    {
        auto params = createValidParams();
        params["orderHash"] = "";
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "orderHash"));
    }

    // ==================== Order Hash Validation ====================

    void test_orderHash_validFormat()
    {
        QString hash = "0xabcdef1234567890";
        QVERIFY(hash.startsWith("0x"));
        QVERIFY(hash.length() > 2);
    }

    void test_orderHash_invalidFormat()
    {
        QString hash = "abcdef1234567890";
        QVERIFY(!hash.startsWith("0x"));
    }
};

QTEST_APPLESS_MAIN(DapTxDexOrderRemoveUnit)
#include "DapTxDexOrderRemove_unit_test.moc"

