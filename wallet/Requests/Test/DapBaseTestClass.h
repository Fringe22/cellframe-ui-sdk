#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include "../../Helpers/CommandKeys.h"

class DapBaseTestClass : public QObject
{
    Q_OBJECT

public:
    explicit DapBaseTestClass(QObject *parent = nullptr);
    virtual ~DapBaseTestClass();

protected:
    const QString DEFAULT_NODE_URL = "95.174.106.170:8081";
    const QString DEFAULT_NETWORK = "Backbone";
    const QString DEFAULT_WALLET = "default";

    virtual QVariantMap getDefaultParams() const;
}; 
