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

    const QString cmdHistory = Dap::UiSdkDefines::DEFAULT_DATA_PATH + "/cmd_history.ini";


public:

    DapGetHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETHISTORYEXECUTEDCMDCOMMAND_H
