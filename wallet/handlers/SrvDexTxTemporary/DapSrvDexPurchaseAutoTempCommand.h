#ifndef DAPSRVDEXPURCHASEAUTOTEMPCOMMAND_H
#define DAPSRVDEXPURCHASEAUTOTEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex purchase_auto
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexPurchaseAutoTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexPurchaseAutoTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXPURCHASEAUTOTEMPCOMMAND_H

