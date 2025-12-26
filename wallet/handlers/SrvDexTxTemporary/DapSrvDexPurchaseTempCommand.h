#ifndef DAPSRVDEXPURCHASETEMPCOMMAND_H
#define DAPSRVDEXPURCHASETEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex purchase
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexPurchaseTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexPurchaseTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXPURCHASETEMPCOMMAND_H

