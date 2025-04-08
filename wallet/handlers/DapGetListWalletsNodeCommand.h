#pragma once

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>

#include "DapWallet.h"
#include "DapAbstractCommand.h"

class DapGetListWalletsNodeCommand : public DapAbstractCommand
{
public:
    DapGetListWalletsNodeCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QString BACKUP = "Backup";
    const QString REGULAR_WALLET_ACTIVE = R"(^Wallet: (\S+)( \((\S+)\))?)";
};
