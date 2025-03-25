#pragma once

#include <QObject>

class DapServiceController;

class DapAbstractDataManager : public QObject
{
    Q_OBJECT
public:
    explicit DapAbstractDataManager(DapServiceController* serviceController);
protected:
    virtual void initManager();
protected:
    DapServiceController* m_serviceController = nullptr;

private:
    bool m_isFirstNetSignal = false;
};
