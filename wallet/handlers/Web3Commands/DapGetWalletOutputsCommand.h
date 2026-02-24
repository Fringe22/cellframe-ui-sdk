#pragma once

#include "DapAbstractCommand.h"
#include <QVariantMap>
#include <QByteArray>
#include <QString>

class DapGetWalletOutputsCommand : public DapAbstractCommand
{
public:
    explicit DapGetWalletOutputsCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    DapJsonArray calculateChange(const QVariantMap& data, const QString& nodeUrl, QString& errorMessage);
    QByteArray walletOutputsProcessing(const QByteArray& resultOutputs, const QString& amount,
                                       const QString& token, bool isNative = true);
};
