#ifndef DAPNETWORKSINGLESYNCCOMMAND_H
#define DAPNETWORKSINGLESYNCCOMMAND_H


/****************************************************************************
**
** This file is part of the libdap-qt-ui-chain-wallet library.
**
** The class implements the functionality of creating a new wallet.
**
****************************************************************************/

#ifndef DapNetworkSingleSyncCommand_H
#define DapNetworkSingleSyncCommand_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"
#include "DapNetwork.h"


class DapNetworkSingleSyncCommand : public DapAbstractCommand
{
public:
    static const QString NETWORK_NAME;
    static const QString SUCCESS;
    static const QString STATE;

    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    explicit DapNetworkSingleSyncCommand(const QString &asServicename, QObject *parent, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
    /// Reply from service.
    /// @details Performed on the service side.
    /// @return Service reply.
    void replyFromService() override;
    };

#endif // DapNetworkSingleSyncCommand_H

#endif // DAPNETWORKSINGLESYNCCOMMAND_H
