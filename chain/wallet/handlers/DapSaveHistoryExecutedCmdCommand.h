#ifndef DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
#define DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H

#include <QFile>
#include <QDir>

#include "DapAbstractCommand.h"
#include "DapPathDefines.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

class DapSaveHistoryExecutedCmdCommand : public DapAbstractCommand
{
    /// Command history file.
    QFile * m_File{nullptr};

private:

    const QString cmdHistory = Dap::UiSdkDefines::DEFAULT_DATA_PATH + "/cmd_history.ini";

public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    /// @param asCliPath The path to history file.
    DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
};

#endif // DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
