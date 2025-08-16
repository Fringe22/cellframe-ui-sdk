#ifndef TEST_CREATE_CERTIFICATE_DIRECT_H
#define TEST_CREATE_CERTIFICATE_DIRECT_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "../../Certificate/CreateCertificateDirectCommand.h"

/**
 * @brief Unit tests for CreateCertificateDirectCommand
 * 
 * This test class validates the CreateCertificateDirectCommand functionality including:
 * - Direct certificate creation via SDK interface
 * - Parameter validation (certificate name, signature type, path)
 * - SDK integration and memory management
 * - Error handling for creation failures
 * - Web3 compatibility
 */
class TestCreateCertificateDirect : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicDirectCertificateCreation();
    void testCreateWithValidParameters();
    void testCreateInCustomDirectory();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testMissingSignatureType();
    void testInvalidSignatureType();
    void testMissingPath();
    void testEmptyParameters();
    
    // SDK interface tests
    void testSDKIntegration();
    void testMemoryManagement();
    void testCertificateFileCreation();
    
    // Error handling tests
    void testInvalidPath();
    void testExistingCertificate();
    void testCreationFailure();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3CreateOperation();
    
    // Edge cases
    void testDifferentSignatureTypes();
    void testSpecialCharactersInPath();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    CreateCertificateDirectCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validateCertificateData(const QJsonObject &certData);
    
    CreateCertificateDirectCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
};

#endif // TEST_CREATE_CERTIFICATE_DIRECT_H
