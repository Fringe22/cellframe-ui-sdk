#ifndef DAPSRVDEXORDERCREATETEMPCOMMAND_H
#define DAPSRVDEXORDERCREATETEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex order create
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexOrderCreateTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexOrderCreateTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXORDERCREATETEMPCOMMAND_H

