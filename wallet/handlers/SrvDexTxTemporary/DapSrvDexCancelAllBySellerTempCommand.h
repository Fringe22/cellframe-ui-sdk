#ifndef DAPSRVDEXCANCELALLBYSELLERTEMPCOMMAND_H
#define DAPSRVDEXCANCELALLBYSELLERTEMPCOMMAND_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

/**
 * @brief Temporary CLI-based command for srv_dex cancel_all_by_seller
 * 
 * Workaround until proper tx composers are implemented
 */
class DapSrvDexCancelAllBySellerTempCommand : public DapAbstractCommand
{
public:
    DapSrvDexCancelAllBySellerTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPSRVDEXCANCELALLBYSELLERTEMPCOMMAND_H

