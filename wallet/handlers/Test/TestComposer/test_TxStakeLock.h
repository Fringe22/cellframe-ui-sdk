#ifndef TEST_TX_STAKE_LOCK_H
#define TEST_TX_STAKE_LOCK_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxStakeLock.h"

class TestTxStakeLock : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingTicker();
    void testMissingValue();
    void testMissingTimeStaking();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxStakeLock> createTestWrapper(const QString &serviceName = "test")
    {
        return DapTransactionTestWrapper<DapTxStakeLock>(serviceName);
    }
};

#endif // TEST_TX_STAKE_LOCK_H 
