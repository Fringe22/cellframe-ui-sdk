#include "DapBaseManagerCommand.h"
#include "TransactionModule/CommandRouter.h"
#include "DataManager/DapDataManager.h"


DapBaseManagerCommand::DapBaseManagerCommand(const QString &asServicename, QObject* /*unused*/)
    : DapAbstractCommand(asServicename)
{
}

IManagerProvider* DapBaseManagerCommand::getManagerProvider()
{
    auto* router = CommandRouter::instance();
    Q_ASSERT_X(router->isInitialized(), "DapBaseManagerCommand", "CommandRouter not initialized");
    return router->dataManager();
}

