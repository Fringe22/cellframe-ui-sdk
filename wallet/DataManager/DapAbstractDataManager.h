#pragma once

#include <QObject>
#include "NodeConfig.h"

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
    
    /**
     * @brief Get current node configuration from DapDataManager
     * Convenience method for derived managers
     */
    const NodeConfig& nodeConfig() const;
    
protected:
    DapDataManager* m_dataManager = nullptr;
    
private:
    bool m_isFirstNetSignal = false;
};
