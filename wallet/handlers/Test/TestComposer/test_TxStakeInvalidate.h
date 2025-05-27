#ifndef TEST_TX_STAKE_INVALIDATE_H
#define TEST_TX_STAKE_INVALIDATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxStakeInvalidate.h"

class TestTxStakeInvalidate : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingTxHash();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxStakeInvalidate> createTestWrapper(const QString &serviceName = "test")
    {
        return DapTransactionTestWrapper<DapTxStakeInvalidate>(serviceName);
    }
};

#endif // TEST_TX_STAKE_INVALIDATE_H 
