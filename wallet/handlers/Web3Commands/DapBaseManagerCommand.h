#pragma once

#include "handlers/DapAbstractCommand.h"
#include "DataManager/DapDataManager.h"

class DapBaseManagerCommand : public DapAbstractCommand
{
public:
    DapBaseManagerCommand(const QString &asServicename, QObject* dataManager = nullptr);

protected:
    DapDataManager* getDataManager();

private:
    QPointer<DapDataManager> m_dataManager = nullptr;
};

