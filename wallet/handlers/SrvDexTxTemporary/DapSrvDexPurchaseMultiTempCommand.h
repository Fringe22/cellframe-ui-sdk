#ifndef DAPSRVDEXPURCHASEMULTITEMPCOMMAND_H
#define DAPSRVDEXPURCHASEMULTITEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex purchase_multi
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexPurchaseMultiTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexPurchaseMultiTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXPURCHASEMULTITEMPCOMMAND_H

