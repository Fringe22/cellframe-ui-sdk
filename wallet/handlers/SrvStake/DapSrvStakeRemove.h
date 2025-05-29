#pragma once

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTextCodec>
#include <QCoreApplication>
#include <QFile>
#include <QProcess>
#include <QTimer>

#include "DapAbstractCommand.h"

class DapSrvStakeRemove : public DapAbstractCommand
{
public:
    explicit DapSrvStakeRemove(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

