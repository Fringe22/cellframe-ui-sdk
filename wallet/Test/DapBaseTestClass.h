 #pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include "Helpers/CommandKeys.h"

class DapBaseTestClass : public QObject
{
    Q_OBJECT

public:
    explicit DapBaseTestClass(QObject *parent = nullptr);
    virtual ~DapBaseTestClass();

protected:
    const QString DEFAULT_NODE_URL = "127.0.0.1:12345";//"95.174.106.170:8081";//"45.77.52.56:80";
    const QString DEFAULT_NETWORK = "Backbone";
    const QString DEFAULT_WALLET = "Rj7J7MjNgdr8DX5ECX48jn6Qyxp6od9eC2FCQxULfF6LQSYWViVvX8FGjRtUGNSgjQUqR5xze2RUkhML39edDSzKqdAwMoNkAkeub7hk";

    virtual QVariantMap getDefaultParams() const
    {
        QVariantMap params;
        params[Dap::KeysParam::NETWORK_NAME] = DEFAULT_NETWORK;
        params[Dap::KeysParam::NODE_URL] = DEFAULT_NODE_URL;
        return params;
    }
}; 
