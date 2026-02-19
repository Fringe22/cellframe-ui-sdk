#ifndef DAPGETSRVDEXSLIPPAGECOMMAND_H
#define DAPGETSRVDEXSLIPPAGECOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexSlippageCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexSlippageCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXSLIPPAGECOMMAND_H

