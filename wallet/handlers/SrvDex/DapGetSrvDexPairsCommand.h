#ifndef DAPGETSRVDEXPAIRSCOMMAND_H
#define DAPGETSRVDEXPAIRSCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexPairsCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexPairsCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXPAIRSCOMMAND_H

