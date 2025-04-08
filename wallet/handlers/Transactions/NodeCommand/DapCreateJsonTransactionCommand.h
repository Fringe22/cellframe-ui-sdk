#pragma once

#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapCreateJsonTransactionCommand : public DapAbstractCommand
{
public:
    DapCreateJsonTransactionCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

protected:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(hash: ([a-zA-Z0-9]+))");
    const QRegularExpression REGULAR_JSON = QRegularExpression("{((?>[^{}]+|(?R))*)}");

    const QString SUCCESS = "success";
    const QString MESSAGE = "message";
    const QString HASH = "tx_hash";
};

