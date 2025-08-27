#ifndef TEST_EXPORT_PUBLIC_CERTIFICATE_TO_MEMPOOL_H
#define TEST_EXPORT_PUBLIC_CERTIFICATE_TO_MEMPOOL_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../Certificate/ExportPublicCertificateToMempoolCommand.h"

/**
 * @brief Unit tests for ExportPublicCertificateToMempoolCommand
 */
class TestExportPublicCertificateToMempool : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicExportToMempool();
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testMissingNetwork();
    void testEmptyParameters();
    void testWeb3Response();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    ExportPublicCertificateToMempoolCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    
    ExportPublicCertificateToMempoolCommand* m_testCommand;
};

#endif // TEST_EXPORT_PUBLIC_CERTIFICATE_TO_MEMPOOL_H
