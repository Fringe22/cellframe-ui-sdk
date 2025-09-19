#ifndef TEST_TX_SHARED_REFILL_H
#define TEST_TX_SHARED_REFILL_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "../../Transactions/Commands/DapTxSharedRefill.h"

class TestTxSharedRefill : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingAmount();
    void testMissingFee();
    void testMissingTxHash();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testInvalidNetwork();
    void testZeroValues();
    void testInvalidTxHash();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxSharedRefill> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxSharedRefill>(serviceName);
    }
};

#endif // TEST_TX_SHARED_REFILL_H
