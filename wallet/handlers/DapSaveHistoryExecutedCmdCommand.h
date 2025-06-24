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

public:
    DapSaveHistoryExecutedCmdCommand(const QString &asServicename, QObject *parent = nullptr);
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSAVEHISTORYEXECUTEDCMDCOMMAND_H
