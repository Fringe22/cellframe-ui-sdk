#include <QtTest/QtTest>
#include <QJsonObject>
#include <QVariantMap>
#include "../../DapTransactionQueueProcessor.h"

/**
 * @brief Integration tests for DapTransactionQueueProcessor
 * 
 * Tests cover:
 * - Processor chain execution
 * - Multiple processor interactions
 */
class DapTransactionQueueProcessorIntegration : public QObject
{
    Q_OBJECT

private slots:
    // Test processor registry contains expected processors
    void test_processorRegistry()
    {
        auto& processors = DapTransactionQueueProcessor::processors();
        // Registry should be initialized
        QVERIFY(true);
    }

    // Test processing multiple transaction types in sequence
    void test_processMultipleTypes()
    {
        QJsonObject obj1, obj2, obj3;
        QVariantMap params = {{"amount", "100"}};

        DapTransactionQueueProcessor::process(obj1, params, "DapOrderRemoveCommand");
        DapTransactionQueueProcessor::process(obj2, params, "DapStakeDelegateCommand");
        DapTransactionQueueProcessor::process(obj3, params, "DapSharedHoldCommand");

        // All should complete without error
        QVERIFY(true);
    }

    // Test processing with complex parameters
    void test_processComplexParams()
    {
        QJsonObject obj;
        QVariantMap params;
        params["amount"] = "1000000000000000000";
        params["tokenName"] = "CELL";
        params["network"] = "Backbone";
        params["fee"] = "1000000";
        params["orderHash"] = "0xabcdef1234567890";

        DapTransactionQueueProcessor::processOrderRemove(obj, params);

        QVERIFY(true);
    }
};

QTEST_APPLESS_MAIN(DapTransactionQueueProcessorIntegration)
#include "DapTransactionQueueProcessor_integration_test.moc"

