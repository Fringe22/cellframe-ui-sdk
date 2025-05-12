#include "DapVoitingCreateCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Poll/DapPollCreateRequest.h"
#include "handlers/Requests/Response/DapFeeResponse.h"
#include "handlers/Requests/Response/DapListWalletsResponse.h"

DapVoitingCreateCommand::DapVoitingCreateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapTransactionBaseCommand(asServicename, parent, asCliPath)
{
}

QVariant DapVoitingCreateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QString errorMsg;
    QVariantMap paramsMap = args.toMap();
    QString urlNode = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    if(!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        auto docFee = DapFeeResponse().getFee(paramsMap);
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;
        paramsMap.insert(Dap::KeysParam::FEE, fee);
    }

    QJsonObject transactionObj, resultObject;

    bool isWalletBlocked = false;
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    if(!walletName.isEmpty())
    {
        auto wallets = DapListWalletsResponse().getListWallets(paramsMap);
        if(wallets.contains(walletName) && wallets[walletName] == Dap::WalletStatus::NON_ACTIVE_KEY)
        {
            resultObject.insert(ERROR_KEY, "The wallet is blocked.");
            isWalletBlocked = true;
        }
    }

    if(!isWalletBlocked)
    {
        auto requestDoc = DapPollCreateRequest().requestToNode(paramsMap);
        auto request = requestDoc.toJsonObject();
        if(!request["errors"].isNull())
        {
            QJsonArray errArr = request["errors"].toArray();
            QJsonObject errObj = errArr[0].toObject()["error"].toObject();
            errorMsg = errObj["message"].toString();
        }
        else
        {
            QJsonArray result;
            bool isSuccess = false;
            QString hash;
            if(request.contains("result"))
            {
                result = request["result"].toArray();

            }
            if(result.isEmpty())
            {
                errorMsg = "It is possible to change the output of the node. there is no result.";
            }
            else
            {
                QJsonObject firstValue = result[0].toObject();
                for(const QString& itemKey: firstValue.keys())
                {
                    if(itemKey.contains("successfully"))
                    {
                        isSuccess = true;
                        hash = firstValue.value(itemKey).toString();
                    }
                }
            }

            transactionObj.insert(SUCCESS,QJsonValue(isSuccess));
            if(isSuccess)
            {
                transactionObj.insert(HASH, QJsonValue(hash));
            }
            else
            {
                transactionObj.insert(MESSAGE,QJsonValue(result));
            }
        }
    }

    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, transactionObj);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapVoitingCreateCommand> reg("DapVoitingCreateCommand");
