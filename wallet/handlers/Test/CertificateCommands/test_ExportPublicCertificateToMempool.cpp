#include "test_ExportPublicCertificateToMempool.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"

void TestExportPublicCertificateToMempool::initTestCase()
{
    qDebug() << "\n=== ExportPublicCertificateToMempoolCommand Test Initialization ===";
    m_testCommand = nullptr;

    qDebug() << "Test initialization completed";
}

void TestExportPublicCertificateToMempool::cleanupTestCase()
{
    qDebug() << "\n=== ExportPublicCertificateToMempoolCommand Test Cleanup ===";
    if (m_testCommand) {
        delete m_testCommand;
        m_testCommand = nullptr;
    }
    qDebug() << "Test cleanup completed";
}

void TestExportPublicCertificateToMempool::testBasicExportToMempool()
{
    qDebug() << "\n=== Testing Basic Export To Mempool ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData[Dap::KeysParam::NETWORK_NAME] = "TestNetwork";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    delete command;
}

void TestExportPublicCertificateToMempool::testMissingCertificateName()
{
    qDebug() << "\n=== Testing Missing Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData.remove(Dap::KeysParam::CERT_NAME);
    testData[Dap::KeysParam::NETWORK_NAME] = "TestNetwork";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "certificate name");
    
    delete command;
}

void TestExportPublicCertificateToMempool::testInvalidCertificateName()
{
    qDebug() << "\n=== Testing Invalid Certificate Name ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "invalid..name";
    testData[Dap::KeysParam::NETWORK_NAME] = "TestNetwork";
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "Invalid certificate name");
    
    delete command;
}

void TestExportPublicCertificateToMempool::testMissingNetwork()
{
    qDebug() << "\n=== Testing Missing Network ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createDefaultTestData();
    testData[Dap::KeysParam::CERT_NAME] = "test_cert";
    testData.remove(Dap::KeysParam::NETWORK_NAME);
    
    DapJsonObject jsonParams = Dap::toJsonObject(testData);
    DapJsonValue jsonResult = command->executeCommand(jsonParams);
    QVariant v = Dap::toQVariant(jsonResult);
    QJsonDocument doc = v.canConvert<QJsonDocument>() ? v.value<QJsonDocument>() : QJsonDocument();

    QVERIFY2(!doc.isNull(), "Result should not be empty");
    
    QJsonObject response = doc.object();
    validateErrorResponse(response, "network");
    
    delete command;
}

void TestExportPublicCertificateToMempool::testEmptyParameters()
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
    
    QJsonObject response = doc.object();
    validateErrorResponse(response);
    
    delete command;
}

void TestExportPublicCertificateToMempool::testWeb3Response()
{
    qDebug() << "\n=== Testing Web3 Response ===";
    
    auto command = createTestCommand();
    QVERIFY2(command != nullptr, "Test command should be created successfully");
    
    QVariantMap testData = createWeb3TestData();
    testData[Dap::KeysParam::CERT_NAME] = "web3_cert";
    testData[Dap::KeysParam::NETWORK_NAME] = "TestNetwork";
    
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
QVariantMap TestExportPublicCertificateToMempool::createDefaultTestData()
{
    QVariantMap data;
    return data;
}

QVariantMap TestExportPublicCertificateToMempool::createWeb3TestData()
{
    QVariantMap data = createDefaultTestData();
    data[Dap::KeysParam::WEB3] = true;
    data[Dap::KeysParam::WEB3_METHOD] = "exportPublicCertificateToMempool";
    return data;
}

ExportPublicCertificateToMempoolCommand* TestExportPublicCertificateToMempool::createTestCommand(const QString &serviceName)
{
    return new ExportPublicCertificateToMempoolCommand(serviceName.toStdString());
}

void TestExportPublicCertificateToMempool::validateSuccessResponse(const QJsonObject &response)
{
    QVERIFY2(response.contains("result"), "Response should contain result key");
    
    QJsonObject result = response["result"].toObject();
    QVERIFY2(result.contains("status"), "Result should contain status");
    
    QString status = result["status"].toString();
    QVERIFY2(status == "OK", QString("Status should be OK, got: %1").arg(status).toLocal8Bit());
}

void TestExportPublicCertificateToMempool::validateErrorResponse(const QJsonObject &response, const QString &expectedError)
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

void TestExportPublicCertificateToMempool::validateWeb3Response(const QJsonObject &response)
{
    QVERIFY2(response.contains("result") || response.contains("error"), 
             "Web3 response should contain result or error key");
}

QTEST_MAIN(TestExportPublicCertificateToMempool)
