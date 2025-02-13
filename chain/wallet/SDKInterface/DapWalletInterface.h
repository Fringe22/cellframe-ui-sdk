#ifndef DAPWALLETINTERFACE_H
#define DAPWALLETINTERFACE_H

#include <QJsonArray>
#include <QString>
#include <filesystem>
#include <QDebug>
#include <QMap>
#include <QMultiMap>
#include <QJsonObject>

#include "CellframeNode.h"
#include "CommandKeys.h"
#include "dap_chain_wallet.h"

namespace fs = std::filesystem;

class DapWalletInterface
{
public:
    DapWalletInterface() = default;

    static QJsonArray getWalletList(const QStringList &pathList);
    static QString getWalletStatus(const fs::path &file);
    static QString getWalletAddress(const QString& walletName, const QString& walletPath, const QString& networkName);

    static QPair<bool, QString> createWallet(const QString& walletName, const QString& walletPath, const QString& signature, const QString& hash = "", const QString& password = "");
    static QVariant activateOrDeactivateWallet(const QString &walletName, const QString& walletPath, const QString& command, const QString& ttl = "60", const QString& password = "");
    static bool addPasswordWallet(const QString &walletPath, const QString& walletName, const QString& password = ""); //TODO
    static bool removePasswordWallet(const QString &walletPath, const QString& walletName, const QString& password = ""); //TODO

    static dap_enc_key_t* getWalletKey(const QString &walletPath , const QString &walletPassword = "");

protected:
    static QString getFullWalletPath(const QString& path, const QString& walletName);

    static const QMap<QString, uint64_t> NETWORKS_ID;
};

#endif // DAPWALLETINTERFACE_H
