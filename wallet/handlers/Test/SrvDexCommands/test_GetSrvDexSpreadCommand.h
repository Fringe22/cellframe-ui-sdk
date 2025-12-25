#ifndef TEST_GET_SRV_DEX_SPREAD_COMMAND_H
#define TEST_GET_SRV_DEX_SPREAD_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexSpreadCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexSpreadCommand
 */
class TestGetSrvDexSpreadCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicSpread();
    void testSpreadVerbose();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexSpreadCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexSpreadCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_SPREAD_COMMAND_H













