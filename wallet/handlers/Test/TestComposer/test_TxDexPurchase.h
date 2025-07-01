#ifndef TEST_TX_DEX_PURCHASE_H
#define TEST_TX_DEX_PURCHASE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxDexPurchase.h"

class TestTxDexPurchase : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingOrderHash();
    void testMissingAmount();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxDexPurchase> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxDexPurchase>(serviceName);
    }
};

#endif // TEST_TX_DEX_PURCHASE_H 