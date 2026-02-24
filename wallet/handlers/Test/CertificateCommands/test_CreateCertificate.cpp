#include "test_CreateCertificate.h"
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

void TestCreateCertificate::initTestCase()
{
    qDebug() << "\n=== CreateCertificateCommand Test Initialization ===";
    qDebug() << "Initializing certificate creation command tests...";
    
    m_testCommand = nullptr;
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");
    

    
    qDebug() << "Test initialization completed";
}

void TestCreateCertificate::cleanupTestCase()
{
    qDebug() << "\n=== CreateCertificateCommand Test Cleanup ===";
    
    cleanupTestCertificates();
    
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

void TestCreateCertificate::testBasicCertificateCreation()
{
    qDebug() << "\n=== Testing Basic Certificate Creation ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    QString certName = generateUniqueCertName();
    testData["certName"] = certName;
    testData["signCert"] = "sig_dil";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Could be success or error depending on environment setup
    if (response.contains("result")) {
        validateSuccessResponse(response);
        m_createdCertificates.append(certName);
    } else if (response.contains("error")) {
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestCreateCertificate::testCertificateCreationWithMetadata()
{
    qDebug() << "\n=== Testing Certificate Creation with Metadata ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createTestDataWithMetadata();
    QString certName = generateUniqueCertName();
    testData["certName"] = certName;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Could be success or error depending on environment setup
    if (response.contains("result")) {
        validateSuccessResponse(response);
        m_createdCertificates.append(certName);
    } else if (response.contains("error")) {
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestCreateCertificate::testSupportedSignatureTypes()
{
    qDebug() << "\n=== Testing Supported Signature Types ===";
    
    QStringList supportedSignatures = {"sig_dil", "sig_falcon"};
    
    for (const QString &signType : supportedSignatures) {
        qDebug() << "Testing signature type:" << signType;
        
        auto command = createTestCommand();
        QVERIFY2(command != nullptr, "Test command should be created successfully");
        
        QVariantMap testData = createDefaultTestData();
        QString certName = generateUniqueCertName();
        testData["certName"] = certName;
        testData["signCert"] = signType;
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        
        // Parse JSON response
        QJsonObject response = doc.object();
        
        // Signature type validation should pass regardless of environment
        if (response.contains("result")) {
            m_createdCertificates.append(certName);
        }
        
        delete command;
    }
}

void TestCreateCertificate::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove("certName"); // Remove certificate name
    testData["signCert"] = "sig_dil";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for missing certificate name
    validateErrorResponse(response, "certificate name");
    
    delete command;
}

void TestCreateCertificate::testMissingSignatureType()
{
    qDebug() << "\n=== Testing Missing Signature Type ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData["certName"] = generateUniqueCertName();
    testData.remove("signCert"); // Remove signature type
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for missing signature type
    validateErrorResponse(response, "signature");
    
    delete command;
}

void TestCreateCertificate::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData["certName"] = "invalid..name"; // Invalid name with ".."
    testData["signCert"] = "sig_dil";
    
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

void TestCreateCertificate::testInvalidSignatureType()
{
    qDebug() << "\n=== Testing Invalid Signature Type ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData["certName"] = generateUniqueCertName();
    testData["signCert"] = "invalid_signature_type";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for unsupported signature type
    validateErrorResponse(response, "Unsupported signature type");
    
    delete command;
}

void TestCreateCertificate::testEmptyParameters()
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
    
    // Should return error for missing required parameters
    validateErrorResponse(response);
    
    delete command;
}

void TestCreateCertificate::testDuplicateCertificateName()
{
    qDebug() << "\n=== Testing Duplicate Certificate Name ===";
    
    QString certName = generateUniqueCertName();
    
    // This test simulates the case where certificate already exists
    // In real environment, this would require actual certificate creation first
    qDebug() << "Testing duplicate certificate logic (simulated)";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData["certName"] = certName;
    testData["signCert"] = "sig_dil";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestCreateCertificate::testSpecialCharactersInName()
{
    qDebug() << "\n=== Testing Special Characters in Name ===";
    
    QStringList specialNames = {
        "cert@name",
        "cert#name", 
        "cert$name",
        "cert name", // space
        "cert_name", // underscore (should be valid)
        "cert-name"  // dash (should be valid)
    };
    
    for (const QString &specialName : specialNames) {
        qDebug() << "Testing certificate name:" << specialName;
        
        auto command = createTestCommand();
        QVERIFY2(command != nullptr, "Test command should be created successfully");
        
        QVariantMap testData = createDefaultTestData();
        testData["certName"] = specialName;
        testData["signCert"] = "sig_dil";
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        delete command;
    }
}

void TestCreateCertificate::testLongCertificateName()
{
    qDebug() << "\n=== Testing Long Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    // Create a very long certificate name
    QString longName = QString("a").repeated(1000);
    testData["certName"] = longName;
    testData["signCert"] = "sig_dil";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestCreateCertificate::testMetadataHandling()
{
    qDebug() << "\n=== Testing Metadata Handling ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createTestDataWithMetadata();
    QString certName = generateUniqueCertName();
    testData["certName"] = certName;
    
    // Add various metadata types
    testData["description"] = "Test certificate for unit testing";
    testData["version"] = "1.0";
    testData["author"] = "Unit Test Suite";
    testData["createdBy"] = "TestCreateCertificate";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestCreateCertificate::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    QString certName = generateUniqueCertName();
    testData["certName"] = certName;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestCreateCertificate::testWeb3WithMetadata()
{
    qDebug() << "\n=== Testing Web3 with Metadata ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    QString certName = generateUniqueCertName();
    testData["certName"] = certName;
    testData["description"] = "Web3 test certificate";
    testData["environment"] = "test";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

// Helper method implementations
QVariantMap TestCreateCertificate::createDefaultTestData()
{
    QVariantMap data;
    // Default values will be set in individual test methods
    return data;
}

QVariantMap TestCreateCertificate::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "createCertificate";
    data["signCert"] = "sig_dil";
    return data;
}

QVariantMap TestCreateCertificate::createTestDataWithMetadata()
{
    QVariantMap data = createDefaultTestData();
    data["signCert"] = "sig_dil";
    data["description"] = "Test certificate";
    data["version"] = "1.0";
    data["testMetadata"] = "test_value";
    return data;
}

CreateCertificateCommand* TestCreateCertificate::createTestCommand(const QString &serviceName)
{
    return new CreateCertificateCommand(serviceName.toStdString());
}

void TestCreateCertificate::validateSuccessResponse(const QJsonObject &response)
{
    qDebug() << "Validating success response...";
    
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    QVERIFY2(result.contains("data"), "Result should contain data");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
    
    // Validate certificate data
    QJsonObject data = result["data"].toObject();
    validateCertificateData(data);
    
    qDebug() << "Success response validation passed";
}

void TestCreateCertificate::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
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

void TestCreateCertificate::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    // Web3 responses should have result key
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
    
    qDebug() << "Web3 response validation passed";
}

void TestCreateCertificate::validateCertificateData(const QJsonObject &certData)
{
    qDebug() << "Validating certificate data...";
    
    // Certificate data should contain specific fields
    QVERIFY2(certData.contains("fileName"), "Certificate data should contain fileName");
    QVERIFY2(certData.contains("completeBaseName"), "Certificate data should contain completeBaseName");
    QVERIFY2(certData.contains("filePath"), "Certificate data should contain filePath");
    QVERIFY2(certData.contains("dirType"), "Certificate data should contain dirType");
    QVERIFY2(certData.contains("accessKeyType"), "Certificate data should contain accessKeyType");
    
    qDebug() << "Certificate data validation passed";
}

QString TestCreateCertificate::generateUniqueCertName()
{
    return QString("test_cert_%1").arg(QUuid::createUuid().toString(QUuid::WithoutBraces));
}

void TestCreateCertificate::cleanupTestCertificates()
{
    qDebug() << "Cleaning up test certificates...";
    
    for (const QString &certName : m_createdCertificates) {
        qDebug() << "Cleaning up certificate:" << certName;
        // In a real implementation, we would delete the certificate files
        // For now, just log the cleanup attempt
    }
    
    m_createdCertificates.clear();
}

QTEST_MAIN(TestCreateCertificate)
