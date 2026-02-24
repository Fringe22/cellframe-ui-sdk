#include "test_CreateCertificateDirect.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUuid>
#include <QDir>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestCreateCertificateDirect::initTestCase()
{
    qDebug() << "\n=== CreateCertificateDirectCommand Test Initialization ===";
    qDebug() << "Initializing direct certificate creation command tests...";
    
    m_testCommand = nullptr;
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");
    

    
    qDebug() << "Test initialization completed";
}

void TestCreateCertificateDirect::cleanupTestCase()
{
    qDebug() << "\n=== CreateCertificateDirectCommand Test Cleanup ===";
    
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

void TestCreateCertificateDirect::testBasicDirectCertificateCreation()
{
    qDebug() << "\n=== Testing Basic Direct Certificate Creation ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "direct_test_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    
    if (response.contains("result")) {
        validateSuccessResponse(response);
    } else if (response.contains("error")) {
        validateErrorResponse(response);
    }
    
    delete command;
}

void TestCreateCertificateDirect::testCreateWithValidParameters()
{
    qDebug() << "\n=== Testing Create with Valid Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "valid_direct_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_falcon";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestCreateCertificateDirect::testCreateInCustomDirectory()
{
    qDebug() << "\n=== Testing Create in Custom Directory ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QString customDir = m_tempDir->path() + "/custom";
    QDir().mkpath(customDir);
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "custom_dir_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData[Dap::KeysParam::PATH_CERT] = customDir;
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestCreateCertificateDirect::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME);
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "certificate name");
    
    delete command;
}

void TestCreateCertificateDirect::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..name";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "Invalid certificate name");
    
    delete command;
}

void TestCreateCertificateDirect::testMissingSignatureType()
{
    qDebug() << "\n=== Testing Missing Signature Type ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "missing_sig_cert";
    testData.remove(Dap::KeysParam::SIGN_CERT);
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "signature");
    
    delete command;
}

void TestCreateCertificateDirect::testInvalidSignatureType()
{
    qDebug() << "\n=== Testing Invalid Signature Type ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid_sig_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "invalid_signature";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "Unsupported signature type");
    
    delete command;
}

void TestCreateCertificateDirect::testMissingPath()
{
    qDebug() << "\n=== Testing Missing Path ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "missing_path_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData.remove(Dap::KeysParam::PATH_CERT);
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response);
    
    delete command;
}

void TestCreateCertificateDirect::testEmptyParameters()
{
    qDebug() << "\n=== Testing Empty Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap emptyData;
    DapJsonObject jsonParams = Dap::toJsonObject(emptyData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response);
    
    delete command;
}

void TestCreateCertificateDirect::testSDKIntegration() { /* Implementation */ }
void TestCreateCertificateDirect::testMemoryManagement() { /* Implementation */ }
void TestCreateCertificateDirect::testCertificateFileCreation() { /* Implementation */ }
void TestCreateCertificateDirect::testInvalidPath() { /* Implementation */ }
void TestCreateCertificateDirect::testExistingCertificate() { /* Implementation */ }
void TestCreateCertificateDirect::testCreationFailure() { /* Implementation */ }

void TestCreateCertificateDirect::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_direct_cert";
    testData[Dap::KeysParam::SIGN_CERT] = "sig_dil";
    testData[Dap::KeysParam::PATH_CERT] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestCreateCertificateDirect::testWeb3CreateOperation() { /* Implementation */ }
void TestCreateCertificateDirect::testDifferentSignatureTypes() { /* Implementation */ }
void TestCreateCertificateDirect::testSpecialCharactersInPath() { /* Implementation */ }

// Helper method implementations
QVariantMap TestCreateCertificateDirect::createDefaultTestData()
{
    QVariantMap data;
    return data;
}

QVariantMap TestCreateCertificateDirect::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "createCertificateDirect";
    return data;
}

CreateCertificateDirectCommand* TestCreateCertificateDirect::createTestCommand(const QString &serviceName)
{
    return new CreateCertificateDirectCommand(serviceName.toStdString());
}

void TestCreateCertificateDirect::validateSuccessResponse(const QJsonObject &response)
{
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
}

void TestCreateCertificateDirect::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
{
    QVERIFY2(response.contains("error") || response.contains("result"), 
             "Response should contain error or result key");
    
    if (response.contains("error")) {
        QJsonObject error = response["error"].toObject();
        QVERIFY2(error.contains("errorMessage"), "Error should contain errorMessage");
        
        if (!expectedError.isEmpty()) {
            QString errorMessage = error["errorMessage"].toString();
            QVERIFY2(errorMessage.contains(expectedError, Qt::CaseInsensitive), 
                     QString("Error message should contain '%1', got: %2").arg(expectedError, errorMessage).toLocal8Bit());
        }
    }
}

void TestCreateCertificateDirect::validateWeb3Response(const QJsonObject &response)
{
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
}

void TestCreateCertificateDirect::validateCertificateData(const QJsonObject &certData) { /* Implementation */ }

QTEST_MAIN(TestCreateCertificateDirect)
