#pragma once
#include "../DapCreateJsonTransactionCommand.h"
#include "DapCommandStackManager.h"

#include <QMap>
#include <QJsonDocument>

class DapCreateJsonTransactionCommandStack : public DapCreateJsonTransactionCommand
{
public:
    DapCreateJsonTransactionCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapCreateJsonTransactionCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
    QMap<QString, QJsonDocument> m_jsonFiles;
};

