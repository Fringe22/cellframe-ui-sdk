#ifndef DAPMEMPOOLPROCESSCOMMAND_H
#define DAPMEMPOOLPROCESSCOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"

class DapMempoolProcessCommand : public DapAbstractCommand
{
public:

    DapMempoolProcessCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPMEMPOOLPROCESSCOMMAND_H
