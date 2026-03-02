#ifndef DAPGETSRVDEXHISTORYCOMMAND_H
#define DAPGETSRVDEXHISTORYCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexHistoryCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexHistoryCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXHISTORYCOMMAND_H

