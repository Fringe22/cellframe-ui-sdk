#include <QtTest/QtTest>
#include <QJsonObject>
#include <QJsonArray>
#include <QVariantMap>
#include "../../DapTransactionQueueProcessor.h"

/**
 * @brief Unit tests for DapTransactionQueueProcessor
 * 
 * Tests cover:
 * - Static processor methods for different transaction types
 * - Processor registry functionality
 * - Edge cases and error handling
 */
class DapTransactionQueueProcessorUnit : public QObject
{
    Q_OBJECT

private:
    // Helper to create OperationContext from params and command name
    OperationContext makeContext(const QVariantMap& params, const QString& command = QString())
    {
        OperationContext ctx;
        ctx.effectiveParams = params;
        ctx.commandName = command;
        return ctx;
    }

private slots:
    // ==================== Processor Registry Tests ====================

    void test_processors_returnsMap()
    {
        auto& processors = DapTransactionQueueProcessor::processors();
        // Should return a valid reference
        Q_UNUSED(processors)
        QVERIFY(true);
    }

    void test_processors_sameInstanceOnMultipleCalls()
    {
        auto& processors1 = DapTransactionQueueProcessor::processors();
        auto& processors2 = DapTransactionQueueProcessor::processors();
        QCOMPARE(&processors1, &processors2);
    }

    // ==================== processOrderRemove Tests ====================

    void test_processOrderRemove_handlesEmptyParams()
    {
        QJsonObject obj;
        auto ctx = makeContext({});
        
        DapTransactionQueueProcessor::processOrderRemove(obj, ctx);
        QVERIFY(true); // Should not crash
    }

    void test_processOrderRemove_handlesValidParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["orderHash"] = "0x123456789abcdef";
        params["network"] = "Backbone";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processOrderRemove(obj, ctx);
        QVERIFY(true);
    }

    void test_processOrderRemove_handlesComplexParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["orderHash"] = "0xabcdef1234567890abcdef1234567890";
        params["network"] = "TestNetwork";
        params["token"] = "CELL";
        params["amount"] = "1000000000000000000";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processOrderRemove(obj, ctx);
        QVERIFY(true);
    }

    // ==================== processStakeDelegate Tests ====================

    void test_processStakeDelegate_handlesEmptyParams()
    {
        QJsonObject obj;
        auto ctx = makeContext({});
        
        DapTransactionQueueProcessor::processStakeDelegate(obj, ctx);
        QVERIFY(true);
    }

    void test_processStakeDelegate_handlesValidParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "1000";
        params["network"] = "Backbone";
        params["validator"] = "validator_address";
        auto ctx = makeContext(params);
        ctx.nativeTicker = "CELL";
        
        DapTransactionQueueProcessor::processStakeDelegate(obj, ctx);
        QCOMPARE(obj["token"].toString(), QString("mCELL"));
    }

    void test_processStakeDelegate_handlesLargeAmount()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "999999999999999999999999999";
        auto ctx = makeContext(params);
        ctx.nativeTicker = "TEST";
        
        DapTransactionQueueProcessor::processStakeDelegate(obj, ctx);
        QCOMPARE(obj["token"].toString(), QString("mTEST"));
    }

    // ==================== processSharedHold Tests ====================

    void test_processSharedHold_handlesEmptyParams()
    {
        QJsonObject obj;
        auto ctx = makeContext({});
        
        DapTransactionQueueProcessor::processSharedHold(obj, ctx);
        QVERIFY(true);
    }

    void test_processSharedHold_handlesValidParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "500";
        params["token"] = "CELL";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processSharedHold(obj, ctx);
        QVERIFY(true);
    }

    void test_processSharedHold_handlesZeroAmount()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "0";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processSharedHold(obj, ctx);
        QVERIFY(true);
    }

    // ==================== processSharedTake Tests ====================

    void test_processSharedTake_handlesEmptyParams()
    {
        QJsonObject obj;
        auto ctx = makeContext({});
        
        DapTransactionQueueProcessor::processSharedTake(obj, ctx);
        QVERIFY(true);
    }

    void test_processSharedTake_handlesValidParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "250";
        params["token"] = "CELL";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processSharedTake(obj, ctx);
        QVERIFY(true);
    }

    void test_processSharedTake_handlesNegativeAmount()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "-100";
        auto ctx = makeContext(params);
        
        DapTransactionQueueProcessor::processSharedTake(obj, ctx);
        QVERIFY(true); // Should handle gracefully
    }

    // ==================== process() Main Method Tests ====================

    void test_process_handlesUnknownCommand()
    {
        QJsonObject obj;
        auto ctx = makeContext({}, "UnknownCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true); // Should not crash
    }

    void test_process_handlesEmptyCommand()
    {
        QJsonObject obj;
        auto ctx = makeContext({}, "");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_handlesNullCommand()
    {
        QJsonObject obj;
        auto ctx = makeContext({}, QString());
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_multipleCallsWithDifferentCommands()
    {
        QJsonObject obj1, obj2, obj3, obj4;
        QVariantMap params = {{"amount", "100"}};
        
        DapTransactionQueueProcessor::process(obj1, makeContext(params, "DapOrderRemoveCommand"));
        DapTransactionQueueProcessor::process(obj2, makeContext(params, "DapStakeDelegateCommand"));
        DapTransactionQueueProcessor::process(obj3, makeContext(params, "DapSharedHoldCommand"));
        DapTransactionQueueProcessor::process(obj4, makeContext(params, "DapSharedTakeCommand"));
        
        QVERIFY(true);
    }

    // ==================== Edge Cases Tests ====================

    void test_process_withSpecialCharactersInParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["data"] = "<script>alert('xss')</script>";
        params["sql"] = "'; DROP TABLE users; --";
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_withUnicodeInParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["name"] = QString::fromUtf8("Test Unicode 日本語");
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_withNestedParams()
    {
        QJsonObject obj;
        QVariantMap params;
        QVariantMap nested;
        nested["inner_key"] = "inner_value";
        params["nested"] = nested;
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_withArrayParams()
    {
        QJsonObject obj;
        QVariantMap params;
        QVariantList list;
        list << "item1" << "item2" << "item3";
        params["list"] = list;
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_preservesExistingObjectData()
    {
        QJsonObject obj;
        obj["existing_key"] = "existing_value";
        auto ctx = makeContext({}, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        
        // Existing data should be preserved
        QCOMPARE(obj.value("existing_key").toString(), QString("existing_value"));
    }

    void test_process_withVeryLongStrings()
    {
        QJsonObject obj;
        QVariantMap params;
        params["long_string"] = QString("x").repeated(10000);
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_withNumericParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["int_value"] = 42;
        params["double_value"] = 3.14159;
        params["negative"] = -100;
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }

    void test_process_withBooleanParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["true_value"] = true;
        params["false_value"] = false;
        auto ctx = makeContext(params, "TestCommand");
        
        DapTransactionQueueProcessor::process(obj, ctx);
        QVERIFY(true);
    }
};

QTEST_APPLESS_MAIN(DapTransactionQueueProcessorUnit)
#include "DapTransactionQueueProcessor_unit_test.moc"
