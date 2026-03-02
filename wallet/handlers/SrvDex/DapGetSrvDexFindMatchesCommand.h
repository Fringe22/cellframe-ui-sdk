#ifndef DAPGETSRVDEXFINDMATCHESCOMMAND_H
#define DAPGETSRVDEXFINDMATCHESCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexFindMatchesCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexFindMatchesCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXFINDMATCHESCOMMAND_H


