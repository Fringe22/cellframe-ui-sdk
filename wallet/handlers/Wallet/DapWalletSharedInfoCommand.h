#ifndef DAPWALLETSHAREDINFOCOMMAND_H
#define DAPWALLETSHAREDINFOCOMMAND_H

#include "DapAbstractCommand.h"
#include <QRegularExpression>
#include <QString>

class DapWalletSharedInfoCommand : public DapAbstractCommand
{
public:
    explicit DapWalletSharedInfoCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPWALLETSHAREDINFOCOMMAND_H