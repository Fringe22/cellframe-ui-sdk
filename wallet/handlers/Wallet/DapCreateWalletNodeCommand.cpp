#include "DapCreateWalletNodeCommand.h"
#include "RequestValidator/Wallet/DapAddWalletRequest.h"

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

    if(!txObject.contains("result"))
        return getError("The result item was not found.");
    if(!txObject.value("result").isArray() || txObject.value("result").toArray().isEmpty())
        return getError("The result array is empty or missing.");

    auto resultArray = txObject.value("result").toArray();

    // Node may return warnings/errors and status in separate elements of the result array.
    // Iterate all elements to find the status object and log any warnings.
    QJsonObject statusObject;
    bool statusFound = false;

    for(const auto &element : resultArray)
    {
        if(element.isArray())
        {
            auto innerArray = element.toArray();
            for(const auto &inner : innerArray)
            {
                if(inner.isObject() && inner.toObject().contains("status"))
                {
                    statusObject = inner.toObject();
                    statusFound = true;
                    break;
                }
            }
        }
        else if(element.isObject())
        {
            auto obj = element.toObject();
            if(obj.contains("errors"))
            {
                for(const auto &err : obj.value("errors").toArray())
                {
                    if(err.isObject())
                    {
                        qWarning() << "[DapCreateWalletNodeCommand] Node warning: code"
                                   << err.toObject().value("code").toInt()
                                   << err.toObject().value("message").toString().trimmed();
                    }
                }
            }
            if(obj.contains("status"))
            {
                statusObject = obj;
                statusFound = true;
            }
        }
    }

    if(!statusFound)
        return getError("Status not found in node response.");

    QString status = statusObject.value("status").toString();
    QJsonObject resultObj;
    if(status.contains("successfully created") || status.contains("success"))
    {
        resultObj.insert(SUCCESS, QJsonValue(true));
        resultObj.insert(MESSAGE, QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME, QJsonValue(walletName));
        qDebug() << "[DapCreateWalletNodeCommand] Wallet successfully created. wallet:" << walletName;
    }
    else
    {
        QString message = statusObject.value("message").toString();
        if(message.isEmpty())
            message = "Something went wrong.";
        resultObj.insert(SUCCESS, QJsonValue(false));
        resultObj.insert(MESSAGE, QJsonValue(message));
        qDebug() << QString("[DapCreateWalletNodeCommand] The wallet was not created. wallet: %1, message: %2")
                        .arg(walletName, message);
    }
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}
