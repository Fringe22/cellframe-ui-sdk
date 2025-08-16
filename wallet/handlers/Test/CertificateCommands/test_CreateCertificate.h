#ifndef TEST_CREATE_CERTIFICATE_H
#define TEST_CREATE_CERTIFICATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "../../Certificate/CreateCertificateCommand.h"

/**
 * @brief Unit tests for CreateCertificateCommand
 * 
 * This test class validates the CreateCertificateCommand functionality including:
 * - Certificate creation with different signature types
 * - Parameter validation (certificate name, signature type)
 * - Metadata handling
 * - Error conditions (duplicate names, invalid parameters)
 * - Web3 compatibility
 */
class TestCreateCertificate : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicCertificateCreation();
    void testCertificateCreationWithMetadata();
    void testSupportedSignatureTypes();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testMissingSignatureType();
    void testInvalidCertificateName();
    void testInvalidSignatureType();
    void testEmptyParameters();
    
    // Edge cases and error conditions
    void testDuplicateCertificateName();
    void testSpecialCharactersInName();
    void testLongCertificateName();
    void testMetadataHandling();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3WithMetadata();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    QVariantMap createTestDataWithMetadata();
    CreateCertificateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validateCertificateData(const QJsonObject &certData);
    
    QString generateUniqueCertName();
    void cleanupTestCertificates();
    
    CreateCertificateCommand* m_testCommand;
    QStringList m_createdCertificates; // Track created certificates for cleanup
    QTemporaryDir* m_tempDir;
};

#endif // TEST_CREATE_CERTIFICATE_H
