#include <QtTest/QtTest>
#include <QElapsedTimer>
#include <QVariantMap>
#include "DapTxCreate.h"
#include "Helpers/CommandKeys.h"

/**
 * @brief Performance tests for Transaction Composers
 * 
 * Tests composer instantiation and parameter processing performance
 */
class TxComposersPerformance : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        qDebug() << "=== Transaction Composers Performance Tests ===";
    }

    void test_instantiation_performance()
    {
        const int iterations = 100;
        QElapsedTimer timer;
        timer.start();
        
        for(int i = 0; i < iterations; i++)
        {
            DapTxCreate txCreate(QString("service_%1").arg(i).toStdString());
        }
        
        qint64 elapsed = timer.elapsed();
        qDebug() << "Created" << iterations << "DapTxCreate instances in" << elapsed << "ms";
        
        // Should complete in reasonable time (< 1 second)
        QVERIFY(elapsed < 1000);
    }

    void test_parameterMap_creation_performance()
    {
        const int iterations = 1000;
        QElapsedTimer timer;
        timer.start();
        
        for(int i = 0; i < iterations; i++)
        {
            QVariantMap params;
            params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
            params[Dap::KeysParam::WALLET_ADDRESS] = "test_wallet";
            params[Dap::KeysParam::ADDR_TO] = "test_addr";
            params[Dap::KeysParam::AMOUNT] = QString::number(i);
            params[Dap::KeysParam::TOKEN_TICKER] = "CELL";
            params[Dap::KeysParam::FEE] = "1000000000000000";
        }
        
        qint64 elapsed = timer.elapsed();
        qDebug() << "Created" << iterations << "parameter maps in" << elapsed << "ms";
        
        QVERIFY(elapsed < 500);
    }

    void test_largeParameterMap_performance()
    {
        QElapsedTimer timer;
        timer.start();
        
        QVariantMap params;
        for(int i = 0; i < 100; i++)
        {
            params[QString("key_%1").arg(i)] = QString("value_%1").arg(i);
        }
        
        qint64 elapsed = timer.elapsed();
        qDebug() << "Created large parameter map with 100 entries in" << elapsed << "ms";
        
        QVERIFY(elapsed < 100);
    }
};

QTEST_APPLESS_MAIN(TxComposersPerformance)
#include "TxComposers_performance_test.moc"
