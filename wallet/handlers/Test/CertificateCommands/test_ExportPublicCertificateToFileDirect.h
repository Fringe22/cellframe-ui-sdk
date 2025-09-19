#ifndef TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_DIRECT_H
#define TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_DIRECT_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "../../Certificate/ExportPublicCertificateToFileDirectCommand.h"

/**
 * @brief Unit tests for ExportPublicCertificateToFileDirectCommand
 * 
 * This test class validates the ExportPublicCertificateToFileDirectCommand functionality including:
 * - Direct export of public certificates from private certificates
 * - Parameter validation (certificate name, source path, destination path)
 * - File system operations and path handling
 * - SDK interface interaction for certificate processing
 * - Error handling for missing files and invalid paths
 * - Memory management (per memory ID: 6095258)
 * - Web3 compatibility
 */
class TestExportPublicCertificateToFileDirect : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicPublicCertificateExport();
    void testExportNonExistentCertificate();
    void testExportWithValidPaths();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testMissingSourcePath();
    void testMissingDestinationPath();
    void testEmptyParameters();
    
    // Path and file system tests
    void testInvalidSourcePath();
    void testInvalidDestinationPath();
    void testDirectoryCreation();
    void testFilePermissions();
    void testPathResolution();
    
    // Certificate processing tests
    void testPublicCertificateGeneration();
    void testCertificateNamingConvention();
    void testAccessKeyTypeDetection();
    void testCertificateMetadataHandling();
    
    // Error handling tests
    void testSourceFileNotFound();
    void testDestinationDirectoryCreationFailure();
    void testSDKInterfaceErrors();
    void testMemoryManagementErrors();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3ExportOperation();
    
    // Edge cases and regression tests
    void testExportToExistingFile();
    void testLongFilePaths();
    void testSpecialCharactersInPaths();
    void testMemoryLeakPrevention(); // Per memory ID: 6095258

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    ExportPublicCertificateToFileDirectCommand* createTestCommand(const QString &serviceName = "test_service");
    
    QString createMockCertificateFile(const QString &certName);
    QString createTestSourcePath(const QString &certName);
    QString getTestDestinationPath();
    void validateExportResult(const QJsonObject &result);
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validateCertificateData(const QJsonObject &certData);
    
    ExportPublicCertificateToFileDirectCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
    QStringList m_createdFiles; // Track created files for cleanup
};

#endif // TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_DIRECT_H
