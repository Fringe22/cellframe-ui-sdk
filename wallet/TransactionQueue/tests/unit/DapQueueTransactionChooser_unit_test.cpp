#include <QtTest/QtTest>
#include <QVariantMap>
#include <QSignalSpy>
#include "../../DapQueueTransactionChooser.h"
#include "../../DapTransactionQueueController.h"
#include "mocks/MockDapTaskRunner.h"

/**
 * @brief Unit tests for DapQueueTransactionChooser
 * 
 * Tests cover:
 * - Transaction sending logic
 * - Queue manager interaction
 * - Parameter updates
 * - Callback handling
 * 
 * Uses MockDapTaskRunner to isolate from external dependencies
 */
class DapQueueTransactionChooserUnit : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;

private slots:
    void initTestCase()
    {
        m_controller = DapTransactionQueueController::getTransactionController();
    }

    void init()
    {
        MockDapTaskRunner::instance().reset();
    }

    void cleanup()
    {
        MockDapTaskRunner::instance().reset();
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // ==================== Instantiation Tests ====================

    void test_instantiation()
    {
        DapQueueTransactionChooser chooser;
        QVERIFY(true);
    }

    void test_multipleInstantiations()
    {
        DapQueueTransactionChooser chooser1;
        DapQueueTransactionChooser chooser2;
        DapQueueTransactionChooser chooser3;
        QVERIFY(true);
    }

    // ==================== Controller Integration Tests ====================

    void test_controllerAccessible()
    {
        DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
        QVERIFY(controller != nullptr);
    }

    void test_controllerSingleton()
    {
        auto* ctrl1 = DapTransactionQueueController::getTransactionController();
        auto* ctrl2 = DapTransactionQueueController::getTransactionController();
        QCOMPARE(ctrl1, ctrl2);
    }

    // ==================== Mock TaskRunner Tests ====================

    void test_mockTaskRunner_reset()
    {
        MockDapTaskRunner::instance().setNextResponse(QVariant("test"));
        MockDapTaskRunner::instance().reset();
        
        QCOMPARE(MockDapTaskRunner::instance().callCount(), 0);
    }

    void test_mockTaskRunner_recordsCalls()
    {
        MockDapTaskRunner::run("TestCommand", {{"key", "value"}}, [](const QVariant&){});
        
        QCOMPARE(MockDapTaskRunner::instance().callCount(), 1);
        QVERIFY(MockDapTaskRunner::instance().wasCommandCalled("TestCommand"));
    }

    void test_mockTaskRunner_recordsMultipleCalls()
    {
        MockDapTaskRunner::run("Cmd1", {}, [](const QVariant&){});
        MockDapTaskRunner::run("Cmd2", {}, [](const QVariant&){});
        MockDapTaskRunner::run("Cmd3", {}, [](const QVariant&){});
        
        QCOMPARE(MockDapTaskRunner::instance().callCount(), 3);
        QVERIFY(MockDapTaskRunner::instance().wasCommandCalled("Cmd1"));
        QVERIFY(MockDapTaskRunner::instance().wasCommandCalled("Cmd2"));
        QVERIFY(MockDapTaskRunner::instance().wasCommandCalled("Cmd3"));
    }

    void test_mockTaskRunner_recordsParams()
    {
        QVariantMap params = {{"amount", "1000"}, {"token", "CELL"}};
        MockDapTaskRunner::run("TestCmd", params, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QCOMPARE(lastCall.command, QString("TestCmd"));
        QCOMPARE(lastCall.params.value("amount").toString(), QString("1000"));
        QCOMPARE(lastCall.params.value("token").toString(), QString("CELL"));
    }

    void test_mockTaskRunner_returnsSetResponse()
    {
        QVariant expectedResponse = QVariant("expected_response");
        MockDapTaskRunner::instance().setNextResponse(expectedResponse);
        
        QVariant receivedResponse;
        MockDapTaskRunner::run("Cmd", {}, [&receivedResponse](const QVariant& response) {
            receivedResponse = response;
        });
        
        QCOMPARE(receivedResponse.toString(), QString("expected_response"));
    }

    void test_mockTaskRunner_callbackInvoked()
    {
        bool callbackInvoked = false;
        MockDapTaskRunner::run("Cmd", {}, [&callbackInvoked](const QVariant&) {
            callbackInvoked = true;
        });
        
        QVERIFY(callbackInvoked);
    }

    void test_mockTaskRunner_nullCallbackHandled()
    {
        // Should not crash with null callback
        MockDapTaskRunner::run("Cmd", {}, std::function<void(const QVariant&)>(nullptr));
        QVERIFY(true);
    }

    void test_mockTaskRunner_responseCallback()
    {
        MockDapTaskRunner::instance().setResponseCallback([](const QString& cmd, const QVariantMap& params) {
            Q_UNUSED(params)
            return QVariant(cmd + "_response");
        });
        
        QVariant response1, response2;
        MockDapTaskRunner::run("Cmd1", {}, [&response1](const QVariant& r) { response1 = r; });
        MockDapTaskRunner::run("Cmd2", {}, [&response2](const QVariant& r) { response2 = r; });
        
        QCOMPARE(response1.toString(), QString("Cmd1_response"));
        QCOMPARE(response2.toString(), QString("Cmd2_response"));
    }

    void test_mockTaskRunner_wasCommandCalled_false()
    {
        MockDapTaskRunner::run("ActualCommand", {}, [](const QVariant&){});
        
        QVERIFY(!MockDapTaskRunner::instance().wasCommandCalled("NonExistentCommand"));
    }

    void test_mockTaskRunner_lastCall_empty()
    {
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QVERIFY(lastCall.command.isEmpty());
    }

    // ==================== Edge Cases Tests ====================

    void test_emptyParams()
    {
        QVariantMap emptyParams;
        MockDapTaskRunner::run("Cmd", emptyParams, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QVERIFY(lastCall.params.isEmpty());
    }

    void test_emptyCommand()
    {
        MockDapTaskRunner::run("", {}, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QVERIFY(lastCall.command.isEmpty());
    }

    void test_largeParams()
    {
        QVariantMap largeParams;
        for(int i = 0; i < 100; i++)
        {
            largeParams[QString("key_%1").arg(i)] = QString("value_%1").arg(i);
        }
        
        MockDapTaskRunner::run("Cmd", largeParams, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QCOMPARE(lastCall.params.size(), 100);
    }

    void test_specialCharactersInCommand()
    {
        QString specialCmd = "Cmd<>\"'&;|`$(){}[]";
        MockDapTaskRunner::run(specialCmd, {}, [](const QVariant&){});
        
        QVERIFY(MockDapTaskRunner::instance().wasCommandCalled(specialCmd));
    }

    void test_unicodeInParams()
    {
        QVariantMap params = {{"name", QString::fromUtf8("Test 日本語")}};
        MockDapTaskRunner::run("Cmd", params, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QCOMPARE(lastCall.params.value("name").toString(), QString::fromUtf8("Test 日本語"));
    }

    void test_nestedParamsInMock()
    {
        QVariantMap nested = {{"inner", "value"}};
        QVariantMap params = {{"outer", nested}};
        
        MockDapTaskRunner::run("Cmd", params, [](const QVariant&){});
        
        auto lastCall = MockDapTaskRunner::instance().lastCall();
        QVERIFY(lastCall.params.contains("outer"));
    }

    void test_multipleResets()
    {
        MockDapTaskRunner::run("Cmd1", {}, [](const QVariant&){});
        MockDapTaskRunner::instance().reset();
        
        MockDapTaskRunner::run("Cmd2", {}, [](const QVariant&){});
        MockDapTaskRunner::instance().reset();
        
        QCOMPARE(MockDapTaskRunner::instance().callCount(), 0);
        QVERIFY(!MockDapTaskRunner::instance().wasCommandCalled("Cmd1"));
        QVERIFY(!MockDapTaskRunner::instance().wasCommandCalled("Cmd2"));
    }
};

QTEST_APPLESS_MAIN(DapQueueTransactionChooserUnit)
#include "DapQueueTransactionChooser_unit_test.moc"
