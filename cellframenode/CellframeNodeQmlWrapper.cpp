#include "CellframeNodeQmlWrapper.h"

QString stdStringConvert(const std::string& str)
{
    return QString::fromUtf8(str.data(), int(str.size()));
}


CellframeNodeQmlWrapper::CellframeNodeQmlWrapper(QQmlApplicationEngine *engine, QObject *parent)
    : QObject{parent},
    m_engine(engine)
{
    m_engine->rootContext()->setContextProperty("cellframeNodeWrapper", this);
}

bool CellframeNodeQmlWrapper::nodeInstalled() const
{
    return cellframe_node::getCellframeNodeInterface("local")->nodeInstalled();
}

bool CellframeNodeQmlWrapper::nodeServiceLoaded() const
{
    return cellframe_node::getCellframeNodeInterface("local")->nodeServiceLoaded();
}

bool CellframeNodeQmlWrapper::nodeRunning() const
{
    return cellframe_node::getCellframeNodeInterface("local")->nodeRunning();
}

QString CellframeNodeQmlWrapper::nodeVersion() const
{
    return stdStringConvert(cellframe_node::getCellframeNodeInterface("local")->nodeVersion().version);
}
