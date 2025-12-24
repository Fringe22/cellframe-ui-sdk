#include "DapBaseManagerCommand.h"


DapBaseManagerCommand::DapBaseManagerCommand(const QString &asServicename, QObject *dataManager)
    : DapAbstractCommand(asServicename)
    , m_managerProvider(dynamic_cast<IManagerProvider*>(dataManager))
{
}

IManagerProvider* DapBaseManagerCommand::getManagerProvider()
{
    Q_ASSERT_X(m_managerProvider, "DapBaseManagerCommand", "no manager provider added");
    return m_managerProvider;
}

