#include "DapRemoveWalletCommand.h"
#include <QFile>
#include <QDir>
#include <QRegularExpression>
#include "DapPathDefines.h"
#include "handlers/Factory/DapWarkerFactory.h"


#if defined (Q_OS_MACOS)
#include "dap_common.h"
#endif

#ifdef Q_OS_WIN
#include "registry.h"
#endif

const QString DapRemoveWalletCommand::SUCCESS = "success";
const QString DapRemoveWalletCommand::MESSAGE = "message";

QString DapRemoveWalletCommand::getWalletsDir()
{
    return Dap::UiSdkDefines::CellframeNode::WALLETS_DIR;
}

DapRemoveWalletCommand::DapRemoveWalletCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    WALLETS_PATH = getWalletsDir();
}

QVariant DapRemoveWalletCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    bool isDeleted = false;
    QJsonObject resultObj;
    if(paramsMap.contains("walletList"))
    {
        QVariantMap walletsList = paramsMap.value("walletList").toMap();
        for(const auto& wallet: walletsList.keys())
        {
            QString path = walletsList.value(wallet).toString();
            if(path.isEmpty())
            {
                path = WALLETS_PATH;
            }
            QString filePath = path + wallet + ".dwallet";

            QDir directory(path);
            if (!directory.exists()) {
                qWarning() << "Directory not found:" << path;
            }
            else
            {
                QStringList files = directory.entryList(QDir::Files);
                QStringList filesForRemove;

                filesForRemove.append(QString("%1%2.dwallet").arg(path).arg(wallet));

                // find backups
                QRegularExpression regex;
                regex.setPattern(QString("^%1_\\d*\\.backup$").arg(wallet));
                for(const auto &fileName: files)
                {
                    QRegularExpressionMatch match = regex.match(fileName);
                    if(match.hasMatch())
                    {
                        filesForRemove.append(QString("%1%2").arg(path).arg(fileName));
                    }
                }

                // remove all wallets
                int success = 0;
                for(auto filePath: filesForRemove)
                {
                    QFile file(filePath);
                    if(file.remove())
                    {
                        ++success;
                    }
                    else
                    {
                        qWarning() << "Error. Can't remove file " << filePath << file.errorString();
                    }
                }

                auto result = QString("%1/%2").arg(success).arg(filesForRemove.count());
                resultObj.insert(MESSAGE,QJsonValue(result));

                if(success == filesForRemove.count())
                {
                    isDeleted = true;
                }
            }
        }
    }

    resultObj.insert(SUCCESS,QJsonValue(isDeleted));

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapRemoveWalletCommand> reg("DapRemoveWalletCommand");
