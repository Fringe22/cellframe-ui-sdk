#include "DapBaseManagerCommand.h"
#include "TransactionModule/CommandRouter.h"
#include "DataManager/DapDataManager.h"

DapBaseManagerCommand::DapBaseManagerCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

IManagerProvider* DapBaseManagerCommand::getManagerProvider()
{
    auto* router = CommandRouter::instance();
    Q_ASSERT_X(router->isInitialized(), "DapBaseManagerCommand", "CommandRouter not initialized");
    return router->dataManager();
}
