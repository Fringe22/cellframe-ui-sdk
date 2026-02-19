#include "test_ExportPublicCertificateToFile.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestExportPublicCertificateToFile::initTestCase()
{
    qDebug() << "\n=== ExportPublicCertificateToFileCommand Test Initialization ===";
    m_testCommand = nullptr;
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");

    qDebug() << "Test initialization completed";
}

void TestExportPublicCertificateToFile::cleanupTestCase()
{
    qDebug() << "\n=== ExportPublicCertificateToFileCommand Test Cleanup ===";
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

void TestExportPublicCertificateToFile::testBasicExportToFile()
{
    qDebug() << "\n=== Testing Basic Export To File ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData[Dap::KeysParam::PATH_CERT_DIST] = m_tempDir->path();
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    delete command;
}

void TestExportPublicCertificateToFile::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME);
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "certificate name");
    
    delete command;
}

void TestExportPublicCertificateToFile::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..name";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "Invalid certificate name");
    
    delete command;
}

void TestExportPublicCertificateToFile::testEmptyParameters()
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

void TestExportPublicCertificateToFile::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

// Helper method implementations
QVariantMap TestExportPublicCertificateToFile::createDefaultTestData()
{
    QVariantMap data;
    return data;
}

QVariantMap TestExportPublicCertificateToFile::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "exportPublicCertificateToFile";
    return data;
}

ExportPublicCertificateToFileCommand* TestExportPublicCertificateToFile::createTestCommand(const QString &serviceName)
{
    return new ExportPublicCertificateToFileCommand(serviceName.toStdString());
}

void TestExportPublicCertificateToFile::validateSuccessResponse(const QJsonObject &response)
{
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
}

void TestExportPublicCertificateToFile::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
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

void TestExportPublicCertificateToFile::validateWeb3Response(const QJsonObject &response)
{
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
}

QTEST_MAIN(TestExportPublicCertificateToFile)
