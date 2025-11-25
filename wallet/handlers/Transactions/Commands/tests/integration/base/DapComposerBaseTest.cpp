#include "DapComposerBaseTest.h"
#include "Helpers/CommandKeys.h"
#include <QTest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

DapComposerBaseTest::DapComposerBaseTest(QObject *parent)
    : DapBaseTestClass()
{
    Q_UNUSED(parent)
}

DapComposerBaseTest::~DapComposerBaseTest()
{
}

void DapComposerBaseTest::validateJsonErrorResponse(const QByteArray &result, const QString &errorMessage, const QString &expectedErrorKeyword)
{
    // New SDK behavior: result contains JSON with errors array
    QVERIFY2(!result.isEmpty(), "Result should contain JSON with errors, not be empty");
    
    // Parse JSON to verify it contains errors array
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(result, &parseError);
    QVERIFY2(parseError.error == QJsonParseError::NoError, 
             QString("Result should be valid JSON, got parse error: %1").arg(parseError.errorString()).toLocal8Bit());
    
    QJsonObject jsonObj = doc.object();
    QVERIFY2(jsonObj.contains("errors"), "JSON should contain 'errors' key");
    QVERIFY2(jsonObj["errors"].isArray(), "errors should be an array");
    
    QJsonArray errorsArray = jsonObj["errors"].toArray();
    QVERIFY2(!errorsArray.isEmpty(), "errors array should not be empty");
    
    // Extract error info from JSON for keyword validation
    QJsonObject firstError = errorsArray[0].toObject();
    QString jsonErrorMessage = firstError.value("message").toString();
    
    // If specific error keyword is provided, check for it in JSON message
    if(!expectedErrorKeyword.isEmpty())
    {
        QVERIFY2(jsonErrorMessage.contains(expectedErrorKeyword, Qt::CaseInsensitive), 
                 QString("JSON error message should contain '%1', got: %2").arg(expectedErrorKeyword, jsonErrorMessage).toLocal8Bit());
    }
    
    qDebug() << "JSON error validation passed. JSON error message:" << jsonErrorMessage;
    qDebug() << "ErrorMessage parameter:" << (errorMessage.isEmpty() ? "(empty)" : errorMessage);
}

void DapComposerBaseTest::validateErrorResponse(const QByteArray &result, const QString &errorMessage, const QString &expectedErrorKeyword)
{
    // SDK can return errors in two ways:
    // 1. JSON result with errors array + empty errorMessage  
    // 2. Empty result + filled errorMessage
    
    if(!result.isEmpty())
    {
        // Case 1: JSON result with errors array
        qDebug() << "Detected JSON error response format";
        validateJsonErrorResponse(result, errorMessage, expectedErrorKeyword);
    }
    else
    {
        // Case 2: Empty result with errorMessage
        qDebug() << "Detected errorMessage format";
        QVERIFY2(result.isEmpty(), "Result should be empty when using errorMessage format");
        QVERIFY2(!errorMessage.isEmpty(), "Error message should be present");
        
        // If specific error keyword is provided, check for it
        if(!expectedErrorKeyword.isEmpty())
        {
            QVERIFY2(errorMessage.contains(expectedErrorKeyword, Qt::CaseInsensitive), 
                     QString("Error message should contain '%1', got: %2").arg(expectedErrorKeyword, errorMessage).toLocal8Bit());
        }
        
        qDebug() << "ErrorMessage validation passed. Error message:" << errorMessage;
    }
}

