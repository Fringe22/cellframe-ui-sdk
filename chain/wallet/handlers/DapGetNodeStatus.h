#ifndef DAPGETNODESTATUS_H
#define DAPGETNODESTATUS_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapGetNodeStatus : public DapAbstractCommand
{
public:
    explicit DapGetNodeStatus(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETNODESTATUS_H
