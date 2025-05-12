#ifndef DAPGETLISTNETWORKSCOMMAND_H
#define DAPGETLISTNETWORKSCOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"
#include "DapNetwork.h"

class DapGetListNetworksCommand : public DapAbstractCommand
{

public:
    DapGetListNetworksCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETLISTNETWORKSCOMMAND_H
