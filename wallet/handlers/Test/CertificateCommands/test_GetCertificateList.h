#ifndef TEST_GET_CERTIFICATE_LIST_H
#define TEST_GET_CERTIFICATE_LIST_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../Certificate/GetCertificateListCommand.h"

/**
 * @brief Unit tests for GetCertificateListCommand
 * 
 * This test class validates the GetCertificateListCommand functionality including:
 * - Basic certificate list retrieval
 * - Parameter validation
 * - Error handling
 * - Web3 compatibility
 */
class TestGetCertificateList : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicCertificateList();
    void testEmptyParametersHandling();
    void testWeb3Response();
    
    // Parameter validation tests
    void testInvalidParameters();
    void testCustomPathsParameter();
    
    // Error handling tests
    void testServiceConnectionError();
    void testInvalidServiceName();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    GetCertificateListCommand* createTestCommand(const QString &serviceName = "test_service");
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response);
    void validateWeb3Response(const QJsonObject &response);
    
    GetCertificateListCommand* m_testCommand;
};

#endif // TEST_GET_CERTIFICATE_LIST_H
