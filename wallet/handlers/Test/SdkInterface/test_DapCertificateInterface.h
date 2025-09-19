#ifndef TEST_DAP_CERTIFICATE_INTERFACE_H
#define TEST_DAP_CERTIFICATE_INTERFACE_H

#include <QTest>
#include <QObject>
#include <QTemporaryDir>
#include <QFileInfo>

#include "DapCertificateInterface.h"

/**
 * @brief Unit tests for DapCertificateInterface
 * 
 * This test class validates the DapCertificateInterface functionality including:
 * - Certificate creation and loading
 * - Metadata operations
 * - Public key operations
 * - Access key type detection
 * - File path validation
 * - Error handling and edge cases
 */
class TestDapCertificateInterface : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Certificate creation tests
    void testCreateCertificate();
    void testCreateCertificateWithInvalidName();
    void testCreateCertificateWithDifferentKeyTypes();
    
    // Certificate loading tests
    void testLoadCertificateFromFile();
    void testLoadCertificateWithInvalidPath();
    void testLoadNonExistentCertificate();
    
    // Metadata tests
    void testAddMetadata();
    void testAddMetadataWithDifferentTypes();
    void testAddMetadataToNullCertificate();
    
    // Public key tests
    void testGetPublicKey();
    void testGetPublicKeyFromPath();
    void testGetPublicKeyWithDifferentFormats();
    void testGetPublicKeyFromInvalidCertificate();
    
    // Access key type tests
    void testGetAccessKeyType();
    void testGetAccessKeyTypeWithInvalidPath();
    
    // Utility function tests
    void testIsFilePath();
    void testGetSupportedSignatureTypes();
    void testIsValidCertificateName();
    void testIsValidDirectoryPath();
    
    // Public certificate creation tests
    void testCreatePublicCertificateFromCertificate();
    void testCreatePublicCertificateFromNullCertificate();
    
    // Error handling and edge cases
    void testSaveCertificateToInvalidPath();
    void testOperationsWithNullCertificate();
    void testMemoryManagement();

private:
    // Helper methods
    QString createTestCertificateName();
    QString createTestFilePath(const QString &filename);
    DapCertificateInterface::MetadataMap createTestMetadata();
    void validateOperationResult(const DapCertificateInterface::OperationResult &result, bool expectedSuccess);
    void validateCertificateResult(const DapCertificateInterface::CertificateResult &result, bool expectedSuccess);
    void cleanupTestFiles();
    
    QTemporaryDir* m_tempDir;
    QStringList m_createdFiles;
};

#endif // TEST_DAP_CERTIFICATE_INTERFACE_H
