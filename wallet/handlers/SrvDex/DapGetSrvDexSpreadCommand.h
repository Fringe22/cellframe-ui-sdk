#ifndef DAPGETSRVDEXSPREADCOMMAND_H
#define DAPGETSRVDEXSPREADCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexSpreadCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexSpreadCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXSPREADCOMMAND_H

