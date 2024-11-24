#ifndef DAPLEDGERTXHASHCOMMAND_H
#define DAPLEDGERTXHASHCOMMAND_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapLedgerTxHashCommand : public DapAbstractCommand
{
public:
    explicit DapLedgerTxHashCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPLEDGERTXHASHCOMMAND_H
