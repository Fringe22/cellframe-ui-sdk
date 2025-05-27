#ifndef TEST_TX_DEX_ORDER_CREATE_H
#define TEST_TX_DEX_ORDER_CREATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxDexOrderCreate.h"

class TestTxDexOrderCreate : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingTokenSell();
    void testMissingTokenBuy();
    void testMissingAmount();
    void testMissingRate();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxDexOrderCreate> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxDexOrderCreate>(serviceName);
    }
};

#endif // TEST_TX_DEX_ORDER_CREATE_H 