#include "DapAbstractDataManager.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"

DapAbstractDataManager::DapAbstractDataManager(DapDataManager *dataManager)
    : QObject{}
    , m_dataManager(dataManager)
{
    connect(m_dataManager, &DapDataManager::networkListChanged, this, [this] {
        if(!m_isFirstNetSignal)
        {
            m_isFirstNetSignal = true;
            initManager();
        }
    });
}

void DapAbstractDataManager::initManager() {}
