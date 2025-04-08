#pragma once

#include <QObject>
#include "DapServiceControllerBase.h"

class DapDataManager;

class DapAbstractDataManager : public QObject
{
    Q_OBJECT
public:
    explicit DapAbstractDataManager(DapServiceControllerBase* serviceController);
    virtual void updateData() {};
    virtual void cleareData() {};
protected:
    virtual void initManager();
protected:
    DapServiceControllerBase* m_serviceController = nullptr;
    DapDataManager* m_dataManager = nullptr;
private:
    bool m_isFirstNetSignal = false;
};
