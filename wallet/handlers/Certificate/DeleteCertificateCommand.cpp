#include "DeleteCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>
#include <system_error>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "DeleteCertificateCommand"

DeleteCertificateCommand::DeleteCertificateCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
}

DapJsonValue DeleteCertificateCommand::executeCommand(const DapJsonObject& params)
{
    std::string errorMessage;
    std::string status = statusOK();
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[DeleteCertificateCommand] Deleting certificate:" << certName.c_str() << "at path:" << certPath.c_str();

    DapJsonObject result;
    bool exists = std::filesystem::exists(certPath);

    if(exists)
    {
        std::error_code ec;
        if(!std::filesystem::remove(certPath, ec))
        {
            status = statusFAIL();
            errorMessage = "File is not deleted. " + ec.message();
            dapWarning() << errorMessage.c_str();
        }
        else
        {
            status = statusOK();
            errorMessage.clear();
        }
    }
    else
    {
        status = statusFAIL();
        errorMessage = "File does not exist";
    }

    result.insert("status", DapJsonValue(status));
    result.insert("errorMessage", DapJsonValue(errorMessage));
    result.insert("deletedFilePath", DapJsonValue(certPath));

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
        dapWarning() << "[DeleteCertificateCommand] Failed to delete certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DeleteCertificateCommand, "certificate")
