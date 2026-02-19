#include "AddSignatureToCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "AddSignatureToCertificateCommand"

AddSignatureToCertificateCommand::AddSignatureToCertificateCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[AddSignatureToCertificateCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue AddSignatureToCertificateCommand::executeCommand(const DapJsonObject&)
{
    dapWarning() << "[AddSignatureToCertificateCommand] Add signature to certificate command is not yet implemented";
    std::string errorMessage = "AddSignatureToCertificate command is not yet implemented";

    DapJsonObject resultObj = createErrorResult(errorMessage);
    DapJsonObject resultWrapper;
    resultWrapper.insert(RESULT_KEY, DapJsonValue(resultObj));

    return DapJsonValue(resultWrapper);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(AddSignatureToCertificateCommand, "certificate")
