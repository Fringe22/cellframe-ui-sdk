#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QElapsedTimer>
#include "../../DapTransactionQueueController.h"

/**
 * @brief Performance tests for TransactionQueue module
 * 
 * Tests cover:
 * - Queue operations performance
 * - Serialization performance
 * - Large dataset handling
 */
class TransactionQueuePerformance : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;
    QTemporaryDir m_tempDir;
    
    // Helper to create an operation context for testing
    OperationContext makeOperation(
        const QString& commandName,
        const Dap::ParamMap& params,
        const QString& walletAddress,
        const QString& queueHash)
    {
        OperationContext op;
        op.commandName = commandName.toStdString();
        op.bootstrapParams = params;
        op.effectiveParams = params;
        op.walletAddress = walletAddress.toStdString();
        op.queueHash = queueHash.toStdString();
        op.createdAt = QDateTime::currentSecsSinceEpoch();
        return op;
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
        // Recreate controller for clean state
        DapTransactionQueueController::deleteTransactionController();
        m_controller = DapTransactionQueueController::getTransactionController();
        m_controller->setPathToSaves(m_tempDir.path());
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test adding many transactions performance
    void test_addManyTransactions()
    {
        const int count = 100;
        QElapsedTimer timer;
        timer.start();

        for(int i = 0; i < count; i++)
        {
            auto op = makeOperation(
                QString("PerfCmd_%1").arg(i),
                {{"index", QString::number(i).toStdString()}},
                QString("perf_wallet_%1").arg(i % 10),
                QString("perf_hash_%1").arg(i)
            );
            m_controller->addOperation(op);
        }

        qint64 elapsed = timer.elapsed();
        qDebug() << "Adding" << count << "transactions took" << elapsed << "ms";

        // Should complete in reasonable time (< 5 seconds)
        QVERIFY(elapsed < 5000);
    }

    // Test OperationContext serialization performance
    void test_serializationPerformance()
    {
        const int count = 1000;
        QElapsedTimer timer;
        timer.start();

        for(int i = 0; i < count; i++)
        {
            OperationContext ctx;
            ctx.effectiveParams = {{"amount", QString::number(i * 100).toStdString()}};
            ctx.commandName = "TestCommand";
            ctx.queueHash = QString("hash_%1").arg(i).toStdString();
            ctx.sessionId = "test_session";

            // Serialize and deserialize
            std::string json = ctx.toJsonString();
            OperationContext restored = OperationContext::fromJsonString(json);
            Q_UNUSED(restored);
        }

        qint64 elapsed = timer.elapsed();
        qDebug() << "Serializing/deserializing" << count << "contexts took" << elapsed << "ms";

        // Should be fast (< 1 second)
        QVERIFY(elapsed < 1000);
    }

    // Test queue lookup performance
    void test_queueLookupPerformance()
    {
        // Add transactions to multiple wallets
        for(int i = 0; i < 50; i++)
        {
            auto op = makeOperation(
                "LookupCmd",
                {},
                QString("lookup_wallet_%1").arg(i),
                QString("lookup_hash_%1").arg(i)
            );
            m_controller->addOperation(op);
        }

        QElapsedTimer timer;
        timer.start();

        const int lookups = 1000;
        for(int i = 0; i < lookups; i++)
        {
            QString wallet = QString("lookup_wallet_%1").arg(i % 50);
            m_controller->isReady(wallet);
            m_controller->getQueue().contains(wallet);
        }

        qint64 elapsed = timer.elapsed();
        qDebug() << lookups << "lookups took" << elapsed << "ms";

        QVERIFY(elapsed < 500);
    }
};

QTEST_APPLESS_MAIN(TransactionQueuePerformance)
#include "TransactionQueue_performance_test.moc"
