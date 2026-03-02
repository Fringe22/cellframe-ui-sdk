#ifndef DAPGETSRVDEXTVLCOMMAND_H
#define DAPGETSRVDEXTVLCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexTvlCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexTvlCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXTVLCOMMAND_H

