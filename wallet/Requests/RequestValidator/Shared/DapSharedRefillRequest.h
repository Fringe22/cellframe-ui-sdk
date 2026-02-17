#ifndef DAPSHAREDREFILLREQUEST_H
#define DAPSHAREDREFILLREQUEST_H

#include "../../DapRequestBase.h"

class DapSharedRefillRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapSharedRefillRequest(QObject *parent = nullptr);
    explicit DapSharedRefillRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPSHAREDREFILLREQUEST_H

