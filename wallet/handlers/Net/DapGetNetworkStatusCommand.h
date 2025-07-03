#ifndef DAPGETNETWORKSTATUSCOMMAND_H
#define DAPGETNETWORKSTATUSCOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"

class DapGetNetworkStatusCommand : public DapAbstractCommand
{
public:
    
    static const QString NAME;
    static const QString STATE;
    static const QString TARGET_STATE;
    static const QString ACTIVE_LINKS_COUNT;
    static const QString LINKS_COUNT;
    static const QString NODE_ADDRESS;
    
    DapGetNetworkStatusCommand(const QString &asServicename, QObject *parent = nullptr);

    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETNETWORKSTATUSCOMMAND_H
