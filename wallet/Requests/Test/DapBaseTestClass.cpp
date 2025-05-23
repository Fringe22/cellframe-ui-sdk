#include "DapBaseTestClass.h"
#include "CommandKeys.h"
#include <QDebug>

DapBaseTestClass::DapBaseTestClass(QObject *parent)
    : QObject(parent)
{
    qDebug() << "DapBaseTestClass constructor";
    qDebug() << "Default network:" << DEFAULT_NETWORK;
    qDebug() << "Default node URL:" << DEFAULT_NODE_URL;
}

DapBaseTestClass::~DapBaseTestClass()
{
}

QVariantMap DapBaseTestClass::getDefaultParams() const
{
    qDebug() << "\n=== Getting Default Parameters ===";
    qDebug() << "Default network constant:" << DEFAULT_NETWORK;
    qDebug() << "Default node URL constant:" << DEFAULT_NODE_URL;
    
    QVariantMap params;
    params[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    params[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    
    qDebug() << "Created params:";
    qDebug() << "  Network:" << params[Dap::KeysParam::NETWORK_NAME].toString();
    qDebug() << "  Node URL:" << params[Dap::KeysParam::NODE_URL].toString();
    
    return params;
}

#include "moc_DapBaseTestClass.cpp" 