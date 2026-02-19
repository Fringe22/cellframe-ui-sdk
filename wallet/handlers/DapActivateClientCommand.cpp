#include "DapActivateClientCommand.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

DapActivateClientCommand::DapActivateClientCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapActivateClientCommand::executeCommand(const DapJsonObject& params)
{
    (void)params;
    return DapJsonValue();
}

REGISTER_COMMAND_READ(DapActivateClientCommand, "general")
