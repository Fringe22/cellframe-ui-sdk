#include "DapPkeyShowDirectCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "DapPkeyShowDirectCommand"

DapPkeyShowDirectCommand::DapPkeyShowDirectCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[DapPkeyShowDirectCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue DapPkeyShowDirectCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();

    if(certPath.empty())
    {
        errorMessage = "Certificate name or path is required";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[DapPkeyShowDirectCommand] Getting public key for certificate:" << certPath.c_str();

    std::string publicKeyResult = getPublicKeyDirect(certPath);
    dapInfo() << "certName pkey for cert" << certPath.c_str() << "result:" << publicKeyResult.c_str();

    DapJsonObject result;
    if(!publicKeyResult.empty() && publicKeyResult.find("0x") != std::string::npos)
    {
        status = statusOK();
        result.insert("fileName", DapJsonValue(certPath));
        result.insert("hash", DapJsonValue(publicKeyResult));
    }
    else
    {
        status = statusFAIL();
        errorMessage = "No such certificate was found";
        result.insert("fileName", DapJsonValue(certPath));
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
        dapWarning() << "[DapPkeyShowDirectCommand] Failed to show public key:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

std::string DapPkeyShowDirectCommand::getPublicKeyDirect(const std::string& certPath)
{
    dapDebug() << "[DapPkeyShowDirectCommand] Getting public key using DapCertificateInterface for:" << certPath.c_str();

    auto [success, publicKey] = DapCertificateInterface::getPublicKeyFromPath(certPath, "hex");

    if(!success)
    {
        dapWarning() << "[DapPkeyShowDirectCommand] Failed to get public key for certificate:" << certPath.c_str();
        return {};
    }

    return publicKey;
}

REGISTER_COMMAND_READ(DapPkeyShowDirectCommand, "certificate")
