#include "DapAbstractDataManager.h"
#include "DapDataManager.h"

DapAbstractDataManager::DapAbstractDataManager(DapDataManager *dataManager)
    : QObject{}
    , m_dataManager(dataManager)
{
    connect(m_dataManager, &DapDataManager::networkListChanged, this, &DapAbstractDataManager::netListChangedSlot);
}

void DapAbstractDataManager::netListChangedSlot()
{
    if(!m_isFirstNetSignal)
    {
        m_isFirstNetSignal = true;
        initManager();
    }
}

void DapAbstractDataManager::initManager() {}

const NodeConfig& DapAbstractDataManager::nodeConfig() const
{
    Q_ASSERT_X(m_dataManager, "DapAbstractDataManager", "DataManager is null");
    return m_dataManager->nodeConfig();
}
