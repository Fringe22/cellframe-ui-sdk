#include "DapVoitingVoteCommand.h"
#include "RequestValidator/Poll/DapPollVoteRequest.h"
#include "Response/DapFeeResponse.h"
#include "Response/DapListWalletsResponse.h"

DapVoitingVoteCommand::DapVoitingVoteCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{
}

QVariant DapVoitingVoteCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QString errorMsg;
    QVariantMap paramsMap = args.toMap();
    QString urlNode = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    if(!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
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
        auto requestDoc = DapPollVoteRequest().requestToNode(paramsMap);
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
                QJsonObject firstValue = result.first().toObject();
                if(firstValue.contains("errors"))
                {
                    QJsonArray errorArray = firstValue.value("errors").toArray();

                    if(errorArray.isEmpty())
                    {
                        errorMsg = "There have been changes in the response over the years.";
                    }
                    else
                    {
                        QJsonObject firstError = errorArray.first().toObject();
                        QString code = QString::number(firstError.value("code").toInt());
                        QString message = firstError.value("message").toString();
                        errorMsg = QString("Code: %1 Message: %2").arg(code, message);
                    }
                }
                else
                {
                    if(firstValue.contains("tx_hash"))
                    {
                        isSuccess = true;
                        hash = firstValue.value("tx_hash").toString();
                    }
                    else
                    {
                        for(const QString& itemKey: firstValue.keys())
                            if(itemKey.contains("successfully"))
                            {
                                isSuccess = true;
                                hash = firstValue.value(itemKey).toString();
                            }
                    }
                }
            }

            transactionObj.insert(SUCCESS,QJsonValue(isSuccess));
            transactionObj.insert(MESSAGE,QJsonValue(result));
            if(isSuccess)
            {
                transactionObj.insert(HASH, QJsonValue(hash));
            }
        }
    }
    resultObjectUpdate(transactionObj, args.toMap());
    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, transactionObj);
    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}
