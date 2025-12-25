#ifndef TEST_GET_SRV_DEX_MARKET_RATE_COMMAND_H
#define TEST_GET_SRV_DEX_MARKET_RATE_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexMarketRateCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexMarketRateCommand
 */
class TestGetSrvDexMarketRateCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicMarketRate();
    void testMarketRateWithTimeRange();
    void testMarketRateWithBucket();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexMarketRateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexMarketRateCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_MARKET_RATE_COMMAND_H













