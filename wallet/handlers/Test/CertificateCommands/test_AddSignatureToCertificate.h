#ifndef TEST_ADD_SIGNATURE_TO_CERTIFICATE_H
#define TEST_ADD_SIGNATURE_TO_CERTIFICATE_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../Certificate/AddSignatureToCertificateCommand.h"

/**
 * @brief Unit tests for AddSignatureToCertificateCommand
 * 
 * This test class validates the AddSignatureToCertificateCommand functionality.
 * Note: Command is currently not implemented, so tests validate error handling.
 */
class TestAddSignatureToCertificate : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testNotImplementedError();
    void testWeb3NotImplementedError();
    void testEmptyParameters();
    void testWithParameters();
    
    // Response format validation
    void testStandardResponseFormat();
    void testWeb3ResponseFormat();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    AddSignatureToCertificateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateNotImplementedError(const QJsonObject &response);
    void validateWeb3Response(const QJsonObject &response);
    
    AddSignatureToCertificateCommand* m_testCommand;
};

#endif // TEST_ADD_SIGNATURE_TO_CERTIFICATE_H
