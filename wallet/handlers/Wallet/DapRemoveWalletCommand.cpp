#include "DapRemoveWalletCommand.h"
#include "DapWalletInterface.h"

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
        int totalWallets = walletsList.count();
        int successCount = 0;

        for(const auto& wallet: walletsList.keys())
        {
            QString path = walletsList.value(wallet).toString();

            // Use DapWalletInterface::deleteWallet which closes wallet via SDK before deletion
            if(DapWalletInterface::deleteWallet(path, wallet))
            {
                ++successCount;
            }
            else
            {
                qWarning() << "[DapRemoveWalletCommand] Failed to delete wallet:" << wallet << "at path:" << path;
            }
        }

        auto result = QString("%1/%2").arg(successCount).arg(totalWallets);
        resultObj.insert(MESSAGE, QJsonValue(result));

        isDeleted = (successCount == totalWallets);
    }

    resultObj.insert(SUCCESS, QJsonValue(isDeleted));

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}
