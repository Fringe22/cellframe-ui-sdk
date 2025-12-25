#ifndef TEST_GET_SRV_DEX_ORDERS_COMMAND_H
#define TEST_GET_SRV_DEX_ORDERS_COMMAND_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexOrdersCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexOrdersCommand
 */
class TestGetSrvDexOrdersCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicOrdersList();
    void testOrdersWithSeller();
    void testWeb3Response();
    
    // Parameter validation tests
    void testMissingNetwork();
    void testMissingPair();
    void testMissingNodeUrl();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexOrdersCommand* createTestCommand(const QString &serviceName = "test_service");
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = "");
    
    DapGetSrvDexOrdersCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_ORDERS_COMMAND_H













