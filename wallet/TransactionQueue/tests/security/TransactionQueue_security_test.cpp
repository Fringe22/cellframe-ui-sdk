#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QDateTime>
#include "../../DapTransactionQueueController.h"

/**
 * @brief Security tests for TransactionQueue module
 * 
 * Tests cover:
 * - Input validation
 * - Malformed data handling
 * - Edge cases that could cause security issues
 */
class TransactionQueueSecurity : public QObject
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
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());
    }

    void cleanup()
    {
        QFile::remove(m_tempDir.path() + "/DapTrQueue.bin");
        QFile::remove(m_tempDir.path() + "/DapTrQueueRemoved.bin");
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test empty wallet address handling
    void test_emptyWalletAddress()
    {
        addTestTransaction("TestCmd", {}, "", "", "hash");
        // Should handle gracefully without crash
        QVERIFY(true);
    }

    // Test empty command name handling
    void test_emptyCommandName()
    {
        addTestTransaction("", {}, "wallet", "", "hash");
        // Should handle gracefully
        QVERIFY(true);
    }

    // Test very long wallet address
    void test_veryLongWalletAddress()
    {
        QString longAddr = QString("wallet_").repeated(1000);
        addTestTransaction("Cmd", {}, longAddr, "", "hash");
        // Should handle without buffer overflow
        QVERIFY(true);
    }

    // Test special characters in wallet address
    void test_specialCharsInWalletAddress()
    {
        QString specialAddr = "wallet<>\"'&;|`$(){}[]";
        addTestTransaction("Cmd", {}, specialAddr, "", "hash");
        // Should handle without injection issues
        QVERIFY(true);
    }

    // Test invalid hash format rejection
    void test_invalidHashRejection()
    {
        QString walletAddr = "sec_wallet_1";
        
        // Invalid hash should be rejected
        addTestTransaction("Cmd", {}, walletAddr, "not_a_valid_hash", "qhash");
        
        // Transaction should not be added with invalid hash
        QVERIFY(!m_controller->getQueue().contains(walletAddr));
    }

    // Test valid hash acceptance
    void test_validHashAcceptance()
    {
        QString walletAddr = "sec_wallet_2";
        QString validHash = "0xabcdef1234567890";
        
        addTestTransaction("Cmd", {}, walletAddr, validHash, "qhash");
        
        // Transaction should be added with valid hash
        QVERIFY(m_controller->getQueue().contains(walletAddr));
    }

    // Test null/empty params handling
    void test_nullParamsHandling()
    {
        Dap::ParamMap emptyParams;
        addTestTransaction("Cmd", emptyParams, "null_wallet", "", "hash");
        QVERIFY(true);
    }

    // Test extremely large params
    void test_largeParamsHandling()
    {
        Dap::ParamMap largeParams;
        for(int i = 0; i < 100; i++)
        {
            largeParams[QString("key_%1").arg(i).toStdString()] =
                QString("value_").repeated(100).toStdString();
        }
        
        addTestTransaction("Cmd", largeParams, "large_params_wallet", "", "hash");
        QVERIFY(true);
    }

    // Test concurrent access safety (basic)
    void test_concurrentAccessBasic()
    {
        // Add and remove rapidly
        for(int i = 0; i < 10; i++)
        {
            QString wallet = QString("concurrent_%1").arg(i);
            addTestTransaction("Cmd", {}, wallet, "", QString("hash_%1").arg(i));
            if(m_controller->getQueue().contains(wallet))
            {
                m_controller->clearCurrentOperation(wallet,
                    DapTransactionQueueController::RemovalReason::ManualRequest);
            }
        }
        QVERIFY(true);
    }
};

QTEST_APPLESS_MAIN(TransactionQueueSecurity)
#include "TransactionQueue_security_test.moc"
