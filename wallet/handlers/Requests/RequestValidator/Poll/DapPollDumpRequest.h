#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapPollDumpRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapPollDumpRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
