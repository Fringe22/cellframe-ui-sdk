#ifndef DAPSHAREDSIGNREQUEST_H
#define DAPSHAREDSIGNREQUEST_H

#include "../../DapRequestBase.h"

class DapSharedSignRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapSharedSignRequest(QObject *parent = nullptr);
    explicit DapSharedSignRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPSHAREDSIGNREQUEST_H