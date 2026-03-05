#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "../../DapTransactionQueueController.h"

/**
 * @brief Fixture tests for TransactionQueue module
 * 
 * Tests cover:
 * - Loading from predefined test fixtures
 * - Data format compatibility
 * - Migration scenarios
 */
class TransactionQueueFixtures : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;
    QTemporaryDir m_tempDir;

    void createQueueFixture(const QString& path, const QJsonArray& data)
    {
        QFile file(path);
        if(file.open(QIODevice::WriteOnly))
        {
            file.write(QJsonDocument(data).toJson());
            file.close();
        }
    }

private slots:
    void initTestCase()
    {
        QVERIFY(m_tempDir.isValid());
    }

    void init()
    {
        m_controller = DapTransactionQueueController::getTransactionController();
    }

    void cleanup()
    {
        QFile::remove(m_tempDir.path() + "/DapTrQueue.bin");
        QFile::remove(m_tempDir.path() + "/DapTrQueueRemoved.bin");
        DapTransactionQueueController::deleteTransactionController();
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test loading empty queue fixture
    void test_loadEmptyQueueFixture()
    {
        QJsonArray emptyQueue;
        createQueueFixture(m_tempDir.path() + "/DapTrQueue.bin", emptyQueue);

        m_controller->setPathToSaves(m_tempDir.path());

        QVERIFY(m_controller->getQueue().isEmpty());
    }

    // Test loading single transaction fixture
    void test_loadSingleTransactionFixture()
    {
        QJsonArray queue;
        QJsonObject wallet;
        wallet["key"] = "fixture_wallet_1";
        
        QJsonArray transactions;
        QJsonObject tx;
        tx["hash"] = "";
        tx["nameCommand"] = "FixtureCommand";
        tx["time"] = 1700000000;
        tx["hashQueueKey"] = "fixture_queue_hash";
        tx["paramCommand"] = QJsonObject();
        transactions.append(tx);
        
        wallet["value"] = transactions;
        queue.append(wallet);

        createQueueFixture(m_tempDir.path() + "/DapTrQueue.bin", queue);

        m_controller->setPathToSaves(m_tempDir.path());

        QVERIFY(m_controller->getQueue().contains("fixture_wallet_1"));
        // OperationContext uses commandName (std::string), compare via QString conversion
        QCOMPARE(QString::fromStdString(
                     m_controller->getQueue().value("fixture_wallet_1").first().commandName),
                 QString("FixtureCommand"));
    }

    // Test loading multiple wallets fixture
    void test_loadMultipleWalletsFixture()
    {
        QJsonArray queue;
        
        for(int i = 0; i < 3; i++)
        {
            QJsonObject wallet;
            wallet["key"] = QString("multi_fixture_wallet_%1").arg(i);
            
            QJsonArray transactions;
            QJsonObject tx;
            tx["hash"] = "";
            tx["nameCommand"] = QString("Command_%1").arg(i);
            tx["time"] = 1700000000 + i;
            tx["hashQueueKey"] = QString("hash_%1").arg(i);
            tx["paramCommand"] = QJsonObject();
            transactions.append(tx);
            
            wallet["value"] = transactions;
            queue.append(wallet);
        }

        createQueueFixture(m_tempDir.path() + "/DapTrQueue.bin", queue);

        m_controller->setPathToSaves(m_tempDir.path());

        QCOMPARE(m_controller->getQueue().size(), 3);
    }

    // Test loading fixture with complex params
    void test_loadComplexParamsFixture()
    {
        QJsonArray queue;
        QJsonObject wallet;
        wallet["key"] = "complex_params_wallet";
        
        QJsonArray transactions;
        QJsonObject tx;
        tx["hash"] = "0xabcdef";
        tx["nameCommand"] = "ComplexCommand";
        tx["time"] = 1700000000;
        tx["hashQueueKey"] = "complex_hash";
        
        QJsonObject params;
        params["amount"] = "1000000000";
        params["tokenName"] = "CELL";
        params["network"] = "Backbone";
        params["nested"] = QJsonObject({{"key", "value"}});
        tx["paramCommand"] = params;
        
        transactions.append(tx);
        wallet["value"] = transactions;
        queue.append(wallet);

        createQueueFixture(m_tempDir.path() + "/DapTrQueue.bin", queue);

        m_controller->setPathToSaves(m_tempDir.path());

        QVERIFY(m_controller->getQueue().contains("complex_params_wallet"));
    }
};

QTEST_APPLESS_MAIN(TransactionQueueFixtures)
#include "TransactionQueue_fixtures_test.moc"
