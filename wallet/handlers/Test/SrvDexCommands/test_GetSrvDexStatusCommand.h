#ifndef TEST_GET_SRV_DEX_STATUS_COMMAND_H
#define TEST_GET_SRV_DEX_STATUS_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexStatusCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexStatusCommand
 */
class TestGetSrvDexStatusCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicStatus();
    void testStatusWithSeller();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexStatusCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexStatusCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_STATUS_COMMAND_H













