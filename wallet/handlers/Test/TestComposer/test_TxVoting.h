#ifndef TEST_TX_VOTING_H
#define TEST_TX_VOTING_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include "DapComposerBaseTest.h"
#include "DapTxCreateTestWrapper.h"
#include "Transactions/Commands/DapTxVoting.h"

class TestTxVoting : public DapComposerBaseTest
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    
    // Test methods for missing arguments validation
    void testMissingNetwork();
    void testMissingWalletAddress();
    void testMissingQuestion();
    void testMissingVoteOptions();
    void testMissingFee();
    void testMissingNodeUrl();
    void testInvalidNodeUrl();
    void testOptionalParameters();  // Test expire and maxVotesCount
    void testBooleanFlags();       // Test delegatedKeyRequired and voteChangingAllowed

private:
    // Helper method to create test data with all valid default values
    QVariantMap createDefaultTestData();
    
    // Helper method to create test wrapper instance
    DapTransactionTestWrapper<DapTxVoting> createTestWrapper(const QString &serviceName = "test")
    {
        return DapTransactionTestWrapper<DapTxVoting>(serviceName);
    }
};

#endif // TEST_TX_VOTING_H 
