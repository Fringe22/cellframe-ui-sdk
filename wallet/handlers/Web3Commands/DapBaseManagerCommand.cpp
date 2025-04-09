#include "DapBaseManagerCommand.h"


DapBaseManagerCommand::DapBaseManagerCommand(const QString &asServicename, QObject* parent,  DataManagerCallback handler)
    : DapAbstractCommand(asServicename, parent)
{
    m_dataManagerCallback = handler;
}

DapDataManager *DapBaseManagerCommand::getDataManager()
{
    Q_ASSERT_X(m_dataManagerCallback, "DapBaseManagerCommand", "no data manager added");
    return m_dataManagerCallback();
}

