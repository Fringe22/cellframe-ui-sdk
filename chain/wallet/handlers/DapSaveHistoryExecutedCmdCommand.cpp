#include "DapSaveHistoryExecutedCmdCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to history file.
DapSaveHistoryExecutedCmdCommand::DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    DapRpcLocalServer * server = dynamic_cast<DapRpcLocalServer *>(m_parent);
    if(server)
    {
        QDir().mkpath(QFileInfo(m_sCliPath).path());
        m_File = new QFile(m_sCliPath, this);
    }
}

/// Process the notification from the client on the service side.
/// @details Performed on the service side.
/// @param arg1 Command.
/// @param arg2...arg10 Parameters.
void DapSaveHistoryExecutedCmdCommand::notifedFromClient(const QVariant &args)
{
    QStringList params = args.toStringList();


    if (!m_File->open(QIODevice::Append | QIODevice::ReadWrite))
        return;

    m_File->write(params[0].toUtf8() + '\n');
    m_File->close();
}
