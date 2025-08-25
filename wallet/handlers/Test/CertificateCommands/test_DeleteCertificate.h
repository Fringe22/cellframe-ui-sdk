#ifndef TEST_DELETE_CERTIFICATE_H
#define TEST_DELETE_CERTIFICATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QTemporaryFile>

#include "../../Certificate/DeleteCertificateCommand.h"

/**
 * @brief Unit tests for DeleteCertificateCommand
 * 
 * This test class validates the DeleteCertificateCommand functionality including:
 * - Certificate deletion from valid paths
 * - Parameter validation (certificate name, file path)
 * - Error handling for non-existent files
 * - Permission and file system error handling
 * - Web3 compatibility
 */
class TestDeleteCertificate : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicCertificateDeletion();
    void testDeleteNonExistentCertificate();
    void testDeleteWithValidPath();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testMissingCertificatePath();
    void testEmptyParameters();
    
    // Error handling tests
    void testDeleteProtectedFile();
    void testInvalidFilePath();
    void testFileSystemErrors();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3DeleteOperation();
    
    // Edge cases
    void testDeleteAlreadyDeletedFile();
    void testSpecialCharactersInPath();
    void testLongFilePath();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DeleteCertificateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    QString createTestCertificateFile();
    QString createTestCertificateFileWithContent(const QString &content = "test certificate content");
    void removeTestFile(const QString &filePath);
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validateDeletionResult(const QJsonObject &result, const QString &expectedPath);
    
    DeleteCertificateCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
    QStringList m_createdFiles; // Track created files for cleanup
};

#endif // TEST_DELETE_CERTIFICATE_H
