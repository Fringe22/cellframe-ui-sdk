#ifndef DAPWALLETSHAREDLISTREQUEST_H
#define DAPWALLETSHAREDLISTREQUEST_H

#include "DapRequestBase.h"

class DapWalletSharedListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    explicit DapWalletSharedListRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap &params) override;
};

#endif // DAPWALLETSHAREDLISTREQUEST_H