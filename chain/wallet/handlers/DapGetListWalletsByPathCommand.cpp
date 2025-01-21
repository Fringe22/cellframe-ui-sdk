#include "DapGetListWalletsByPathCommand.h"
#include <filesystem>
#include <QDebug>
#include <QMap>
#include <QVector>

namespace fs = std::filesystem;

DapGetListWalletsByPathCommand::DapGetListWalletsByPathCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetListWalletsByPathCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto getWalletList = [](const std::string& path) -> QMap<QString, QString>
    {
        QMap<QString, QString> result;
        if (!fs::exists(path))
        {
            return result;
        }
        if (!fs::is_directory(path))
        {
            return result;
        }
        QVector<fs::path> files;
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
                std::string path = file.parent_path().c_str();
                result.insert(fileName.c_str(), path.c_str());
            }
        }
        return result;
    };

    auto localMap = getWalletList(cmdList->getWalletPath(Dap::NodeMode::LOCAL_MODE));
    auto remoteMap = getWalletList(cmdList->getWalletPath(Dap::NodeMode::REMOTE_MODE));

    QMap<QString,QString> resultMap;
    resultMap.insert(localMap);
    resultMap.insert(remoteMap);

    QJsonDocument walletsDoc;
    QJsonArray walletsArray;

    for(const auto &key: resultMap.keys())
    {
        QJsonObject walletObj;
        walletObj.insert("name", key);
        walletObj.insert("path", resultMap[key]);
        walletsArray.append(walletObj);
    }

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, walletsArray);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}
