#ifndef TEST_GET_SRV_DEX_PAIRS_COMMAND_H
#define TEST_GET_SRV_DEX_PAIRS_COMMAND_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexPairsCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexPairsCommand
 * 
 * This test class validates the DapGetSrvDexPairsCommand functionality including:
 * - Basic pairs list retrieval
 * - Parameter validation
 * - Error handling
 * - Web3 compatibility
 */
class TestGetSrvDexPairsCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicPairsList();
    void testEmptyParametersHandling();
    void testWeb3Response();
    
    // Parameter validation tests
    void testMissingNetwork();
    void testMissingNodeUrl();
    void testValidParameters();
    
    // Error handling tests
    void testInvalidNetworkName();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexPairsCommand* createTestCommand(const QString &serviceName = "test_service");
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = "");
    void validateWeb3Response(const QJsonObject &response);
    
    DapGetSrvDexPairsCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_PAIRS_COMMAND_H













