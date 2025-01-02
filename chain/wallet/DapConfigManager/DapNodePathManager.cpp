#include "DapNodePathManager.h"

DapNodePathManager::DapNodePathManager( QObject *parent)
    : QObject(parent)
    , m_instMngr(new DapNodeInstallManager(true))
{
    m_target = QString(PROG_TYPE);

    connect(m_instMngr, &DapNodeInstallManager::singnalReadyUpdateToNode, [this] (bool isReady)
    {
        emit checkedUrlSignal(isReady);
    });


    init();
}

DapNodePathManager &DapNodePathManager::getInstance()
{
    static DapNodePathManager instance;
    return instance;
}

bool DapNodePathManager::nodeInstalled()
{
    return cellframe_node::getCellframeNodeInterface("local")->nodeInstalled();
}

void DapNodePathManager::init()
{
    emit nodeInstalledChanged(); // <-- head changes
    checkNeedDownload();
}

void DapNodePathManager::slotReinit()
{
    emit nodeInstalledChanged();
    checkNeedDownload();

    emit signalReinitFinish();
}

QString DapNodePathManager::getUrlForNodeDownload()
{
    return m_instMngr->getUrlForDownload();
}

QString DapNodePathManager::getNodeUrl(const QString& ver)
{
    if(ver.isEmpty())
    {
        return getUrlForNodeDownload();
    }
    return m_instMngr->getUrl(ver);
}

void DapNodePathManager::tryCheckUrl(const QString& url)
{
    m_instMngr->checkUpdateNode(url);
}

void DapNodePathManager::checkNeedDownload()
{
    if(m_target == "GUI")
    {
        if (!cellframe_node::getCellframeNodeInterface("local")->nodeInstalled())
        {
            emit signalIsNeedInstallNode(true, getUrlForNodeDownload());
        }
        else {
            emit signalIsNeedInstallNode(false, "");
        }
    }

}

void DapNodePathManager::slotCheckUpdateNode(QString currentNodeVersion)
{
    m_instMngr->checkUpdateNode(currentNodeVersion);
}
