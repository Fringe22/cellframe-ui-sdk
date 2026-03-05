#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QDateTime>
#include "../../DapTransactionQueueController.h"
#include "../../DapQueueTransactionChooser.h"
// Commands are auto-registered via REGISTER_DAP_COMMAND in their .cpp files

/**
 * @brief End-to-end tests for TransactionQueue module
 * 
 * Tests cover:
 * - Complete transaction lifecycle
 * - Full system integration scenarios
 */
class TransactionQueueE2E : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;
    QTemporaryDir m_tempDir;

    /**
     * @brief Helper to create OperationContext for tests
     * Uses std::string / Dap::ParamMap as required by current OperationContext API
     */
    void addTestTransaction(const QString& commandName, const Dap::ParamMap& params,
                           const QString& walletAddr, const QString& hash, const QString& queueHash)
    {
        OperationContext op;
        op.commandName = commandName.toStdString();
        op.bootstrapParams = params;
        op.effectiveParams = params;
        op.walletAddress = walletAddr.toStdString();
        op.txHash = hash.toStdString();
        op.queueHash = queueHash.toStdString();
        op.createdAt = QDateTime::currentSecsSinceEpoch();
        op.sessionId = "test_session";
        m_controller->addOperation(op);
    }

private slots:
    void initTestCase()
    {
        QVERIFY(m_tempDir.isValid());
        // Commands are auto-registered via REGISTER_DAP_COMMAND in their .cpp files
    }

    void cleanup()
    {
        // Delete controller to clear in-memory state
        DapTransactionQueueController::deleteTransactionController();
        m_controller = nullptr;
        
        // Remove test files
        QFile::remove(m_tempDir.path() + "/DapTrQueue.bin");
        QFile::remove(m_tempDir.path() + "/DapTrQueueRemoved.bin");
    }

    void init()
    {
        // Recreate controller for each test
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test complete transaction lifecycle: add -> process -> remove
    void test_completeTransactionLifecycle()
    {
        QString walletAddr = "e2e_wallet_lifecycle";
        QString commandName = "E2ETestCommand";
        Dap::ParamMap params = {
            {"amount", "1000"},
            {"tokenName", "TEST"},
            {"network", "TestNet"}
        };

        // Step 1: Add transaction to queue
        addTestTransaction(commandName, params, walletAddr, "", "e2e_hash_1");
        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(m_controller->getQueue().value(walletAddr).size(), 1);

        // Step 2: Verify transaction info
        auto info = m_controller->getTransactionsInfo(walletAddr);
        QCOMPARE(info.size(), 1);

        // Step 3: Clear transaction (simulating completion)
        m_controller->clearCurrentOperation(walletAddr,
            DapTransactionQueueController::RemovalReason::MempoolLeft);

        // Step 4: Verify queue is empty and removed history has entry
        QVERIFY(!m_controller->getQueue().contains(walletAddr));
        QVERIFY(m_controller->getRemovedHistory().contains(walletAddr));
    }

    // Test persistence across restart
    void test_persistenceAcrossRestart()
    {
        QString walletAddr = "e2e_persistence_wallet";

        // Add transaction
        addTestTransaction("PersistCmd", {{"key", "value"}}, walletAddr, "", "persist_hash");
        QVERIFY(m_controller->getQueue().contains(walletAddr));

        // Simulate restart
        DapTransactionQueueController::deleteTransactionController();
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());

        // Verify data persisted
        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(QString::fromStdString(m_controller->getQueue().value(walletAddr).first().commandName),
                 QString("PersistCmd"));
    }

    // Test multiple wallets concurrent operations
    void test_multipleWalletsConcurrent()
    {
        for(int i = 0; i < 5; i++)
        {
            QString walletAddr = QString("concurrent_wallet_%1").arg(i);
            addTestTransaction(
                QString("Cmd_%1").arg(i),
                {{"index", QString::number(i).toStdString()}},
                walletAddr,
                "",
                QString("concurrent_hash_%1").arg(i)
            );
        }

        QCOMPARE(m_controller->getQueue().size(), 5);

        // Clear all
        for(int i = 0; i < 5; i++)
        {
            QString walletAddr = QString("concurrent_wallet_%1").arg(i);
            m_controller->clearCurrentOperation(walletAddr,
                DapTransactionQueueController::RemovalReason::ManualRequest);
        }

        QVERIFY(m_controller->getQueue().isEmpty());
        QCOMPARE(m_controller->getRemovedHistory().size(), 5);
    }
};

QTEST_APPLESS_MAIN(TransactionQueueE2E)
#include "TransactionQueue_e2e_test.moc"
