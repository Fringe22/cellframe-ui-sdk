#include "DapAbstractDataManager.h"
#include "DapServiceControllerBase.h"
#include "DapDataManager.h"

DapAbstractDataManager::DapAbstractDataManager(DapServiceControllerBase *serviceController)
    : QObject{}
    , m_serviceController(serviceController)
    , m_dataManager(m_serviceController->getDataManager())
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
