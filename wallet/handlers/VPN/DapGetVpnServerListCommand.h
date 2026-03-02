#ifndef DAPGETVPNSERVERLISTCOMMAND_H
#define DAPGETVPNSERVERLISTCOMMAND_H

#include <QObject>
#include <QString>
#include <QJsonArray>
#include <QJsonObject>

#include "DapAbstractCommand.h"

class DapGetVpnServerListCommand : public DapAbstractCommand
{
public:
    explicit DapGetVpnServerListCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param args Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPGETVPNSERVERLISTCOMMAND_H


