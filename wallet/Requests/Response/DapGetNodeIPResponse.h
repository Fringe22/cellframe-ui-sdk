#pragma once

#include <QString>
#include <QMap>
#include <QPair>

#include "RequestValidator/Node/DapNodeListRequest.h"

class DapGetNodeIPResponse : public DapNodeListRequest
{
public:
    DapGetNodeIPResponse(QObject *parent = nullptr);
    explicit DapGetNodeIPResponse(const OperationContext& context, QObject *parent = nullptr);

    // Returns map: nodeAddr -> (IP, port)
    QMap<QString, QPair<QString, int>> getNodeIPs(const QVariantMap& a_params);
};


