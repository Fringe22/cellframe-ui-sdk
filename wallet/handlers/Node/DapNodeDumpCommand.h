#ifndef DAPNODEDUMPCOMMAND_H
#define DAPNODEDUMPCOMMAND_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapNodeDumpCommand : public DapAbstractCommand
{
public:
    explicit DapNodeDumpCommand(const QString &asServicename, QObject *parent = nullptr);

    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPNODEDUMPCOMMAND_H
