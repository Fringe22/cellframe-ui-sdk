#include "test_GetCertificateList.h"
#include <QSignalSpy>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestGetCertificateList::initTestCase()
{
    qDebug() << "\n=== GetCertificateListCommand Test Initialization ===";
    qDebug() << "Initializing certificate list command tests...";
    
    m_testCommand = nullptr;

    
    qDebug() << "Test initialization completed";
}

void TestGetCertificateList::cleanupTestCase()
{
    qDebug() << "\n=== GetCertificateListCommand Test Cleanup ===";
    
    if (m_testCommand) {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    
    qDebug() << "Test cleanup completed";
}

void TestGetCertificateList::testBasicCertificateList()
{
    qDebug() << "\n=== Testing Basic Certificate List Retrieval ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    validateSuccessResponse(response);
    
    delete command;
}

void TestGetCertificateList::testEmptyParametersHandling()
{
    qDebug() << "\n=== Testing Empty Parameters Handling ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap emptyData;
    DapJsonObject jsonParams = Dap::toJsonObject(emptyData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    // Should still succeed as certificate list doesn't require parameters
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    delete command;
}

void TestGetCertificateList::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestGetCertificateList::testInvalidParameters()
{
    qDebug() << "\n=== Testing Invalid Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap invalidData;
    invalidData["invalidParam"] = "invalidValue";
    invalidData["anotherInvalid"] = 12345;
    
    DapJsonObject jsonParams = Dap::toJsonObject(invalidData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response - should still work as GetCertificateList is tolerant to extra params
    delete command;
}

void TestGetCertificateList::testCustomPathsParameter()
{
    qDebug() << "\n=== Testing Custom Paths Parameter ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData["paths"] = QStringList() << "/custom/path1" << "/custom/path2";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Parse JSON response
    delete command;
}

void TestGetCertificateList::testServiceConnectionError()
{
    qDebug() << "\n=== Testing Service Connection Error ===";
    
    // Create command with invalid service name to simulate connection error
    auto command = createTestCommand("invalid_service_name");
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    
    // Command should still work as it doesn't depend on external service for basic functionality
    delete command;
}

void TestGetCertificateList::testInvalidServiceName()
{
    qDebug() << "\n=== Testing Invalid Service Name ===";
    
    auto command = createTestCommand("");
    QVERIFY2(command != nullptr, "Test command should be created even with empty service name");
    
    delete command;
}

// Helper method implementations
QVariantMap TestGetCertificateList::createDefaultTestData()
{
    QVariantMap data;
    // GetCertificateListCommand doesn't require specific parameters
    // but we can add optional ones
    return data;
}

QVariantMap TestGetCertificateList::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "getCertificateList";
    return data;
}

GetCertificateListCommand* TestGetCertificateList::createTestCommand(const QString &serviceName)
{
    return new GetCertificateListCommand(serviceName.toStdString());
}

void TestGetCertificateList::validateSuccessResponse(const QJsonObject &response)
{
    qDebug() << "Validating success response...";
    
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    QVERIFY2(result.contains("data"), "Result should contain data");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
    
    // Data should be an array of certificates or empty array
    QJsonValue dataValue = result["data"];
    QVERIFY2(dataValue.isArray() || dataValue.isObject(), "Data should be array or object");
    
    qDebug() << "Success response validation passed";
}

void TestGetCertificateList::validateErrorResponse(const QJsonObject &response)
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
    }
    
    qDebug() << "Error response validation passed";
}

void TestGetCertificateList::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating Web3 response...";
    
    // Web3 responses should have a specific structure
    QVERIFY2(response.contains("result"), "Web3 response should contain result key");
    
    // Additional Web3-specific validations can be added here
    QJsonValue resultValue = response["result"];
    QVERIFY2(!resultValue.isNull(), "Web3 result should not be null");
    
    qDebug() << "Web3 response validation passed";
}

QTEST_MAIN(TestGetCertificateList)
