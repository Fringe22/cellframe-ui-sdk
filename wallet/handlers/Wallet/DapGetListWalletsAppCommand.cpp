#include "DapGetListWalletsAppCommand.h"
#include "DapWalletInterface.h"
#include "Factory/CommandRegistration.h"
#include <vector>

DapGetListWalletsAppCommand::DapGetListWalletsAppCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListWalletsAppCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray walletsArray;
    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    QStringList pathList;
    if(paramsMap.contains(Dap::KeysParam::PATH_LIST))
    {
        pathList = paramsMap.value(Dap::KeysParam::PATH_LIST).toStringList();
    }
    else if(paramsMap.contains(Dap::KeysParam::PATH_WALLET))
    {
        pathList.append(paramsMap.value(Dap::KeysParam::PATH_WALLET).toString());
    }
    else
    {
        QJsonObject errorObject({{"message", "there are no ways to find wallets."}});
        resultObject.insert(Dap::JsonKeys::ERROR_KEY, errorObject);
    }

    std::vector<std::string> pathVec;
    for(const QString& p : pathList)
        pathVec.push_back(p.toStdString());
    walletsArray = QJsonDocument::fromJson(QByteArray::fromStdString(DapWalletInterface::getWalletList(pathVec))).array();

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, walletsArray);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetListWalletsAppCommand, "wallet")
