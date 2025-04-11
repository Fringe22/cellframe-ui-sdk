#pragma once

#include <QObject>
#include <QDateTime>
#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapCommandStackManager : public DapAbstractCommand
{
    Q_OBJECT
public:
    DapCommandStackManager(const QString &asServicename, QObject *parent = nullptr, DapTransactionBaseCommand *command = nullptr);
    ~DapCommandStackManager();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant());
private:
    // hash generator
    QString getRandomString();
    QString getNewId();
    //==============
private:
    DapTransactionBaseCommand* m_command = nullptr;

};

