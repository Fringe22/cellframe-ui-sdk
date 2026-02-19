#include "PkeyShowCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "PkeyShowCommand"

PkeyShowCommand::PkeyShowCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[PkeyShowCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue PkeyShowCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[PkeyShowCommand] Showing private key for certificate:" << certName.c_str();

    std::string command = "cert pkey show " + certName;
    std::string cmdResult = requestToNode(command);
    dapInfo() << "certName pkey for cert" << certName.c_str() << "result:" << cmdResult.c_str();

    DapJsonObject result;
    if(cmdResult.find("0x") != std::string::npos)
    {
        status = statusOK();
        result.insert("fileName", DapJsonValue(certName));
        result.insert("hash", DapJsonValue(cmdResult));
    }
    else
    {
        status = statusFAIL();
        errorMessage = "No such certificate was found";
        result.insert("fileName", DapJsonValue(certName));
    }

    DapJsonObject resultObj;
    if(status == statusOK())
    {
        resultObj.insert(RESULT_KEY, DapJsonValue(createSuccessResult(DapJsonValue(result))));
    }
    else
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(createErrorResult(errorMessage)));
    }

    if(status == statusFAIL())
    {
        dapWarning() << "[PkeyShowCommand] Failed to show private key:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(PkeyShowCommand, "certificate")
