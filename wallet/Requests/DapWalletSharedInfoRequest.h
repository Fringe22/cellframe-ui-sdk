#ifndef DAPWALLETSHAREDINFOREREQUEST_H
#define DAPWALLETSHAREDINFOREREQUEST_H

#include "DapRequestBase.h"

class DapWalletSharedInfoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapWalletSharedInfoRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPWALLETSHAREDINFOREREQUEST_H