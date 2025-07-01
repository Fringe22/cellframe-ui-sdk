#pragma once

#include <QObject>
#include "DapServiceControllerBase.h"

class DapDataManager;

class DapAbstractDataManager : public QObject
{
    Q_OBJECT
public:
    explicit DapAbstractDataManager(DapDataManager* dataManager);
    virtual void updateData() {};
    virtual void cleareData() {};

protected slots:
    virtual void netListChangedSlot();
protected:
    virtual void initManager();
protected:
    DapDataManager* m_dataManager = nullptr;
private:
    bool m_isFirstNetSignal = false;
};
