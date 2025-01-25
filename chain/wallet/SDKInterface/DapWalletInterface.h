#ifndef DAPWALLETINTERFACE_H
#define DAPWALLETINTERFACE_H

#include <QJsonArray>
#include <QString>
#include <filesystem>
#include <QDebug>
#include <QMap>
#include <QJsonObject>

#include "CellframeNode.h"
#include "CommandKeys.h"
#include "dap_chain_wallet.h"

namespace fs = std::filesystem;

class DapWalletInterface
{
public:
    DapWalletInterface() = default;

    static QJsonArray getWalletList();
    static QString getWalletStatus(const fs::path &file);

    static QString getWalletAddress(const QString& walletName, const QString& walletPath, const QString& networkName);
    static QPair<bool, QString> createWallet(const QString& walletName, const QString& walletPath, const QString& signature, const QString& hash = "", const QString& password = "");

    static dap_enc_key_t* getWalletKey(const QString &walletPath , const QString &walletPassword = "");
protected:
    static const QMap<QString, uint64_t> NETWORKS_ID;
};

#endif // DAPWALLETINTERFACE_H
