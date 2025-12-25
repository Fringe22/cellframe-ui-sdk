#ifndef TEST_GET_SRV_DEX_SLIPPAGE_COMMAND_H
#define TEST_GET_SRV_DEX_SLIPPAGE_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexSlippageCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexSlippageCommand
 */
class TestGetSrvDexSlippageCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicSlippage();
    void testSlippageBuySide();
    void testSlippageSellSide();
    void testWeb3Response();
    void testMissingValue();
    void testMissingSide();
    void testMissingUnit();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexSlippageCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexSlippageCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_SLIPPAGE_COMMAND_H













