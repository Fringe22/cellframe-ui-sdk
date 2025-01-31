#ifndef DAPCREATEPASSFORWALLET_H
#define DAPCREATEPASSFORWALLET_H

#include "DapAbstractCommand.h"
#include <QRegularExpression>
#include "SDKInterface/DapWalletInterface.h"

class DapCreatePassForWallet : public DapAbstractCommand
{
public:
    DapCreatePassForWallet(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QString SUCCESSFULL_MESSAGE = "successfully converted";
};

#endif // DAPCREATEPASSFORWALLET_H
