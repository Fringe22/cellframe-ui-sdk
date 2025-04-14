#pragma once

#include "handlers/DapAbstractCommand.h"

class DapGetWalletOutputsCommand : public DapAbstractCommand
{
public:
    DapGetWalletOutputsCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QJsonArray calculateChange(const QVariantMap& data, const QString& nodeUrl, QString &errorMessage);
    QByteArray walletOutputsProcessing(const QByteArray &resultOutputs, const QString &amount, const QString &token, bool isNative = true);
};

