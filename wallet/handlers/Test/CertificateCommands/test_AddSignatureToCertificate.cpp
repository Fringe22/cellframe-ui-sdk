#include "test_AddSignatureToCertificate.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestAddSignatureToCertificate::initTestCase()
{
    qDebug() << "\n=== AddSignatureToCertificateCommand Test Initialization ===";
    qDebug() << "Note: Command is currently not implemented";
    
    m_testCommand = nullptr;

    
    qDebug() << "Test initialization completed";
}

void TestAddSignatureToCertificate::cleanupTestCase()
{
    qDebug() << "\n=== AddSignatureToCertificateCommand Test Cleanup ===";
    
    if (m_testCommand) {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    
    qDebug() << "Test cleanup completed";
}

void TestAddSignatureToCertificate::testNotImplementedError()
{
    qDebug() << "\n=== Testing Not Implemented Error ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateNotImplementedError(response);
    
    delete command;
}

void TestAddSignatureToCertificate::testWeb3NotImplementedError()
{
    qDebug() << "\n=== Testing Web3 Not Implemented Error ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

void TestAddSignatureToCertificate::testEmptyParameters()
{
    qDebug() << "\n=== Testing Empty Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap emptyData;
    DapJsonObject jsonParams = Dap::toJsonObject(emptyData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    delete command;
}

void TestAddSignatureToCertificate::testWithParameters()
{
    qDebug() << "\n=== Testing With Parameters ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData["signatureCert"] = "signature_cert";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");

    delete command;
}

void TestAddSignatureToCertificate::testStandardResponseFormat()
{
    qDebug() << "\n=== Testing Standard Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    QVERIFY2(response.contains("result"), "Standard response should contain result key");
    
    delete command;
}

void TestAddSignatureToCertificate::testWeb3ResponseFormat()
{
    qDebug() << "\n=== Testing Web3 Response Format ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();
    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateWeb3Response(response);
    
    delete command;
}

// Helper method implementations
QVariantMap TestAddSignatureToCertificate::createDefaultTestData()
{
    QVariantMap data;
    return data;
}

QVariantMap TestAddSignatureToCertificate::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "addSignatureToCertificate";
    return data;
}

AddSignatureToCertificateCommand* TestAddSignatureToCertificate::createTestCommand(const QString &serviceName)
{
    return new AddSignatureToCertificateCommand(serviceName.toStdString());
}

void TestAddSignatureToCertificate::validateNotImplementedError(const QJsonObject &response)
{
    qDebug() << "Validating not implemented error response...";
    
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    QVERIFY2(result.contains("errorMessage"), "Result should contain errorMessage");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "FAIL", QString("Status should be FAIL, got: %1").arg(status).toLocal8Bit());
    
    QString errorMessage = result["errorMessage"].toString();
    QVERIFY2(errorMessage.contains("not yet implemented", Qt::CaseInsensitive), 
             QString("Error message should contain 'not yet implemented', got: %1").arg(errorMessage).toLocal8Bit());
    
    qDebug() << "Not implemented error validation passed";
}

void TestAddSignatureToCertificate::validateWeb3Response(const QJsonObject &response)
{
    qDebug() << "Validating command response (standard format)...";
    
    // Command returns standard format: {"result": {"status": ..., "errorMessage": ...}}
    // Web3 postprocessing is done in Web3Method, not in command itself
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status") || result.contains("errorMessage"), 
             "Result should contain status or errorMessage");
    
    qDebug() << "Command response validation passed";
}

QTEST_MAIN(TestAddSignatureToCertificate)
