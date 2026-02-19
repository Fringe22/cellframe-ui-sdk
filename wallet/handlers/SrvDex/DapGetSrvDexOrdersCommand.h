#ifndef DAPGETSRVDEXORDERSCOMMAND_H
#define DAPGETSRVDEXORDERSCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexOrdersCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexOrdersCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXORDERSCOMMAND_H

