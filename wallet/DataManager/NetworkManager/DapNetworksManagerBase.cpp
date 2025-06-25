#include "DapNetworksManagerBase.h"

DapNetworksManagerBase::DapNetworksManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
{}

void DapNetworksManagerBase::updateNetsInfo(const NetworkInfo& info)
{
    bool found = false;
    for (int i = 0; i < m_netsInfo.size(); ++i)
    {
        if (m_netsInfo[i].networkName == info.networkName)
        {
            m_netsInfo[i] = info;
            found = true;
            break;
        }
    }
    
    if (!found)
    {
        m_netsInfo.append(info);
    }

}
