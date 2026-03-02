#ifndef DAPGETSRVDEXVOLUMECOMMAND_H
#define DAPGETSRVDEXVOLUMECOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexVolumeCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexVolumeCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXVOLUMECOMMAND_H

