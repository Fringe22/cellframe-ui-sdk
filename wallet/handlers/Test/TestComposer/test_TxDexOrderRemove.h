#ifndef TEST_TX_DEX_ORDER_REMOVE_H
#define TEST_TX_DEX_ORDER_REMOVE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxDexOrderRemove.h"

class TestTxDexOrderRemove : public DapComposerBaseTest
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
    DapTransactionTestWrapper<DapTxDexOrderRemove> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxDexOrderRemove>(serviceName);
    }
};

#endif // TEST_TX_DEX_ORDER_REMOVE_H 