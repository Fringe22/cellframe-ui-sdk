#include "DapWorkerFactory.h"
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapWorkerFactory"

void DapWorkerFactory::registerWorker(const std::string& name, Creator creator)
{
    if(m_creators.find(name) == m_creators.end())
    {
        m_creators[name] = std::move(creator);
    }
}

DapAbstractCommand* DapWorkerFactory::createWorker(const std::string& name) const
{
    auto it = m_creators.find(name);
    if(it != m_creators.end())
    {
        return it->second(name);
    }
    dapError() << name << "not found in DapWorkerFactory";
    assert(false && "Command not found in DapWorkerFactory");
    return nullptr;
}
