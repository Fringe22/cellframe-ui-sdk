#ifndef DAPSRVDEXORDERUPDATETEMPCOMMAND_H
#define DAPSRVDEXORDERUPDATETEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex order update
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexOrderUpdateTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexOrderUpdateTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXORDERUPDATETEMPCOMMAND_H

