#ifndef DAPNODECONFIGCONTROLLER_H
#define DAPNODECONFIGCONTROLLER_H

#include "DapAbstractCommand.h"
#include <QProcess>

class DapNodeConfigController : public DapAbstractCommand
{
public:
    DapNodeConfigController(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &arg1 = QVariant(), const QVariant &arg2 = QVariant(),
                             const QVariant &arg3 = QVariant(), const QVariant &arg4 = QVariant(),
                             const QVariant &arg5 = QVariant(), const QVariant &arg6 = QVariant(),
                             const QVariant &arg7 = QVariant(), const QVariant &arg8 = QVariant(),
                             const QVariant &arg9 = QVariant(), const QVariant &arg10 = QVariant()) override;

signals:
    void changeConfig(/*QVariant arg, QString path*/);
};

#endif // DAPNODECONFIGCONTROLLER_H
