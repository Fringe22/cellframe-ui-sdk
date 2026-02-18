#include "DapCreateWalletNodeCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Wallet/DapAddWalletRequest.h"
#include "Factory/CommandRegistration.h"

const QString DapCreateWalletNodeCommand::SUCCESS = "success";
const QString DapCreateWalletNodeCommand::MESSAGE = "message";
const QString DapCreateWalletNodeCommand::WALLET_NAME = "walletName";

const QString DapCreateWalletNodeCommand::SIGNATURE_TYPE = "signatureType";
const QString DapCreateWalletNodeCommand::USE_EXISTING = "useExisting";


DapCreateWalletNodeCommand::DapCreateWalletNodeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapCreateWalletNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    {
        QVariantMap logMap = args.toMap();
        if(logMap.contains(Dap::KeysParam::WALLET_PASSWORD))
        {
            logMap[Dap::KeysParam::WALLET_PASSWORD] = "****";
        }
        if(logMap.contains(Dap::KeysParam::HASH))
        {
            logMap[Dap::KeysParam::HASH] = "0x****...****";
        }

        qDebug() << "[" << this->getName() << "] [respondToClient] " << logMap;
    }
    auto paramsMap = args.toMap();

    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();

    auto result = DapAddWalletRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QJsonObject txObject = Dap::toQJsonDocument(result).object();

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

    if(!level1.first().isArray() || level1.first().toArray().isEmpty())
    {
        return getError("the second result attachment has been changed.");
    }
    auto level2 = level1.first().toArray();

    if(!level2.first().isObject()) return getError("the second result level has been changed.");

    QJsonObject resulObject = level2.first().toObject();
    if(!resulObject.contains("status")) return getError("Status not found.");

    QString status = resulObject.value("status").toString();
    QJsonObject resultObj;
    if(status.contains("successfully created") || status.contains("success"))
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

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateWalletNodeCommand, "wallet")
