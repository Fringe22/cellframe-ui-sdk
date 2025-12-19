#include <QtTest/QtTest>
#include <QTemporaryDir>
#include "../../DapTransactionQueueController.h"
#include "../../DapTransactionQueueProcessor.h"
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
        QVariantMap params = {
            {"amount", "1000"},
            {"tokenName", "TEST"},
            {"network", "TestNet"}
        };

        // Step 1: Add transaction to queue
        m_controller->addNewTransaction(commandName, params, walletAddr, "", "e2e_hash_1");
        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(m_controller->getQueue().value(walletAddr).size(), 1);

        // Step 2: Verify transaction info
        auto info = m_controller->getTransactionsInfo(walletAddr);
        QCOMPARE(info.size(), 1);

        // Step 3: Clear transaction (simulating completion)
        m_controller->clearCurrentTransaction(walletAddr,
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
        m_controller->addNewTransaction("PersistCmd", {{"key", "value"}}, walletAddr, "", "persist_hash");
        QVERIFY(m_controller->getQueue().contains(walletAddr));

        // Simulate restart
        DapTransactionQueueController::deleteTransactionController();
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());

        // Verify data persisted
        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(m_controller->getQueue().value(walletAddr).first().nameCommand, QString("PersistCmd"));
    }

    // Test multiple wallets concurrent operations
    void test_multipleWalletsConcurrent()
    {
        for(int i = 0; i < 5; i++)
        {
            QString walletAddr = QString("concurrent_wallet_%1").arg(i);
            m_controller->addNewTransaction(
                QString("Cmd_%1").arg(i),
                {{"index", i}},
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
            m_controller->clearCurrentTransaction(walletAddr,
                DapTransactionQueueController::RemovalReason::ManualRequest);
        }

        QVERIFY(m_controller->getQueue().isEmpty());
        QCOMPARE(m_controller->getRemovedHistory().size(), 5);
    }
};

QTEST_APPLESS_MAIN(TransactionQueueE2E)
#include "TransactionQueue_e2e_test.moc"

