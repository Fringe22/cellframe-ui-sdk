#ifndef TEST_TX_CREATE_H
#define TEST_TX_CREATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "../../Transactions/Commands/DapTxCreate.h"

class TestTxCreate : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingDestinationAddress();
    void testMissingAmount();
    void testMissingToken();
    void testBridgeTransactionWithTokenIn();
    void testBridgeTransactionWithTokenNative();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testInvalidNetwork();     // New test for invalid network name
    void testZeroValues();         // New test for zero and edge values

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxCreate> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxCreate>(serviceName);
    }
};

#endif // TEST_TX_CREATE_H
