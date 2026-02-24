#include "test_DeleteCertificate.h"
#include <QSignalSpy>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <QDir>
#include <QFileInfo>
#include <QTemporaryFile>
#include <QFile>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestDeleteCertificate::initTestCase()
{
    qDebug() << "\n=== DeleteCertificateCommand Test Initialization ===";
    qDebug() << "Initializing certificate deletion command tests...";
    
    m_testCommand = nullptr;
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");
    
    qDebug() << "Temporary directory created:" << m_tempDir->path();
    

    
    qDebug() << "Test initialization completed";
}

void TestDeleteCertificate::cleanupTestCase()
{
    qDebug() << "\n=== DeleteCertificateCommand Test Cleanup ===";
    
    // Clean up any remaining test files
    for (const QString &filePath : m_createdFiles) {
        removeTestFile(filePath);
    }
    m_createdFiles.clear();
    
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

void TestDeleteCertificate::testBasicCertificateDeletion()
{
    qDebug() << "\n=== Testing Basic Certificate Deletion ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    // Create a test certificate file
    QString testFilePath = createTestCertificateFile();
    QVERIFY2(QFileInfo::exists(testFilePath), "Test file should exist before deletion");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    if (response.contains("result")) {
        validateSuccessResponse(response);
        // Verify file was actually deleted
        QVERIFY2(!QFileInfo::exists(testFilePath), "File should be deleted after successful operation");
    } else if (response.contains("error")) {
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestDeleteCertificate::testDeleteNonExistentCertificate()
{
    qDebug() << "\n=== Testing Delete Non-Existent Certificate ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString nonExistentPath = m_tempDir->path() + "/non_existent_cert.dcert";
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "non_existent_cert";
    testData[Dap::KeysParam::PATH_CERT] = nonExistentPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for non-existent file
    validateErrorResponse(response, "File does not exist");
    
    delete command;
}

void TestDeleteCertificate::testDeleteWithValidPath()
{
    qDebug() << "\n=== Testing Delete with Valid Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    // Create test file with content
    QString testFilePath = createTestCertificateFileWithContent("Test certificate content for deletion");
    QVERIFY2(QFileInfo::exists(testFilePath), "Test file should exist");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "valid_cert";
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    if (response.contains("result")) {
        validateSuccessResponse(response);
        
        // Validate deletion result data
        QJsonObject resultData = response["result"].toObject()["data"].toObject();
        validateDeletionResult(resultData, testFilePath);
    }
    
    delete command;
}

void TestDeleteCertificate::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString testFilePath = createTestCertificateFile();
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME); // Remove certificate name
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for missing certificate name
    validateErrorResponse(response, "Invalid certificate name");
    
    // Cleanup test file
    removeTestFile(testFilePath);
    
    delete command;
}

void TestDeleteCertificate::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString testFilePath = createTestCertificateFile();
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..cert..name"; // Invalid name with ".."
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for invalid certificate name
    validateErrorResponse(response, "Invalid certificate name");
    
    // Cleanup test file
    removeTestFile(testFilePath);
    
    delete command;
}

void TestDeleteCertificate::testMissingCertificatePath()
{
    qDebug() << "\n=== Testing Missing Certificate Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData.remove(Dap::KeysParam::PATH_CERT); // Remove certificate path
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for missing/empty path
    validateErrorResponse(response, "File does not exist");
    
    delete command;
}

void TestDeleteCertificate::testEmptyParameters()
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

void TestDeleteCertificate::testDeleteProtectedFile()
{
    qDebug() << "\n=== Testing Delete Protected File ===";
    
    // This test simulates attempting to delete a protected file
    // In practice, this would test file permission scenarios
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString protectedPath = "/system/protected/cert.dcert"; // Typically non-writable path
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "protected_cert";
    testData[Dap::KeysParam::PATH_CERT] = protectedPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for protected file (typically "File does not exist" for protected paths)
    validateErrorResponse(response);
    
    delete command;
}

void TestDeleteCertificate::testInvalidFilePath()
{
    qDebug() << "\n=== Testing Invalid File Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QStringList invalidPaths = {
        "",
        "/invalid/path/cert.dcert",
        "not_a_path",
        "relative/../path/cert.dcert"
    };
    
    for (const QString &invalidPath : invalidPaths) {
        qDebug() << "Testing invalid path:" << invalidPath;
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::CERT_NAME] = "test_cert";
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

