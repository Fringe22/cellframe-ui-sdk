#ifndef TEST_COPY_CERTIFICATE_H
#define TEST_COPY_CERTIFICATE_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "../../Certificate/CopyCertificateCommand.h"

/**
 * @brief Unit tests for CopyCertificateCommand
 * 
 * This test class validates the CopyCertificateCommand functionality including:
 * - Certificate copying operations
 * - Parameter validation (certificate names, paths)
 * - File system operations and directory creation
 * - Error handling for missing files and invalid paths
 * - Web3 compatibility
 */
class TestCopyCertificate : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicCertificateCopy();
    void testCopyNonExistentCertificate();
    void testCopyWithValidPaths();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testMissingNewCertificateName();
    void testEmptyParameters();
    
    // File system tests
    void testDirectoryCreation();
    void testFilePermissions();
    void testCopyToExistingFile();
    void testInvalidDestinationPath();
    
    // Error handling tests
    void testSourceFileNotFound();
    void testDestinationDirectoryCreationFailure();
    void testCopyOperationFailure();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3CopyOperation();
    
    // Edge cases
    void testSpecialCharactersInNames();
    void testLongCertificateNames();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    CopyCertificateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    QString createMockCertificateFile(const QString &certName);
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    
    CopyCertificateCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
    QStringList m_createdFiles;
};

#endif // TEST_COPY_CERTIFICATE_H
