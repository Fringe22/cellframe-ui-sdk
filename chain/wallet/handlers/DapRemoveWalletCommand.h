/****************************************************************************
**
** This file is part of the libdap-qt-ui-chain-wallet library.
**
** The class implements the functionality of creating a new wallet.
**
****************************************************************************/

#ifndef DAPREMOVEWALLETCOMMAND_H
#define DAPREMOVEWALLETCOMMAND_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"
#include <filesystem>

namespace fs = std::filesystem;
class DapRemoveWalletCommand : public DapAbstractCommand
{
public:

    static const QString SUCCESS;
    static const QString MESSAGE;

    explicit DapRemoveWalletCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

private:

    QString WALLETS_PATH;
    QString getWalletsDir();

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPREMOVEWALLETCOMMAND_H
