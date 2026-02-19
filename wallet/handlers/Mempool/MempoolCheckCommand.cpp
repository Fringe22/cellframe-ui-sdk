#include "MempoolCheckCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Mempool/DapMempoolCheckRequest.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "MempoolCheckCommand"

MempoolCheckCommand::MempoolCheckCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue MempoolCheckCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject resultObj;
    DapJsonObject mempoolAnswer;
    std::string errorMsg;

    auto requestResult = DapMempoolCheckRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

    if(!request.value("errors").isNull())
    {
        DapJsonValue errorValue = request.value("errors");
        if(errorValue.isString())
        {
            errorMsg = errorValue.toString();
        }
        else
        {
            DapJsonArray errArr = errorValue.toArray();
            if(!errArr.isEmpty())
            {
                DapJsonObject errObj = errArr.at(0).toObject().value("error").toObject();
                errorMsg = errObj.value("message").toString();
            }
        }
    }
    else
    {
        auto respond = DapRequestBase::getJsonResultDoc(requestResult, "mempool check");
        DapJsonValue resultValue = respond.result;
        DapJsonArray resultValueArr = resultValue.isArray() ? resultValue.toArray() : DapJsonArray();
        if(resultValueArr.isEmpty())
        {
            errorMsg = "The mempool check command's response is empty.";
        }
        else
        {
            mempoolAnswer = resultValueArr.at(0).toObject();
            if(!mempoolAnswer.value("errors").isNull())
            {
                DapJsonArray errArr = mempoolAnswer.value("errors").toArray();
                if(!errArr.isEmpty())
                {
                    errorMsg = errArr.at(0).toObject().value("message").toString();
                }
            }
        }
    }

    if(!errorMsg.empty())
    {
        dapWarning() << "[" LOG_TAG "] Error." << errorMsg;
    }

    resultObj.insert(RESULT_KEY, mempoolAnswer);
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(MempoolCheckCommand, "mempool")
