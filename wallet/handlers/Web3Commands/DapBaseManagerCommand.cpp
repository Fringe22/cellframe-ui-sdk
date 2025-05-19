#include "DapBaseManagerCommand.h"


DapBaseManagerCommand::DapBaseManagerCommand(const QString &asServicename, QObject *dataManager)
    : DapAbstractCommand(asServicename)
    , m_dataManager(qobject_cast<DapDataManager*>(dataManager))
{
}

DapDataManager *DapBaseManagerCommand::getDataManager()
{
    Q_ASSERT_X(m_dataManager, "DapBaseManagerCommand", "no data manager added");
    return m_dataManager;
}

