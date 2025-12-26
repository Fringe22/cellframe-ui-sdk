#ifndef DAPSRVDEXMIGRATETEMPCOMMAND_H
#define DAPSRVDEXMIGRATETEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex migrate
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexMigrateTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexMigrateTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXMIGRATETEMPCOMMAND_H

