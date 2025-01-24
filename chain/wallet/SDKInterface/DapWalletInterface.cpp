#include "DapWalletInterface.h"

const QMap<QString, uint64_t> DapWalletInterface::NETWORKS_ID = {{QString("Backbone"), 0x0404202200000000}
                                                                ,{QString("KelVPN"), 0x1807202300000000}
                                                                ,{QString("mileena"), 0x000000000000cccc}
                                                                ,{QString("raiden"), 0x000000000000bbbb}
                                                                ,{QString("riemann"), 0x000000000000dddd}
                                                                ,{QString("subzero"), 0x000000000000acca}};

QJsonArray DapWalletInterface::getWalletList()
{
    auto getWalletList = [](const std::string& path) -> QMap<QString, fs::path>
    {
        QMap<QString, fs::path> result;
        if (!fs::exists(path))
        {
            return result;
        }
        if (!fs::is_directory(path))
        {
            return result;
        }
        for (const auto& entry : fs::directory_iterator(path)) {
            if (fs::is_regular_file(entry.status()))
            {
                fs::path file = entry.path();
                std::string extension = file.extension();
                if(extension != ".dwallet")
                {
                    continue;
                }
                std::string fileName = file.stem();
                result.insert(fileName.c_str(), file);
            }
        }
        return result;
    };

    auto localMap = getWalletList(cellframe_node::getCellframeNodeInterface(Dap::NodeMode::LOCAL_MODE.toStdString())->getWalletPath());
    auto remoteMap = getWalletList(cellframe_node::getCellframeNodeInterface(Dap::NodeMode::REMOTE_MODE.toStdString())->getWalletPath());

    QMap<QString,fs::path> resultMap;
    resultMap.insert(localMap);
    resultMap.insert(remoteMap);

    QJsonArray walletsArray;

    for(const auto &key: resultMap.keys())
    {
        QJsonObject walletObj;
        walletObj.insert(Dap::JsonKeys::NAME, key);
        walletObj.insert(Dap::JsonKeys::PATH, resultMap[key].parent_path().c_str());
        QString status = getWalletStatus(resultMap[key]);
        if(status == Dap::WalletStatus::INVALID_KEY)
        {
            qWarning() << QString("Wallet %1 has a problem. Status: %2").arg(key).arg(status);
            continue;
        }
        walletObj.insert("status", status);
        walletsArray.append(walletObj);
    }

    return walletsArray;
}

QString DapWalletInterface::getWalletStatus(const fs::path &file)
{
    unsigned int res = 0;
    std::string parentPath = file.parent_path().string();
    const char *a_wallet_path = parentPath.c_str();
    std::string fileName = file.filename().string();
    const char *l_file_name = fileName.c_str();
    dap_chain_wallet_t *l_wallet = dap_chain_wallet_open(l_file_name, a_wallet_path, &res);
    QString result;
    if (l_wallet)
    {
        if(l_wallet->flags & DAP_WALLET$M_FL_ACTIVE)
        {
            result = Dap::WalletStatus::ACTIVE_KEY;
        }
    }
    else
    {
        if(res == 4)
        {
            result = Dap::WalletStatus::NON_ACTIVE_KEY;
        }
        else if(res != 0)
        {
            result = Dap::WalletStatus::INVALID_KEY;
        }
    }
    dap_chain_wallet_close(l_wallet);
    return result;
}

QString DapWalletInterface::getWalletAddress(const QString& walletName, const QString& walletPath, const QString& networkName)
{
    unsigned int res = 0;
    QString fileName = walletName + ".dwallet";
    std::string stdWalletPath = walletPath.toStdString();
    const char *a_wallet_path = stdWalletPath.c_str();
    std::string stdWalletFile = fileName.toStdString();
    const char *l_file_name = stdWalletFile.c_str();
    dap_chain_wallet_t *l_wallet = dap_chain_wallet_open(l_file_name, a_wallet_path, &res);
    QString result;
    if (l_wallet)
    {
        dap_chain_net_id_t l_net_id = {.uint64 = NETWORKS_ID.value(networkName)};
        dap_chain_addr_t *l_addr = dap_chain_wallet_get_addr(l_wallet, l_net_id);
        std::string l_addr_str(dap_chain_addr_to_str_static(l_addr));
        result = QString(l_addr_str.c_str());
    }
    dap_chain_wallet_close(l_wallet);
    return result;
}

QPair<bool, QString> DapWalletInterface::createWallet(const QString &walletName, const QString &walletPath, const QString &hash, const QString &password)
{

}

dap_enc_key_t *DapWalletInterface::getWalletKey(const QString& walletPath, const QString &walletPassword)
{
    std::string stdWalletPath = walletPath.toStdString();
    const char *s_wallet_path = stdWalletPath.c_str();
    std::string stdWalletPass = walletPassword.toStdString();
    const char *s_wallet_password = stdWalletPass.c_str();
    dap_enc_key_t *s_key = NULL;

    dap_chain_wallet_t *s_wallet = dap_chain_wallet_open_file(s_wallet_path, s_wallet_password, NULL);
    if(!s_wallet) {
        qWarning()<<"Can't open wallet " << s_wallet_path;
        return s_key;
    }

    s_key = dap_chain_wallet_get_key(s_wallet, 0);
    dap_chain_wallet_close(s_wallet);

    return s_key;
}
