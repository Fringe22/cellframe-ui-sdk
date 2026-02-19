#include "ExportPublicCertificateToMempoolCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "ExportPublicCertificateToMempoolCommand"

ExportPublicCertificateToMempoolCommand::ExportPublicCertificateToMempoolCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[ExportPublicCertificateToMempoolCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue ExportPublicCertificateToMempoolCommand::executeCommand(const DapJsonObject& params)
{
    std::string errorMessage = "Export to mempool functionality not yet implemented";
    std::string status = statusOK();
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    if(network.empty())
    {
        network = "kelvin-testnet";
    }

    dapDebug() << "[ExportPublicCertificateToMempoolCommand] Exporting certificate:" << certName.c_str() << "to mempool on network:" << network.c_str();

    std::string command = "mempool_add_ca -net " + network + " -ca_name " + certName;
    std::string cmdResult = requestToNode(command);

    DapJsonObject result;
    result.insert("network", DapJsonValue(network));
    result.insert("certName", DapJsonValue(certName));
    result.insert("status", DapJsonValue("submitted"));
    if(!cmdResult.empty())
    {
        result.insert("response", DapJsonValue(cmdResult));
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
        dapWarning() << "[ExportPublicCertificateToMempoolCommand] Failed to export certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(ExportPublicCertificateToMempoolCommand, "certificate")
