#include "DapAbstractDataManager.h"
#include "DapServiceController.h"
#include "DapDataManagerController.h"

DapAbstractDataManager::DapAbstractDataManager(DapServiceController *serviceController)
    : QObject{}
    , m_serviceController(serviceController)
{
    connect(m_serviceController->getManagerController(), &DapDataManagerController::networkListChanged, this, [this] {
        if(!m_isFirstNetSignal)
        {
            m_isFirstNetSignal = true;
            initManager();
        }
    });
}

void DapAbstractDataManager::initManager() {}
