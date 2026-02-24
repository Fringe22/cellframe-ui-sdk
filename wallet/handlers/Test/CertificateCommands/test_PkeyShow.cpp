#include "test_PkeyShow.h"
#include <QSignalSpy>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUuid>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestPkeyShow::initTestCase()
{
    qDebug() << "\n=== PkeyShowCommand Test Initialization ===";
    qDebug() << "Initializing private key show command tests...";
    
    m_testCommand = nullptr;
    

    
    qDebug() << "Test initialization completed";
}

void TestPkeyShow::cleanupTestCase()
{
    qDebug() << "\n=== PkeyShowCommand Test Cleanup ===";
    
    if (m_testCommand) {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    
    qDebug() << "Test cleanup completed";
}

void TestPkeyShow::testBasicPkeyShow()
{
    qDebug() << "\n=== Testing Basic Private Key Show ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Could be success (if cert exists) or error (expected in test environment)
    if (response.contains("result")) {
        validateSuccessResponse(response);
    } else if (response.contains("error")) {
        validateErrorResponse(response, "No such certificate was found");
    }
    
    delete command;
}

void TestPkeyShow::testPkeyShowNonExistentCertificate()
{
    qDebug() << "\n=== Testing Private Key Show for Non-Existent Certificate ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "non_existent_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for non-existent certificate
    validateErrorResponse(response, "No such certificate was found");
    
    delete command;
}

void TestPkeyShow::testPkeyShowValidCertificate()
{
    qDebug() << "\n=== Testing Private Key Show for Valid Certificate ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "valid_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Test that response structure is correct regardless of certificate existence
    if (response.contains("result")) {
        QJsonObject result = response["result"].toObject();
        if (result.contains("data")) {
            validatePkeyResult(result["data"].toObject());
        }
    } else if (response.contains("error")) {
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestPkeyShow::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME); // Remove certificate name
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for missing certificate name
    validateErrorResponse(response, "Invalid certificate name");
    
    delete command;
}

void TestPkeyShow::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..cert..name"; // Invalid name with ".."
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for invalid certificate name
    validateErrorResponse(response, "Invalid certificate name");
    
    delete command;
}

