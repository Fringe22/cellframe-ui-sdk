#pragma once

#include <QObject>
#include "DapService.h"

class DapAbstractDataManager : public QObject
{
    Q_OBJECT
public:
    explicit DapAbstractDataManager(DapServiceControllerBase* serviceController);
protected:
    virtual void initManager();
protected:
    DapServiceControllerBase* m_serviceController = nullptr;

private:
    bool m_isFirstNetSignal = false;
};
