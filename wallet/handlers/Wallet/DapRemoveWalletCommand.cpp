#include "DapRemoveWalletCommand.h"
#include "Factory/CommandRegistration.h"
#include <QFile>
#include <QDir>
#include <QRegularExpression>

#if defined (Q_OS_MACOS)
#include "dap_common.h"
#endif

#ifdef Q_OS_WIN
#include "registry.h"
#endif

const QString DapRemoveWalletCommand::SUCCESS = "success";
const QString DapRemoveWalletCommand::MESSAGE = "message";


DapRemoveWalletCommand::DapRemoveWalletCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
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

            QDir directory(path);
            if (!directory.exists()) {
                qWarning() << "Directory not found:" << path;
            }
            else
            {
                QStringList files = directory.entryList(QDir::Files);
                QStringList filesForRemove;

                filesForRemove.append(QString("%1%2.dwallet").arg(path,wallet));

                // find backups
                QRegularExpression regex;
                regex.setPattern(QString("^%1_\\d*\\.backup$").arg(wallet));
                for(const auto &fileName: std::as_const(files))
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

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveWalletCommand, "wallet")
