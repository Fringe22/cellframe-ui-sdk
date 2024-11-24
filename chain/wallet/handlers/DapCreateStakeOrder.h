#ifndef DAPCREATESTAKEORDER_H
#define DAPCREATESTAKEORDER_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class DapCreateStakeOrder : public DapAbstractCommand
{
public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    explicit DapCreateStakeOrder(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPCREATESTAKEORDER_H
