#ifndef DAPWALLETINTERFACE_H
#define DAPWALLETINTERFACE_H

#include <QJsonArray>
#include <QString>
#include <filesystem>

namespace fs = std::filesystem;

class DapWalletInterface
{
public:
    DapWalletInterface() = default;

    static QJsonArray getWalletList();
    static QString getWalletStatus(const fs::path &file);

    static QString getWalletAddress(const QString& walletName, const QString& walletPath, const QString& networkName);

protected:
    static const QMap<QString, uint64_t> NETWORKS_ID;
};

#endif // DAPWALLETINTERFACE_H
