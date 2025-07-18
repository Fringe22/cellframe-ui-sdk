#include "DapNetworksManagerBase.h"
#include <QStringList>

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

void DapNetworksManagerBase::setNetList(const QStringList &list)
{
    m_netList = list;
    m_netList.sort();
    emit networkListChanged();
}

void DapNetworksManagerBase::netListClear()
{
    m_netList.clear();
    emit networkListChanged();
}

