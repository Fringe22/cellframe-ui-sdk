#pragma once

#include "DapAbstractCommand.h"
#include "DapDataManager.h"

class DapBaseManagerCommand : public DapAbstractCommand
{
public:
    DapBaseManagerCommand(const QString &asServicename, QObject* dataManager = nullptr);

protected:
    DapDataManager* getDataManager();

private:
    QPointer<DapDataManager> m_dataManager = nullptr;
};

