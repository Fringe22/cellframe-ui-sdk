#ifndef TEST_GET_SRV_DEX_TVL_COMMAND_H
#define TEST_GET_SRV_DEX_TVL_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexTvlCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexTvlCommand
 */
class TestGetSrvDexTvlCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicTvl();
    void testWeb3Response();
    void testMissingToken();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexTvlCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexTvlCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_TVL_COMMAND_H













