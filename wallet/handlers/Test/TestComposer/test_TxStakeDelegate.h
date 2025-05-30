#ifndef TEST_TX_STAKE_DELEGATE_H
#define TEST_TX_STAKE_DELEGATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxStakeDelegate.h"

class TestTxStakeDelegate : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingCertificate();
    void testMissingValue();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxStakeDelegate> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxStakeDelegate>(serviceName);
    }
};

#endif // TEST_TX_STAKE_DELEGATE_H 
