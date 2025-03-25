#include "DapAbstractDataManager.h"
#include "DapService.h"
#include "DapDataManagerController.h"

DapAbstractDataManager::DapAbstractDataManager(DapServiceControllerBase *serviceController)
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
