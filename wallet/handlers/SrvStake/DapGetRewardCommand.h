#ifndef DAPGETREWARDCOMMAND_H
#define DAPGETREWARDCOMMAND_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapGetRewardCommand : public DapAbstractCommand
{
public:
    explicit DapGetRewardCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETREWARDCOMMAND_H 