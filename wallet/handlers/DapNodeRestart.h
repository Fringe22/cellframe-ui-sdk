#ifndef DAPNODERESTART_H
#define DAPNODERESTART_H

#include "DapAbstractCommand.h"
#include <QProcess>

class DapNodeRestart : public DapAbstractCommand
{
public:
    DapNodeRestart(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPNODERESTART_H