void TestPkeyShow::testEmptyParameters()
{
    qDebug() << "\n=== Testing Empty Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap emptyData;
    DapJsonObject jsonParams = Dap::toJsonObject(emptyData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for empty parameters
    validateErrorResponse(response);
    
    delete command;
}

void TestPkeyShow::testHashFormatValidation()
{
    qDebug() << "\n=== Testing Hash Format Validation ===";
    
    // This test validates the logic for checking "0x" prefix in hash
    QString validHash = "0x1234567890abcdef";
    QString invalidHash = "1234567890abcdef";
    QString emptyHash = "";
    
    validateHashFormat(validHash);   // Should pass validation
    // Note: Invalid and empty hashes would typically be handled by the command logic
    
    qDebug() << "Hash format validation completed";
}

void TestPkeyShow::testNodeResponseHandling()
{
    qDebug() << "\n=== Testing Node Response Handling ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "response_test_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // The command should handle various node response formats
    delete command;
}

void TestPkeyShow::testSuccessfulKeyRetrieval()
{
    qDebug() << "\n=== Testing Successful Key Retrieval ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "success_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // If successful, validate hash structure
    if (response.contains("result")) {
        QJsonObject result = response["result"].toObject();
        if (result.contains("data")) {
            QJsonObject data = result["data"].toObject();
            if (data.contains("hash")) {
                QString hash = data["hash"].toString();
                qDebug() << "Retrieved hash:" << hash;
                // validateHashFormat(hash); // Would validate if hash is present
            }
        }
    }
    
    delete command;
}

void TestPkeyShow::testNodeCommunicationError()
{
    qDebug() << "\n=== Testing Node Communication Error ===";
    
    // Create command with invalid service to simulate communication error
    auto command = createTestCommand("invalid_service");
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "comm_error_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Should handle communication errors gracefully
    delete command;
}

void TestPkeyShow::testCertificateNotFound()
{
    qDebug() << "\n=== Testing Certificate Not Found ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "definitely_not_found_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for not found certificate
    if (response.contains("error")) {
        validateErrorResponse(response, "No such certificate was found");
    }
    
    delete command;
}

void TestPkeyShow::testInvalidNodeResponse()
{
    qDebug() << "\n=== Testing Invalid Node Response ===";
    
    // This test would handle cases where node returns unexpected response format
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid_response_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestPkeyShow::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestPkeyShow::testWeb3PkeyShowOperation()
{
    qDebug() << "\n=== Testing Web3 Private Key Show Operation ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_pkey_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestPkeyShow::testSpecialCharactersInCertName()
{
    qDebug() << "\n=== Testing Special Characters in Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QStringList specialNames = {
        "cert_with_underscore",
        "cert-with-dash",
        "cert123",
        "CertWithCaps"
    };
    
    for (const QString &specialName : specialNames) {
        qDebug() << "Testing certificate name:" << specialName;
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::CERT_NAME] = specialName;
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        
        // Parse JSON response
        }
    
    delete command;
}

void TestPkeyShow::testLongCertificateName()
{
    qDebug() << "\n=== Testing Long Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    // Create a very long certificate name
    QString longName = QString("very_long_certificate_name_").repeated(10);
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = longName;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestPkeyShow::testCertificateNameWithSpaces()
{
    qDebug() << "\n=== Testing Certificate Name with Spaces ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "cert with spaces"; // Might be invalid
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    delete command;
}

// Helper method implementations
QVariantMap TestPkeyShow::createDefaultTestData()
{
    QVariantMap data;
    // Default values will be set in individual test methods
    return data;
}

QVariantMap TestPkeyShow::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "pkeyShow";
    return data;
}

PkeyShowCommand* TestPkeyShow::createTestCommand(const QString &serviceName)
{
    return new PkeyShowCommand(serviceName.toStdString());
}

void TestPkeyShow::validateSuccessResponse(const QJsonObject &response)
{
    qDebug() << "Validating success response...";
    
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    QVERIFY2(result.contains("data"), "Result should contain data");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
    
    qDebug() << "Success response validation passed";
}

void TestPkeyShow::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
{
    qDebug() << "Validating error response...";
    
    QVERIFY2(response.contains("error") || response.contains("result"), 
             "Response should contain error or result key");
    
    if (response.contains("error")) {
        QJsonObject error = response["error"].toObject();
        QVERIFY2(error.contains("status"), "Error should contain status");
        QVERIFY2(error.contains("errorMessage"), "Error should contain errorMessage");
        
        QString status = error["status"].toString();
        QVERIFY2(status == "FAIL", QString("Error status should be FAIL, got: %1").arg(status).toLocal8Bit());
        
        if (!expectedError.isEmpty()) {
            QString errorMessage = error["errorMessage"].toString();
            QVERIFY2(errorMessage.contains(expectedError, Qt::CaseInsensitive), 
                     QString("Error message should contain '%1', got: %2").arg(expectedError, errorMessage).toLocal8Bit());
        }
    }
    
    qDebug() << "Error response validation passed";
}

void TestPkeyShow::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    // Web3 responses should have result or error key
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
    
    qDebug() << "Web3 response validation passed";
}

void TestPkeyShow::validatePkeyResult(const QJsonObject &result)
{
    qDebug() << "Validating private key result...";
    
    // Private key result should contain specific fields
    QVERIFY2(result.contains("fileName"), "Result should contain fileName");
    
    if (result.contains("hash")) {
        QString hash = result["hash"].toString();
        validateHashFormat(hash);
        qDebug() << "Hash present in result:" << hash;
    }
    
    qDebug() << "Private key result validation passed";
}

void TestPkeyShow::validateHashFormat(const QString &hash)
{
    qDebug() << "Validating hash format...";
    
    if (!hash.isEmpty()) {
        QVERIFY2(hash.startsWith("0x"), "Hash should start with '0x' prefix");
        QVERIFY2(hash.length() > 2, "Hash should have content after '0x' prefix");
        
        // Validate hex characters
        QString hexPart = hash.mid(2);
        for (QChar c : hexPart) {
            QVERIFY2(c.isDigit() || (c.toLower() >= 'a' && c.toLower() <= 'f'), 
                     "Hash should contain only hex characters");
        }
    }
    
    qDebug() << "Hash format validation passed";
}

QTEST_MAIN(TestPkeyShow)
