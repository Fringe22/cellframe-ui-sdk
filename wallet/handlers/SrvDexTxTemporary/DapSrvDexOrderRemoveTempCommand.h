#ifndef DAPSRVDEXORDERREMOVETEMPCOMMAND_H
#define DAPSRVDEXORDERREMOVETEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex order remove
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexOrderRemoveTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexOrderRemoveTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXORDERREMOVETEMPCOMMAND_H

