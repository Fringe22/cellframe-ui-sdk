#ifndef TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_H
#define TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

#include "../../Certificate/ExportPublicCertificateToFileCommand.h"

/**
 * @brief Unit tests for ExportPublicCertificateToFileCommand
 */
class TestExportPublicCertificateToFile : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicExportToFile();
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testEmptyParameters();
    void testWeb3Response();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    ExportPublicCertificateToFileCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    
    ExportPublicCertificateToFileCommand* m_testCommand;
    QTemporaryDir* m_tempDir;
};

#endif // TEST_EXPORT_PUBLIC_CERTIFICATE_TO_FILE_H
