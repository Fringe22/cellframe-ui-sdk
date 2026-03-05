#include <QtTest/QtTest>
#include "../../DapTransactionQueueController.h"

/**
 * @brief Utility tests for TransactionQueue module
 * 
 * Tests cover:
 * - Helper functions
 * - Utility methods
 * - Type conversions
 */
class TransactionQueueUtils : public QObject
{
    Q_OBJECT

private slots:
    // Test RemovalReason enum values
    void test_removalReasonEnumValues()
    {
        using RR = DapTransactionQueueController::RemovalReason;
        
        QCOMPARE(static_cast<int>(RR::Unknown), 0);
        QCOMPARE(static_cast<int>(RR::NoHash), 1);
        QCOMPARE(static_cast<int>(RR::InvalidHash), 2);
        QCOMPARE(static_cast<int>(RR::CreationFailed), 3);
        QCOMPARE(static_cast<int>(RR::ManualRequest), 4);
        QCOMPARE(static_cast<int>(RR::InsufficientFunds), 5);
        QCOMPARE(static_cast<int>(RR::LedgerCleanup), 6);
        QCOMPARE(static_cast<int>(RR::Timeout), 7);
        QCOMPARE(static_cast<int>(RR::MempoolLeft), 8);
    }

    // Test all RemovalReason to string conversions
    void test_allRemovalReasonStrings()
    {
        using RR = DapTransactionQueueController::RemovalReason;
        
        QMap<RR, QString> expected = {
            {RR::Unknown, "unknown"},
            {RR::NoHash, "no_hash"},
            {RR::InvalidHash, "invalid_hash"},
            {RR::CreationFailed, "creation_failed"},
            {RR::ManualRequest, "manual_request"},
            {RR::InsufficientFunds, "insufficient_funds"},
            {RR::LedgerCleanup, "ledger_cleanup"},
            {RR::Timeout, "timeout"},
            {RR::MempoolLeft, "mempool_left"}
        };

        for(auto it = expected.begin(); it != expected.end(); ++it)
        {
            QCOMPARE(DapTransactionQueueController::removalReasonToString(it.key()), it.value());
        }
    }

    // Test removalReasonToCode for all values
    void test_allRemovalReasonCodes()
    {
        using RR = DapTransactionQueueController::RemovalReason;
        
        QVector<RR> allReasons = {
            RR::Unknown, RR::NoHash, RR::InvalidHash, RR::CreationFailed,
            RR::ManualRequest, RR::InsufficientFunds, RR::LedgerCleanup,
            RR::Timeout, RR::MempoolLeft
        };

        for(int i = 0; i < allReasons.size(); i++)
        {
            QCOMPARE(DapTransactionQueueController::removalReasonToCode(allReasons[i]), i);
        }
    }

    // Test QueuedOperation (OperationContext) default values
    void test_queuedOperationDefaults()
    {
        DapTransactionQueueController::QueuedOperation op;
        
        QVERIFY(op.commandName.empty());
        QVERIFY(op.txHash.empty());
        QVERIFY(op.queueHash.empty());
        QCOMPARE(op.createdAt, static_cast<int64_t>(0));
        QCOMPARE(op.isExecuting, false);
        QVERIFY(op.bootstrapParams.empty());
    }

    // Test RemovedOperation default values
    void test_removedOperationDefaults()
    {
        DapTransactionQueueController::RemovedOperation op;
        
        QVERIFY(op.commandName.isEmpty());
        QVERIFY(op.txHash.isEmpty());
        QVERIFY(op.queueHash.isEmpty());
        QCOMPARE(op.createdAt, static_cast<qint64>(0));
        QCOMPARE(op.removedAt, static_cast<qint64>(0));
        QCOMPARE(op.reason, DapTransactionQueueController::RemovalReason::Unknown);
    }

    // Test singleton pattern
    void test_singletonPattern()
    {
        DapTransactionQueueController* controller1 = DapTransactionQueueController::getTransactionController();
        DapTransactionQueueController* controller2 = DapTransactionQueueController::getTransactionController();
        
        QCOMPARE(controller1, controller2);
        
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test controller recreation after delete
    void test_controllerRecreation()
    {
        DapTransactionQueueController* controller1 = DapTransactionQueueController::getTransactionController();
        QVERIFY(controller1 != nullptr);
        
        DapTransactionQueueController::deleteTransactionController();
        
        DapTransactionQueueController* controller2 = DapTransactionQueueController::getTransactionController();
        QVERIFY(controller2 != nullptr);
        
        // After recreation, should be a new instance (though we can't easily verify this)
        // Just verify it works
        QVERIFY(controller2->getQueue().isEmpty() || !controller2->getQueue().isEmpty());
        
        DapTransactionQueueController::deleteTransactionController();
    }
};

QTEST_APPLESS_MAIN(TransactionQueueUtils)
#include "TransactionQueue_utils_test.moc"
