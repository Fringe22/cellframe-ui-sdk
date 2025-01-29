#ifndef DAPGETHISTORYEXECUTEDCMDCOMMAND_H
#define DAPGETHISTORYEXECUTEDCMDCOMMAND_H

#include <QProcess>
#include <QFile>
#include <QDir>

#include "DapAbstractCommand.h"
#include "DapPathDefines.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

class DapGetHistoryExecutedCmdCommand : public DapAbstractCommand
{
    /// Command history file.
    QFile * m_File {nullptr};

private:

    const QString cmdHistory = Dap::UiSdkDefines::DataFolders::CMD_HISTORY_PATH;

public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    /// @param asCliPath The path to cli nodes.
    DapGetHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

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

#endif // DAPGETHISTORYEXECUTEDCMDCOMMAND_H
