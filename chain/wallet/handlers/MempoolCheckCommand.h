#pragma once

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class MempoolCheckCommand : public DapAbstractCommand
{
public:

    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    explicit MempoolCheckCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QString IS_MEMPOLL_TEXT = "is present in mempool.main";

    const QString IS_MEMPOOL_KEY = "in_mempool";
    const QString NETWORK_NAME_TEXT = "networkName";
};
