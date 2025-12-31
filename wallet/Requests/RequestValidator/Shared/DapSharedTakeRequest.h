#ifndef DAPSHAREDTAKEREQUEST_H
#define DAPSHAREDTAKEREQUEST_H

#include "../../DapRequestBase.h"

class DapSharedTakeRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapSharedTakeRequest(QObject *parent = nullptr);
    explicit DapSharedTakeRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPSHAREDTAKEREQUEST_H

