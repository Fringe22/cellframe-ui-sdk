#include <QtTest/QtTest>
#include <QVariantMap>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxVote transaction composer
 */
class DapTxVoteUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["votingHash"] = "0xvoting123";
        params["optionIndex"] = "0";
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    void test_hasRequiredParam_votingHash()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "votingHash"));
    }

    void test_hasRequiredParam_optionIndex()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "optionIndex"));
    }

    void test_missingVotingHash()
    {
        auto params = createValidParams();
        params.remove("votingHash");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "votingHash"));
    }

    void test_missingOptionIndex()
    {
        auto params = createValidParams();
        params.remove("optionIndex");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "optionIndex"));
    }

    void test_validOptionIndex()
    {
        QVERIFY(MockTransactionCommand::isValidAmount("0"));
        QVERIFY(MockTransactionCommand::isValidAmount("1"));
        QVERIFY(MockTransactionCommand::isValidAmount("5"));
    }
};

QTEST_APPLESS_MAIN(DapTxVoteUnit)
#include "DapTxVote_unit_test.moc"

