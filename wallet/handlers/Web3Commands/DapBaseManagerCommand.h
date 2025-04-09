#pragma once

#include "handlers/DapAbstractCommand.h"
#include "DataManager/DapDataManager.h"

class DapBaseManagerCommand : public DapAbstractCommand
{
public:
    using DataManagerCallback = std::function<DapDataManager*()>;
    DapBaseManagerCommand(const QString &asServicename, QObject* parent = nullptr,  DataManagerCallback handler = nullptr);

protected:
    DapDataManager* getDataManager();

private:
    DataManagerCallback m_dataManagerCallback = nullptr;
};

