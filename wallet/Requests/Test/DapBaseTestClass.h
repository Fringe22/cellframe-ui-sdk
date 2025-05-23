#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include "CommandKeys.h"

class DapBaseTestClass : public QObject
{
    Q_OBJECT

protected:
    const QString DEFAULT_NODE_URL = "dev.rpc.cellframe.net ";
    const QString DEFAULT_NETWORK = "Backbone";
    const QString DEFAULT_WALLET = "default";

    QVariantMap getDefaultParams() const {
        QVariantMap params;
        params[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
        params[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
        return params;
    }
}; 
