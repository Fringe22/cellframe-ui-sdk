#ifndef DAPGETSRVDEXMARKETRATECOMMAND_H
#define DAPGETSRVDEXMARKETRATECOMMAND_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetSrvDexMarketRateCommand : public DapAbstractCommand
{
public:
    DapGetSrvDexMarketRateCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETSRVDEXMARKETRATECOMMAND_H

