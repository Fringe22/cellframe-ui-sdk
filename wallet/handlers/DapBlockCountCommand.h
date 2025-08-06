#ifndef DAPBLOCKCOUNTCOMMAND_H
#define DAPBLOCKCOUNTCOMMAND_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapBlockCountCommand : public DapAbstractCommand
{
public:
    explicit DapBlockCountCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPBLOCKCOUNTCOMMAND_H 