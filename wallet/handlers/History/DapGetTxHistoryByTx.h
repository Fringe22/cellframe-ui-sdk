#ifndef DAPGETTXHISTORYBYTX_H
#define DAPGETTXHISTORYBYTX_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class DapGetTxHistoryByTx : public DapAbstractCommand
{
public:
    explicit DapGetTxHistoryByTx(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETTXHISTORYBYTX_H 