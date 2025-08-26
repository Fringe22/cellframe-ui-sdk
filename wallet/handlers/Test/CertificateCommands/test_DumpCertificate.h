#ifndef TEST_DUMP_CERTIFICATE_H
#define TEST_DUMP_CERTIFICATE_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTemporaryDir>

#include "../../Certificate/DumpCertificateCommand.h"

/**
 * @brief Unit tests for DumpCertificateCommand
 * 
 * This test class validates the DumpCertificateCommand functionality including:
 * - Certificate information dumping from various paths
 * - Parameter validation (certificate name, path, category)
 * - Certificate metadata extraction
 * - Path resolution for different certificate categories
 * - Error handling for non-existent certificates
 * - Web3 compatibility
 */
class TestDumpCertificate : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicCertificateDump();
    void testDumpNonExistentCertificate();
    void testDumpWithValidPath();
    void testDumpWithCertificatePath();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testEmptyParameters();
    
    // Category and path resolution tests
    void testPrivateCertificateCategory();
    void testUserCertificateCategory();
    void testShareCertificateCategory();
    void testPathResolutionWithoutCategory();
    void testPathResolutionWithCustomPath();
    
    // Certificate information validation tests
    void testCertificateInfoStructure();
    void testMetadataExtraction();
    void testCertificateKeyInformation();
    
    // Error handling tests
    void testInvalidCertificatePath();
    void testCorruptedCertificateFile();
    void testPermissionErrors();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3DumpOperation();
    
    // Edge cases
    void testCertificateWithNoMetadata();
    void testCertificateWithLargeMetadata();
    void testSpecialCharactersInCertName();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    QVariantMap createCategoryTestData(const QString &category);
    DumpCertificateCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validateCertificateInfo(const QJsonObject &certInfo);
    void validateMetadata(const QJsonArray &metadata);
    void validateCertificateKeys(const QJsonObject &certInfo);
    
    QString createMockCertificatePath(const QString &certName);
    
    DumpCertificateCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
};

#endif // TEST_DUMP_CERTIFICATE_H
