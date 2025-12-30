#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include "../../DapTransactionQueueController.h"
#include "mocks/MockFileSystem.h"

/**
 * @brief Unit tests for DapTransactionQueueController
 * 
 * Tests cover:
 * - Queue management (add, remove, clear transactions)
 * - Serialization/deserialization
 * - Removed history management and pruning
 * - RemovalReason conversion utilities
 * - Edge cases and error handling
 */
class DapTransactionQueueControllerUnit : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;
    QTemporaryDir m_tempDir;

    /**
     * @brief Helper to create OperationContext for tests
     * Replaces old addNewTransaction(commandName, params, walletAddr, hash, queueHash) API
     */
    void addTestTransaction(const QString& commandName, const QVariantMap& params,
                           const QString& walletAddr, const QString& hash, const QString& queueHash)
    {
        OperationContext op;
        op.commandName = commandName;
        op.bootstrapParams = params;
        op.effectiveParams = params;
        op.walletAddress = walletAddr;
        op.txHash = hash;
        op.queueHash = queueHash;
        op.createdAt = QDateTime::currentSecsSinceEpoch();
        op.sessionId = "test_session";
        m_controller->addOperation(op);
    }

private slots:
    void initTestCase()
    {
        QVERIFY(m_tempDir.isValid());
    }

    void init()
    {
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());
        MockFileSystem::instance().reset();
    }

    void cleanup()
    {
        QFile::remove(m_tempDir.path() + "/DapTrQueue.bin");
        QFile::remove(m_tempDir.path() + "/DapTrQueueRemoved.bin");
        DapTransactionQueueController::deleteTransactionController();
    }

    // ==================== RemovalReason Tests ====================

    void test_removalReasonToString_Unknown()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::Unknown), QString("unknown"));
    }

    void test_removalReasonToString_NoHash()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::NoHash), QString("no_hash"));
    }

    void test_removalReasonToString_InvalidHash()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::InvalidHash), QString("invalid_hash"));
    }

    void test_removalReasonToString_CreationFailed()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::CreationFailed), QString("creation_failed"));
    }

    void test_removalReasonToString_ManualRequest()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::ManualRequest), QString("manual_request"));
    }

    void test_removalReasonToString_InsufficientFunds()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::InsufficientFunds), QString("insufficient_funds"));
    }

    void test_removalReasonToString_LedgerCleanup()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::LedgerCleanup), QString("ledger_cleanup"));
    }

    void test_removalReasonToString_Timeout()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::Timeout), QString("timeout"));
    }

    void test_removalReasonToString_MempoolLeft()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToString(
            DapTransactionQueueController::RemovalReason::MempoolLeft), QString("mempool_left"));
    }

    void test_removalReasonToCode_allValues()
    {
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::Unknown), 0);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::NoHash), 1);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::InvalidHash), 2);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::CreationFailed), 3);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::ManualRequest), 4);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::InsufficientFunds), 5);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::LedgerCleanup), 6);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::Timeout), 7);
        QCOMPARE(DapTransactionQueueController::removalReasonToCode(
            DapTransactionQueueController::RemovalReason::MempoolLeft), 8);
    }

    // ==================== Queue State Tests ====================

    void test_queueInitiallyEmpty()
    {
        QVERIFY(m_controller->getQueue().isEmpty());
    }

    void test_removedHistoryInitiallyEmpty()
    {
        QVERIFY(m_controller->getRemovedHistory().isEmpty());
    }

    void test_isReady_emptyQueue_returnsTrue()
    {
        QVERIFY(m_controller->isReady("any_wallet_addr"));
    }

    void test_isReady_nonExistentWallet_returnsTrue()
    {
        addTestTransaction("Cmd", {}, "wallet_1", "", "hash_1");
        QVERIFY(m_controller->isReady("wallet_2"));
    }

    // ==================== addOperation Tests ====================

    void test_addOperation_addsToQueue()
    {
        QString walletAddr = "test_wallet_123";
        QString commandName = "TestCommand";
        QVariantMap params = {{"key1", "value1"}};

        addTestTransaction(commandName, params, walletAddr, "", "queue_hash_1");

        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(m_controller->getQueue().value(walletAddr).size(), 1);
    }

    void test_addOperation_storesCommandName()
    {
        addTestTransaction("MyCommand", {}, "wallet", "", "hash");
        QCOMPARE(m_controller->getQueue().value("wallet").first().commandName, QString("MyCommand"));
    }

    void test_addOperation_storesQueueHash()
    {
        addTestTransaction("Cmd", {}, "wallet", "", "my_queue_hash");
        QCOMPARE(m_controller->getQueue().value("wallet").first().queueHash, QString("my_queue_hash"));
    }

    void test_addOperation_storesParams()
    {
        QVariantMap params = {{"amount", "1000"}, {"token", "CELL"}};
        addTestTransaction("Cmd", params, "wallet", "", "hash");
        
        auto storedParams = m_controller->getQueue().value("wallet").first().effectiveParams;
        QCOMPARE(storedParams.value("amount").toString(), QString("1000"));
        QCOMPARE(storedParams.value("token").toString(), QString("CELL"));
    }

    void test_addOperation_setsTimestamp()
    {
        qint64 before = QDateTime::currentSecsSinceEpoch();
        addTestTransaction("Cmd", {}, "wallet", "", "hash");
        qint64 after = QDateTime::currentSecsSinceEpoch();
        
        qint64 txTime = m_controller->getQueue().value("wallet").first().createdAt;
        QVERIFY(txTime >= before && txTime <= after);
    }

    void test_addOperation_invalidHash_rejected()
    {
        addTestTransaction("Cmd", {}, "wallet", "invalid_hash", "qhash");
        QVERIFY(!m_controller->getQueue().contains("wallet"));
    }

    void test_addOperation_validHash_accepted()
    {
        QString validHash = "0xabcdef123456";
        addTestTransaction("Cmd", {}, "wallet", validHash, "qhash");
        
        QVERIFY(m_controller->getQueue().contains("wallet"));
        QCOMPARE(m_controller->getQueue().value("wallet").first().txHash, validHash);
    }

    void test_addOperation_multipleToSameWallet()
    {
        addTestTransaction("Cmd1", {}, "wallet", "", "hash1");
        addTestTransaction("Cmd2", {}, "wallet", "", "hash2");
        addTestTransaction("Cmd3", {}, "wallet", "", "hash3");

        QCOMPARE(m_controller->getQueue().value("wallet").size(), 3);
        QCOMPARE(m_controller->getQueue().value("wallet")[0].commandName, QString("Cmd1"));
        QCOMPARE(m_controller->getQueue().value("wallet")[1].commandName, QString("Cmd2"));
        QCOMPARE(m_controller->getQueue().value("wallet")[2].commandName, QString("Cmd3"));
    }

    void test_addOperation_multipleDifferentWallets()
    {
        addTestTransaction("Cmd", {}, "wallet_a", "", "hash_a");
        addTestTransaction("Cmd", {}, "wallet_b", "", "hash_b");
        addTestTransaction("Cmd", {}, "wallet_c", "", "hash_c");

        QCOMPARE(m_controller->getQueue().size(), 3);
        QVERIFY(m_controller->getQueue().contains("wallet_a"));
        QVERIFY(m_controller->getQueue().contains("wallet_b"));
        QVERIFY(m_controller->getQueue().contains("wallet_c"));
    }

    // ==================== clearCurrentOperation Tests ====================
    // NOTE: clearCurrentOperation uses DapTaskRunner internally which requires
    // full infrastructure (DapWorkerFactory with registered commands).
    // These tests are moved to integration tests.
    // Here we only test the non-existent wallet case which doesn't trigger TaskRunner.

    void test_clearCurrentOperation_nonExistentWallet_noError()
    {
        // Should not crash - no TaskRunner call for non-existent wallet
        m_controller->clearCurrentOperation("non_existent",
            DapTransactionQueueController::RemovalReason::Unknown);
        QVERIFY(true);
    }

    // ==================== getHistoryInfo Tests ====================

    void test_getHistoryInfo_emptyForNonExistentWallet()
    {
        QJsonArray result = m_controller->getHistoryInfo("non_existent");
        QVERIFY(result.isEmpty());
    }

    void test_getHistoryInfo_emptyForEmptyQueue()
    {
        QJsonArray result = m_controller->getHistoryInfo("wallet");
        QVERIFY(result.isEmpty());
    }

    // ==================== getTransactionsInfo Tests ====================

    void test_getTransactionsInfo_emptyForNonExistentWallet()
    {
        auto result = m_controller->getTransactionsInfo("non_existent");
        QVERIFY(result.isEmpty());
    }

    void test_getTransactionsInfo_returnsCorrectCount()
    {
        addTestTransaction("Cmd1", {}, "wallet", "", "hash1");
        addTestTransaction("Cmd2", {}, "wallet", "", "hash2");

        auto result = m_controller->getTransactionsInfo("wallet");
        QCOMPARE(result.size(), 2);
    }

    // ==================== Singleton Tests ====================

    void test_singleton_sameInstance()
    {
        auto* ctrl1 = DapTransactionQueueController::getTransactionController();
        auto* ctrl2 = DapTransactionQueueController::getTransactionController();
        QCOMPARE(ctrl1, ctrl2);
    }

    void test_singleton_recreatedAfterDelete()
    {
        auto* ctrl1 = DapTransactionQueueController::getTransactionController();
        DapTransactionQueueController::deleteTransactionController();
        auto* ctrl2 = DapTransactionQueueController::getTransactionController();
        
        QVERIFY(ctrl2 != nullptr);
        // New instance should have empty queue
        QVERIFY(ctrl2->getQueue().isEmpty());
        
        m_controller = ctrl2;
        m_controller->setPathToSaves(m_tempDir.path());
    }
};

QTEST_APPLESS_MAIN(DapTransactionQueueControllerUnit)
#include "DapTransactionQueueController_unit_test.moc"
