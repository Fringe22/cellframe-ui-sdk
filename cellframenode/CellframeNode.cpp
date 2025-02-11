#include <iostream>
#include "CellframeNode.h"

#if (defined (LINUX) || defined (__linux__))
#include "./os/linux/CellframeNodeLinuxImpl.h"
#endif

#ifdef Q_OS_WINDOWS
#include "./os/windows/CellframeNodeWindowsImpl.h"
#endif

#ifdef Q_OS_MACOS
#include "./os/macos/CellframeNodeMacosImpl.h"
#endif

namespace cellframe_node {



std::shared_ptr<ICellframeNode> getCellframeNodeInterface(std::string node_address)
{
    #if (defined (LINUX) || defined (__linux__))
//        std::cout << "Requested Linux Node interface to "<<node_address<<std::endl;
        return std::shared_ptr<ICellframeNode> (new CellframeNodeLinuxImpl(node_address));
    #endif

    #if (defined (_WIN32))
//        std::cout << "Requested Windows Node interface to "<<node_address<<std::endl;
        return std::shared_ptr<ICellframeNode> (new CellframeNodeWindowsImpl(node_address));
    #endif

    #if (defined (Q_OS_MACOS))
//        std::cout << "Requested MacOS Node interface to "<<node_address<<std::endl;
        return std::shared_ptr<ICellframeNode> (new CellframeNodeMacosImpl(node_address));
    #endif
}

namespace notify
{

void CellframeNotificationChannel::addNotifyDataCallback(CellframeNotificationChannel::notify_callback_t callback) {
    this->m_dataCallbacks.push_back(callback);
}

void CellframeNotificationChannel::addNotifyStatusCallback(notify_status_callback_t callback) {
    this->m_statusCallbacks.push_back(callback);
}

void CellframeNotificationChannel::notifyAllCallbacks(const std::string &data){
    for (const auto &callback : m_dataCallbacks) callback(data);
}

void CellframeNotificationChannel::notifyStatusCallbacks(const E_NOTIFY_STATUS &status){
    for (const auto &callback : m_statusCallbacks) callback(status);
}

} // namespace notify


}
