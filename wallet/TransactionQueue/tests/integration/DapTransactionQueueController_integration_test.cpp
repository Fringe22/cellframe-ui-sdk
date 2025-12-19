#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include "../../DapTransactionQueueController.h"
// Commands are auto-registered via REGISTER_DAP_COMMAND in their .cpp files

/**
 * @brief Integration tests for DapTransactionQueueController
 * 
 * Tests cover:
 * - File persistence (save/load cycle)
 * - Queue and removed history interaction
 * - Full workflow scenarios
 * 
 * NOTE: Tests that require DapTaskRunner (like clearCurrentTransaction with
 * remaining queue items) need full application context and are in e2e tests.
 */
class DapTransactionQueueControllerIntegration : public QObject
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

    void init()
    {
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());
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

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test save and load queue persistence
    void test_saveAndLoadQueue()
    {
        QString walletAddr = "integration_wallet_1";
        QString commandName = "IntegrationCommand";
        QVariantMap params = {{"param1", "value1"}, {"param2", 123}};

        m_controller->addNewTransaction(commandName, params, walletAddr, "", "int_queue_hash_1");

        // Verify file was created
        QFile queueFile(m_tempDir.path() + "/DapTrQueue.bin");
        QVERIFY(queueFile.exists());

        // Reload controller and verify data persists
        DapTransactionQueueController::deleteTransactionController();
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());

        QVERIFY(m_controller->getQueue().contains(walletAddr));
        QCOMPARE(m_controller->getQueue().value(walletAddr).first().nameCommand, commandName);
    }

    // Test multiple transactions in queue
    void test_multipleTransactionsInQueue()
    {
        QString walletAddr = "multi_tx_wallet";

        m_controller->addNewTransaction("Command1", {}, walletAddr, "", "hash_1");
        m_controller->addNewTransaction("Command2", {}, walletAddr, "", "hash_2");
        m_controller->addNewTransaction("Command3", {}, walletAddr, "", "hash_3");

        QCOMPARE(m_controller->getQueue().value(walletAddr).size(), 3);
        QCOMPARE(m_controller->getQueue().value(walletAddr)[0].nameCommand, QString("Command1"));
        QCOMPARE(m_controller->getQueue().value(walletAddr)[1].nameCommand, QString("Command2"));
        QCOMPARE(m_controller->getQueue().value(walletAddr)[2].nameCommand, QString("Command3"));
    }

    // Test multiple wallets in queue
    void test_multipleWalletsInQueue()
    {
        m_controller->addNewTransaction("Cmd1", {}, "wallet_a", "", "hash_a");
        m_controller->addNewTransaction("Cmd2", {}, "wallet_b", "", "hash_b");
        m_controller->addNewTransaction("Cmd3", {}, "wallet_c", "", "hash_c");

        QCOMPARE(m_controller->getQueue().size(), 3);
        QVERIFY(m_controller->getQueue().contains("wallet_a"));
        QVERIFY(m_controller->getQueue().contains("wallet_b"));
        QVERIFY(m_controller->getQueue().contains("wallet_c"));
    }

    // Test getTransactionsInfo returns correct data
    void test_getTransactionsInfo()
    {
        QString walletAddr = "info_wallet";
        QVariantMap params = {
            {"amount", "1000"},
            {"tokenName", "TEST"},
            {"fee", "10"}
        };

        m_controller->addNewTransaction("TestCommand", params, walletAddr, "", "info_hash");

        auto info = m_controller->getTransactionsInfo(walletAddr);
        QCOMPARE(info.size(), 1);
    }
};

QTEST_APPLESS_MAIN(DapTransactionQueueControllerIntegration)
#include "DapTransactionQueueController_integration_test.moc"

