#ifndef TEST_TX_SHARED_HOLD_H
#define TEST_TX_SHARED_HOLD_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "../../Transactions/Commands/DapTxSharedHold.h"

class TestTxSharedHold : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingToken();
    void testMissingAmount();
    void testMissingFee();
    void testMissingSignsMinimum();
    void testMissingPkeyHashes();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testInvalidNetwork();
    void testZeroValues();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxSharedHold> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxSharedHold>(serviceName);
    }
};

#endif // TEST_TX_SHARED_HOLD_H
