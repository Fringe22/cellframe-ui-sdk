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
    QFile * m_file{nullptr};

private:

    const QString cmdHistory = Dap::UiSdkDefines::DEFAULT_DATA_PATH + "/cmd_history.ini";

public:
    DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