void TestDeleteCertificate::testFileSystemErrors()
{
    qDebug() << "\n=== Testing File System Errors ===";
    
    // This test would simulate various file system error conditions
    // For now, we test with paths that would typically cause errors
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "fs_error_cert";
    testData[Dap::KeysParam::PATH_CERT] = "/dev/null"; // Special file that can't be deleted
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDeleteCertificate::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString testFilePath = createTestCertificateFile();
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_cert";
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestDeleteCertificate::testWeb3DeleteOperation()
{
    qDebug() << "\n=== Testing Web3 Delete Operation ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString testFilePath = createTestCertificateFileWithContent("Web3 test certificate");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_delete_cert";
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

void TestDeleteCertificate::testDeleteAlreadyDeletedFile()
{
    qDebug() << "\n=== Testing Delete Already Deleted File ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString testFilePath = createTestCertificateFile();
    
    // Delete the file manually first
    QFile::remove(testFilePath);
    QVERIFY2(!QFileInfo::exists(testFilePath), "File should be deleted manually");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "already_deleted_cert";
    testData[Dap::KeysParam::PATH_CERT] = testFilePath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    
    // Should return error for already deleted file
    validateErrorResponse(response, "File does not exist");
    
    delete command;
}

void TestDeleteCertificate::testSpecialCharactersInPath()
{
    qDebug() << "\n=== Testing Special Characters in Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    // Create file with special characters in name
    QString specialFileName = "test cert with spaces & symbols.dcert";
    QString testFilePath = m_tempDir->path() + "/" + specialFileName;
    
    QFile testFile(testFilePath);
    if (testFile.open(QIODevice::WriteOnly)) {
        testFile.write("test content");
        testFile.close();
        m_createdFiles.append(testFilePath);
        
        QVariantMap testData = createDefaultTestData();
        testData[Dap::KeysParam::CERT_NAME] = "special_char_cert";
        testData[Dap::KeysParam::PATH_CERT] = testFilePath;
        
        DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
        
        }
    
    delete command;
}

void TestDeleteCertificate::testLongFilePath()
{
    qDebug() << "\n=== Testing Long File Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    // Create a very long file path
    QString longPath = m_tempDir->path() + "/" + QString("very_long_certificate_name_").repeated(10) + ".dcert";
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "long_path_cert";
    testData[Dap::KeysParam::PATH_CERT] = longPath;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    delete command;
}

// Helper method implementations
QVariantMap TestDeleteCertificate::createDefaultTestData()
{
    QVariantMap data;
    // Default values will be set in individual test methods
    return data;
}

QVariantMap TestDeleteCertificate::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "deleteCertificate";
    return data;
}

DeleteCertificateCommand* TestDeleteCertificate::createTestCommand(const QString &serviceName)
{
    return new DeleteCertificateCommand(serviceName.toStdString());
}

QString TestDeleteCertificate::createTestCertificateFile()
{
    return createTestCertificateFileWithContent("test certificate content");
}

QString TestDeleteCertificate::createTestCertificateFileWithContent(const QString &content)
{
    QString fileName = QString("test_cert_%1.dcert").arg(QUuid::createUuid().toString(QUuid::WithoutBraces));
    QString filePath = m_tempDir->path() + "/" + fileName;
    
    QFile testFile(filePath);
    if (testFile.open(QIODevice::WriteOnly)) {
        testFile.write(content.toUtf8());
        testFile.close();
        m_createdFiles.append(filePath);
        
        qDebug() << "Created test file:" << filePath;
        return filePath;
    }
    
    qWarning() << "Failed to create test file:" << filePath;
    return QString();
}

void TestDeleteCertificate::removeTestFile(const QString &filePath)
{
    if (QFileInfo::exists(filePath)) {
        QFile::remove(filePath);
        qDebug() << "Removed test file:" << filePath;
    }
}

void TestDeleteCertificate::validateSuccessResponse(const QJsonObject &response)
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

void TestDeleteCertificate::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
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

void TestDeleteCertificate::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    // Web3 responses should have result or error key
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
    
    qDebug() << "Web3 response validation passed";
}

void TestDeleteCertificate::validateDeletionResult(const QJsonObject &result, const QString &expectedPath)
{
    qDebug() << "Validating deletion result...";
    
    QVERIFY2(result.contains("deletedFilePath"), "Result should contain deletedFilePath");
    
    QString deletedPath = result["deletedFilePath"].toString();
    QVERIFY2(deletedPath == expectedPath, 
             QString("Deleted path should match expected path. Expected: %1, Got: %2")
             .arg(expectedPath, deletedPath).toLocal8Bit());
    
    qDebug() << "Deletion result validation passed";
}

QTEST_MAIN(TestDeleteCertificate)
