#include "DapCreateWalletCommand.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "node_globals/NodeGlobals.h"

const QString DapCreateWalletCommand::SUCCESS = "success";
const QString DapCreateWalletCommand::MESSAGE = "message";
const QString DapCreateWalletCommand::WALLET_NAME = "walletName";

const QString DapCreateWalletCommand::SIGNATURE_TYPE = "signatureType";
const QString DapCreateWalletCommand::USE_EXISTING = "useExisting";


DapCreateWalletCommand::DapCreateWalletCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapCreateWalletCommand::respondToClient(const QVariant &args)
{
    {
        QVariantMap logMap = args.toMap();
        if(logMap.contains(Dap::KeysParam::WALLET_PASSWORD))
        {
            logMap[Dap::KeysParam::WALLET_PASSWORD] = "****";
        }

        qDebug() << "[" << this->getName() << "] [respondToClient] " << logMap;
    }
    auto paramsMap = args.toMap();

    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString sign = paramsMap[Dap::KeysParam::SIGN].toString();
    QString hash = paramsMap[Dap::KeysParam::HASH].toString();
    QString password = paramsMap[Dap::KeysParam::WALLET_PASSWORD].toString();
    QString path = paramsMap[Dap::KeysParam::WALLET_PATH].toString();

    auto result = DapWalletInterface::createWallet(walletName, path, sign, hash, password);
    bool isSuccess = result.first;
    QString message = result.second;

    QJsonObject resultObj;

    if(isSuccess)
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME,QJsonValue(walletName));
        qDebug() << "[DapCreateWalletCommand] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        ///TODO It is necessary to correct the error output.
        // QString failureMessage;
        // if(resultStr.contains("message:"))
        //     failureMessage = resultStr.split("message:").at(1).split("\n").at(0);
        // else
        //     failureMessage = resultStr;

        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(message));
        qDebug() << QString("[DapCreateWalletCommand] The wallet was not created. wallet: %1, messgae %2").arg(walletName,message);

    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCreateWalletCommand> reg("DapCreateWalletCommand");
