#ifndef TEST_TX_SHARED_SIGN_H
#define TEST_TX_SHARED_SIGN_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "../../Transactions/Commands/DapTxSharedSign.h"

class TestTxSharedSign : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletNameAndCert();
    void testMissingWalletPath();
    void testMissingTxHash();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testInvalidNetwork();
    void testInvalidTxHash();
    
    // Special tests for wallet vs certificate logic
    void testWalletNameOnly();
    void testCertNameOnly();
    void testBothWalletAndCert();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test data with certificate instead of wallet
    QVariantMap createDefaultTestDataWithCert();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxSharedSign> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxSharedSign>(serviceName);
    }
};

#endif // TEST_TX_SHARED_SIGN_H
