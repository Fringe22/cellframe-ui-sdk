#ifndef DAPGETSRVDEXORDERBOOKCOMMAND_H
#define DAPGETSRVDEXORDERBOOKCOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexOrderBookCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexOrderBookCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXORDERBOOKCOMMAND_H

