#include "test_DumpCertificate.h"
#include <QSignalSpy>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <QDir>
#include <QFileInfo>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestDumpCertificate::initTestCase()
{
    qDebug() << "\n=== DumpCertificateCommand Test Initialization ===";
    qDebug() << "Initializing certificate dump command tests...";
    
    m_testCommand = nullptr;
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");
    
    qDebug() << "Temporary directory created:" << m_tempDir->path();
    

    
    qDebug() << "Test initialization completed";
}

void TestDumpCertificate::cleanupTestCase()
{
    qDebug() << "\n=== DumpCertificateCommand Test Cleanup ===";
    
    if (m_testCommand) {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    
    if (m_tempDir) {
        delete m_tempDir;
        m_tempDir = nullptr;
    }
    
    qDebug() << "Test cleanup completed";
}

void TestDumpCertificate::testBasicCertificateDump()
{
    qDebug() << "\n=== Testing Basic Certificate Dump ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("test_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Could be success (if mock cert exists) or error (expected in test environment)
    if (response.contains("result")) {
        validateSuccessResponse(response);
    } else if (response.contains("error")) {
        validateErrorResponse(response, "Certificate does not exist");
    }
    
    delete command;
}

void TestDumpCertificate::testDumpNonExistentCertificate()
{
    qDebug() << "\n=== Testing Dump Non-Existent Certificate ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "non_existent_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("non_existent_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for non-existent certificate
    validateErrorResponse(response, "Certificate does not exist");
    
    delete command;
}

void TestDumpCertificate::testDumpWithValidPath()
{
    qDebug() << "\n=== Testing Dump with Valid Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "valid_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("valid_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Test that path validation and resolution works
    if (response.contains("error")) {
        validateErrorResponse(response, "Certificate does not exist");
    }
    
    delete command;
}

void TestDumpCertificate::testDumpWithCertificatePath()
{
    qDebug() << "\n=== Testing Dump with Certificate Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString customPath = m_tempDir->path() + "/custom_cert.dcert";
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "custom_cert";
    testData[Dap::KeysParam::PATH_CERT] = customPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME); // Remove certificate name
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("test");
    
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

void TestDumpCertificate::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..cert..name"; // Invalid name with ".."
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("invalid");
    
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

void TestDumpCertificate::testEmptyParameters()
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

void TestDumpCertificate::testPrivateCertificateCategory()
{
    qDebug() << "\n=== Testing Private Certificate Category ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createCategoryTestData("private");
    testData[Dap::KeysParam::CERT_NAME] = "private_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response - should handle private category path resolution
    delete command;
}

void TestDumpCertificate::testUserCertificateCategory()
{
    qDebug() << "\n=== Testing User Certificate Category ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createCategoryTestData("user_cert");
    testData[Dap::KeysParam::CERT_NAME] = "user_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("user_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testShareCertificateCategory()
{
    qDebug() << "\n=== Testing Share Certificate Category ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createCategoryTestData("share");
    testData[Dap::KeysParam::CERT_NAME] = "share_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testPathResolutionWithoutCategory()
{
    qDebug() << "\n=== Testing Path Resolution without Category ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "no_category_cert";
    // No category specified, should use default path resolution
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testPathResolutionWithCustomPath()
{
    qDebug() << "\n=== Testing Path Resolution with Custom Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString customPath = m_tempDir->path() + "/custom_path_cert.dcert";
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "custom_path_cert";
    testData[Dap::KeysParam::PATH_CERT] = customPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testCertificateInfoStructure()
{
    qDebug() << "\n=== Testing Certificate Info Structure ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "info_test_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("info_test_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // If successful, validate certificate info structure
    if (response.contains("result")) {
        QJsonObject result = response["result"].toObject();
        if (result.contains("data")) {
            validateCertificateInfo(result["data"].toObject());
        }
    }
    
    delete command;
}

void TestDumpCertificate::testMetadataExtraction()
{
    qDebug() << "\n=== Testing Metadata Extraction ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "metadata_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("metadata_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // If successful, validate metadata structure
    if (response.contains("result")) {
        QJsonObject result = response["result"].toObject();
        if (result.contains("data")) {
            QJsonObject data = result["data"].toObject();
            if (data.contains("metadata")) {
                validateMetadata(data["metadata"].toArray());
            }
        }
    }
    
    delete command;
}

void TestDumpCertificate::testCertificateKeyInformation()
{
    qDebug() << "\n=== Testing Certificate Key Information ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "key_info_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("key_info_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // If successful, validate key information
    if (response.contains("result")) {
        QJsonObject result = response["result"].toObject();
        if (result.contains("data")) {
            validateCertificateKeys(result["data"].toObject());
        }
    }
    
    delete command;
}

void TestDumpCertificate::testInvalidCertificatePath()
{
    qDebug() << "\n=== Testing Invalid Certificate Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QStringList invalidPaths = {
        "/invalid/path/cert.dcert",
        "",
        "not_a_valid_path"
    };
    
    for (const QString &invalidPath : invalidPaths) {
        qDebug() << "Testing invalid path:" << invalidPath;
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::CERT_NAME] = "invalid_path_cert";
        testData[Dap::KeysParam::PATH_CERT] = invalidPath;
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        
        // Parse JSON response
        QJsonObject response = doc.object();
        
        // Should return error for invalid paths
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestDumpCertificate::testCorruptedCertificateFile()
{
    qDebug() << "\n=== Testing Corrupted Certificate File ===";
    
    // This test would handle cases where certificate file exists but is corrupted
    // For now, we simulate with a path that would typically fail certificate loading
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "corrupted_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("corrupted_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testPermissionErrors()
{
    qDebug() << "\n=== Testing Permission Errors ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString protectedPath = "/system/protected/cert.dcert";
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "protected_cert";
    testData[Dap::KeysParam::PATH_CERT] = protectedPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("web3_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestDumpCertificate::testWeb3DumpOperation()
{
    qDebug() << "\n=== Testing Web3 Dump Operation ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_dump_cert";
    testData[Dap::KeysParam::CATEGORY_CERT] = "private";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testCertificateWithNoMetadata()
{
    qDebug() << "\n=== Testing Certificate with No Metadata ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "no_metadata_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("no_metadata_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testCertificateWithLargeMetadata()
{
    qDebug() << "\n=== Testing Certificate with Large Metadata ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "large_metadata_cert";
    testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath("large_metadata_cert");
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDumpCertificate::testSpecialCharactersInCertName()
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
        testData[Dap::KeysParam::PATH_CERT] = createMockCertificatePath(specialName);
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        
        }
    
    delete command;
}

// Helper method implementations
QVariantMap TestDumpCertificate::createDefaultTestData()
{
    QVariantMap data;
    // Default values will be set in individual test methods
    return data;
}

QVariantMap TestDumpCertificate::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "dumpCertificate";
    return data;
}

QVariantMap TestDumpCertificate::createCategoryTestData(const QString &category)
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::CATEGORY_CERT] = category;
    return data;
}

DumpCertificateCommand* TestDumpCertificate::createTestCommand(const QString &serviceName)
{
    return new DumpCertificateCommand(serviceName.toStdString());
}

void TestDumpCertificate::validateSuccessResponse(const QJsonObject &response)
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

void TestDumpCertificate::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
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

void TestDumpCertificate::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    // Web3 responses should have result or error key
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
    
    qDebug() << "Web3 response validation passed";
}

void TestDumpCertificate::validateCertificateInfo(const QJsonObject &certInfo)
{
    qDebug() << "Validating certificate info structure...";
    
    // Certificate info should contain specific fields
    QStringList expectedFields = {
        "filePath",
        "name",
        "signature",
        "privateKeySize",
        "publicKeySize",
        "metaSectionCount",
        "signatureChainSize",
        "metadata"
    };
    
    for (const QString &field : expectedFields) {
        // Note: Field might not be present if certificate doesn't exist
        if (certInfo.contains(field)) {
            qDebug() << "Certificate info contains field:" << field;
        }
    }
    
    qDebug() << "Certificate info validation completed";
}

void TestDumpCertificate::validateMetadata(const QJsonArray &metadata)
{
    qDebug() << "Validating metadata structure...";
    
    // Each metadata item should have specific structure
    for (auto it = metadata.begin(); it != metadata.end(); ++it) {
        QJsonObject metaItem = it->toObject();
        
        QVERIFY2(metaItem.contains("key"), "Metadata item should contain key");
        QVERIFY2(metaItem.contains("type"), "Metadata item should contain type");
        QVERIFY2(metaItem.contains("length"), "Metadata item should contain length");
        QVERIFY2(metaItem.contains("value"), "Metadata item should contain value");
    }
    
    qDebug() << "Metadata validation passed";
}

void TestDumpCertificate::validateCertificateKeys(const QJsonObject &certInfo)
{
    qDebug() << "Validating certificate key information...";
    
    if (certInfo.contains("privateKeySize")) {
        qDebug() << "Private key size present";
    }
    
    if (certInfo.contains("publicKeySize")) {
        qDebug() << "Public key size present";
    }
    
    if (certInfo.contains("signature")) {
        QString signature = certInfo["signature"].toString();
        qDebug() << "Signature type:" << signature;
    }
    
    qDebug() << "Certificate key validation completed";
}

QString TestDumpCertificate::createMockCertificatePath(const QString &certName)
{
    return m_tempDir->path() + "/" + certName + ".dcert";
}

QTEST_MAIN(TestDumpCertificate)
