#include "DapNetworksManagerBase.h"
#include <QStringList>

DapNetworksManagerBase::DapNetworksManagerBase(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
{}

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

