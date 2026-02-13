#ifndef DAPGETSRVDEXSTATUSCOMMAND_H
#define DAPGETSRVDEXSTATUSCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexStatusCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexStatusCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXSTATUSCOMMAND_H

