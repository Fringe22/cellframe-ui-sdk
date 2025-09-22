#ifndef TEST_PKEY_SHOW_H
#define TEST_PKEY_SHOW_H

#include <QTest>
#include <QObject>
#include <QSignalSpy>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../Certificate/PkeyShowCommand.h"

/**
 * @brief Unit tests for PkeyShowCommand
 * 
 * This test class validates the PkeyShowCommand functionality including:
 * - Private key hash retrieval for valid certificates
 * - Parameter validation (certificate name)
 * - Error handling for non-existent certificates
 * - Node communication and response parsing
 * - Hash format validation (0x prefix)
 * - Web3 compatibility
 */
class TestPkeyShow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Basic functionality tests
    void testBasicPkeyShow();
    void testPkeyShowNonExistentCertificate();
    void testPkeyShowValidCertificate();
    
    // Parameter validation tests
    void testMissingCertificateName();
    void testInvalidCertificateName();
    void testEmptyParameters();
    
    // Response validation tests
    void testHashFormatValidation();
    void testNodeResponseHandling();
    void testSuccessfulKeyRetrieval();
    
    // Error handling tests
    void testNodeCommunicationError();
    void testCertificateNotFound();
    void testInvalidNodeResponse();
    
    // Web3 compatibility tests
    void testWeb3Response();
    void testWeb3PkeyShowOperation();
    
    // Edge cases
    void testSpecialCharactersInCertName();
    void testLongCertificateName();
    void testCertificateNameWithSpaces();

private:
    // Helper methods
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    PkeyShowCommand* createTestCommand(const QString &serviceName = "test_service");
    
    void validateSuccessResponse(const QJsonObject &response);
    void validateErrorResponse(const QJsonObject &response, const QString &expectedError = QString());
    void validateWeb3Response(const QJsonObject &response);
    void validatePkeyResult(const QJsonObject &result);
    void validateHashFormat(const QString &hash);
    
    PkeyShowCommand* m_testCommand;
};

#endif // TEST_PKEY_SHOW_H
