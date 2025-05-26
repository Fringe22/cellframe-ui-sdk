#include "DapBaseTestClass.h"
#include "Helpers/CommandKeys.h"
#include "dap_events.h"

DapBaseTestClass::DapBaseTestClass(QObject *parent)
    :QObject()
{

}

DapBaseTestClass::~DapBaseTestClass()
{

}

void DapBaseTestClass::eventStart()
{
    dap_events_init(1, 0);
    dap_events_start();
}

QVariantMap DapBaseTestClass::getDefaultParams() const {
    QVariantMap params;
    params[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
    params[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
    return params;
}
