#ifndef TEST_TX_SHARED_TAKE_H
#define TEST_TX_SHARED_TAKE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "../../Transactions/Commands/DapTxSharedTake.h"

class TestTxSharedTake : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingTxHash();
    void testMissingToAddress();
    void testMissingAmount();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testInvalidNetwork();
    void testZeroValues();
    void testInvalidTxHash();
    void testInvalidAddresses();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxSharedTake> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxSharedTake>(serviceName);
    }
};

#endif // TEST_TX_SHARED_TAKE_H
