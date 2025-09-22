#ifndef DAPWALLETSHAREDLISTCOMMAND_H
#define DAPWALLETSHAREDLISTCOMMAND_H

#include "DapAbstractCommand.h"
#include <QRegularExpression>
#include <QString>

class DapWalletSharedListCommand : public DapAbstractCommand
{
public:
    explicit DapWalletSharedListCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPWALLETSHAREDLISTCOMMAND_H