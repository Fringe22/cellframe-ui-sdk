#ifndef TEST_GET_SRV_DEX_HISTORY_COMMAND_H
#define TEST_GET_SRV_DEX_HISTORY_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexHistoryCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexHistoryCommand
 */
class TestGetSrvDexHistoryCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicHistory();
    void testHistoryWithTimeRange();
    void testHistoryWithBucket();
    void testHistoryWithSeller();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexHistoryCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexHistoryCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_HISTORY_COMMAND_H













