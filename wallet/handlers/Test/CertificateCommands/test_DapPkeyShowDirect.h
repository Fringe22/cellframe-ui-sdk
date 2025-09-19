#ifndef TEST_DAP_PKEY_SHOW_DIRECT_H
#define TEST_DAP_PKEY_SHOW_DIRECT_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../Certificate/DapPkeyShowDirectCommand.h"

/**
 * @brief Unit tests for DapPkeyShowDirectCommand
 */
class TestDapPkeyShowDirect : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicPkeyShowDirect();
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testEmptyParameters();
    void testWeb3Response();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapPkeyShowDirectCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    
    DapPkeyShowDirectCommand* m_testCommand;
};

#endif // TEST_DAP_PKEY_SHOW_DIRECT_H
