#include "DapSharedTakeCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "RequestValidator/Shared/DapSharedTakeRequest.h"
#include "Response/DapFeeResponse.h"

DapSharedTakeCommand::DapSharedTakeCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{
}

QVariant DapSharedTakeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    if (!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        auto docFee = DapFeeResponse().getFee(paramsMap);
        if (!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;
        paramsMap.insert(Dap::KeysParam::FEE, fee);
    }

    auto requestResult = DapSharedTakeRequest().requestToNode(paramsMap);
    
    QString error = QString();
    QString hash = QString();
    QString status = QString();
    
    // Process request result
    QVariantMap resultMap = requestResult.toMap();
    if (resultMap.contains("error"))
    {
        error = resultMap["error"].toString();
    }
    else
    {
        auto jsonResult = DapRequestBase::getJsonResult(requestResult, "SharedTake");
        
        bool hasError = !jsonResult.error.isNull() && !jsonResult.error.toString().isEmpty();
        
        if (!hasError)
        {
            if (!jsonResult.result.isNull())
            {
                auto resultArray = jsonResult.result.toArray();
                if (!resultArray.isEmpty())
                {
                    auto resultObject = resultArray[0].toObject();
                    
                    // Check if result contains errors
                    if (resultObject.contains("errors"))
                    {
                        auto errorsArray = resultObject["errors"].toArray();
                        if (!errorsArray.isEmpty())
                        {
                            auto errorObject = errorsArray[0].toObject();
                            QString code = errorObject["code"].toString();
                            QString message = errorObject["message"].toString();
                            error = QString("Error code: %1, message: %2").arg(code, message);
                        }
                        else
                        {
                            error = "Empty errors array in response";
                        }
                    }
                    else
                    {
                        // Normal success response
                        if (resultObject.contains("tx_hash"))
                        {
                            hash = resultObject["tx_hash"].toString();
                        }
                        if (resultObject.contains("status"))
                        {
                            status = resultObject["status"].toString();
                        }
                        
                        if (hash.isEmpty())
                        {
                            error = "Transaction hash not found in response";
                        }
                    }
                }
                else
                {
                    error = "Empty result array from node";
                }
            }
            else
            {
                error = "No result data from node";
            }
        }
        else
        {
            // Unexpected error format - convert entire JSON to string
            QJsonDocument errorDoc;
            QJsonObject fullResponse;
            fullResponse["error"] = jsonResult.error;
            fullResponse["result"] = jsonResult.result;
            errorDoc.setObject(fullResponse);
            error = QString("Unexpected error format: %1").arg(QString::fromUtf8(errorDoc.toJson(QJsonDocument::Compact)));
        }
    }

    QJsonObject resultObject;
    QJsonObject mainResult;
    if (!hash.isEmpty())
    {
        mainResult.insert("success", QJsonValue(true));
        mainResult.insert("message", QJsonValue("Shared funds take transaction successfully created"));
        mainResult.insert("tx_hash", QJsonValue(hash));
    }
    else
    {
        mainResult.insert("success", QJsonValue(false));
        mainResult.insert("message", QJsonValue(error));
        resultObject.insert(ERROR_KEY, QJsonValue(error));
    }
    addWeb3Result(resultObject, args);
    resultObjectUpdate(mainResult, args.toMap());
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
