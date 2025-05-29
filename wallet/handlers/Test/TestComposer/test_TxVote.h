#ifndef TEST_TX_VOTE_H
#define TEST_TX_VOTE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxVote.h"

class TestTxVote : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingHash();
    void testMissingOptionIndex();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxVote> createTestWrapper(const QString &serviceName = "test") {
        return DapTransactionTestWrapper<DapTxVote>(serviceName);
    }
};

#endif // TEST_TX_VOTE_H 
