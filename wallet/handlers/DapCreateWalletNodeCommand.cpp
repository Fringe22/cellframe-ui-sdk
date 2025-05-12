#include "DapCreateWalletNodeCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Wallet/DapAddWalletRequest.h"

const QString DapCreateWalletNodeCommand::SUCCESS = "success";
const QString DapCreateWalletNodeCommand::MESSAGE = "message";
const QString DapCreateWalletNodeCommand::WALLET_NAME = "walletName";

const QString DapCreateWalletNodeCommand::SIGNATURE_TYPE = "signatureType";
const QString DapCreateWalletNodeCommand::USE_EXISTING = "useExisting";


DapCreateWalletNodeCommand::DapCreateWalletNodeCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapCreateWalletNodeCommand::respondToClient(const QVariant &args)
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

    auto result = DapAddWalletRequest().requestToNode(paramsMap);
    QJsonObject txObject = result.toJsonDocument().object();

    auto getError = [this](const QString& message) -> QVariant
    {
        qWarning() << "[DapCreateWalletNodeCommand] " << message;
        QJsonObject resultObj;
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(message));
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
        return resultDoc.toJson();
    };

    if(!txObject.contains("result")) return getError("The result item was not found.");
    if(!txObject.value("result").isArray() || txObject.value("result").toArray().isEmpty())
    {
        return getError("the first result attachment has been changed.");
    }

    auto level1 = txObject.value("result").toArray();

    if(!level1[0].isArray() || level1[0].toArray().isEmpty())
    {
        return getError("the second result attachment has been changed.");
    }
    auto level2 = level1[0].toArray();

    if(!level2[0].isObject()) return getError("the second result level has been changed.");

    QJsonObject resulObject = level2[0].toObject();
    if(!resulObject.contains("Status")) return getError("Status not found.");

    QString status = resulObject.value("Status").toString();
    QJsonObject resultObj;
    if(status.contains("successfully created"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME,QJsonValue(walletName));
        qDebug() << "[DapCreateWalletNodeCommand] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        QString message = "Something went wrong.";
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(message));
        qDebug() << QString("[DapCreateWalletNodeCommand] The wallet was not created. wallet: %1, messgae %2").arg(walletName,message);
    }
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCreateWalletNodeCommand> reg("DapCreateWalletNodeCommand");
