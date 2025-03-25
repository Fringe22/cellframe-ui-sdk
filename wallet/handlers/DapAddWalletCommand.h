/****************************************************************************
**
** This file is part of the libdap-qt-ui-chain-wallet library.
**
** The class implements the functionality of creating a new wallet.
**
****************************************************************************/

#ifndef DAPADDWALLETCOMMAND_H
#define DAPADDWALLETCOMMAND_H

#include "DapAbstractCommand.h"

class DapAddWalletCommand : public DapAbstractCommand
{
public:

    static const QString SUCCESS;
    static const QString MESSAGE;
    static const QString WALLET_NAME;

    static const QString SIGNATURE_TYPE;
    static const QString USE_EXISTING;

    explicit DapAddWalletCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPADDWALLETCOMMAND_H
