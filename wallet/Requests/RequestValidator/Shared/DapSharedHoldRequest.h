#ifndef DAPSHAREDHOLDREQUEST_H
#define DAPSHAREDHOLDREQUEST_H

#include "../../DapRequestBase.h"

class DapSharedHoldRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapSharedHoldRequest(QObject *parent = nullptr);
    explicit DapSharedHoldRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPSHAREDHOLDREQUEST_H

