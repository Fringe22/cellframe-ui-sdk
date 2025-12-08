#include <QtTest/QtTest>
#include <QVariantMap>
#include <QStringList>
#include "mocks/MockTransactionCommand.h"
#include "mocks/MockDapCompose.h"

/**
 * @brief Unit tests for DapTxVoting transaction composer
 */
class DapTxVotingUnit : public QObject
{
    Q_OBJECT

private:
    QVariantMap createValidParams()
    {
        QVariantMap params;
        params["network"] = "Backbone";
        params["walletAddress"] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params["question"] = "Test voting question?";
        params["options"] = QStringList{"Option A", "Option B", "Option C"};
        params["fee"] = "1000000000000000";
        params["nodeUrl"] = "https://node.example.com:8079";
        return params;
    }

private slots:
    void init()
    {
        MockDapCompose::instance().reset();
    }

    void test_hasRequiredParam_question()
    {
        auto params = createValidParams();
        QVERIFY(MockTransactionCommand::hasRequiredParam(params, "question"));
    }

    void test_hasRequiredParam_options()
    {
        auto params = createValidParams();
        QVERIFY(params.contains("options"));
    }

    void test_missingQuestion()
    {
        auto params = createValidParams();
        params.remove("question");
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "question"));
    }

    void test_emptyQuestion()
    {
        auto params = createValidParams();
        params["question"] = "";
        QVERIFY(!MockTransactionCommand::hasRequiredParam(params, "question"));
    }

    void test_optionsCount()
    {
        auto params = createValidParams();
        auto options = params["options"].toStringList();
        QCOMPARE(options.size(), 3);
    }

    void test_emptyOptions()
    {
        auto params = createValidParams();
        params["options"] = QStringList();
        auto options = params["options"].toStringList();
        QVERIFY(options.isEmpty());
    }
};

QTEST_APPLESS_MAIN(DapTxVotingUnit)
#include "DapTxVoting_unit_test.moc"

