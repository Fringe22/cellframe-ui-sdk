#ifndef DAPADDNODECOMMAND_H
#define DAPADDNODECOMMAND_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"
#include "Factory/DapWorkerFactory.h"

class DapAddNodeCommand : public DapAbstractCommand
{
public:
    explicit DapAddNodeCommand(const QString &asServicename, QObject *parent = nullptr);

    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPADDNODECOMMAND_H
