#include "DapSrvStakeDelegateCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "RequestValidator/SrvStake/DapSrvStakeDelegateRequest.h"
#include "Response/DapFeeResponse.h"

DapSrvStakeDelegateCommand::DapSrvStakeDelegateCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{}

QVariant DapSrvStakeDelegateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    if(!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        auto docFee = DapFeeResponse().getFee(paramsMap);
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;
        paramsMap.insert(Dap::KeysParam::FEE, fee);
    }
    auto request = DapRequestBase::getJsonResult(DapSrvStakeDelegateRequest().requestToNode(paramsMap), "SrvStakeDelegate");
    QString error = QString();

    if(!error.isEmpty())
    {
        error = request.error.toString();
    }
    QString hash = QString();
    QString status = QString();
    if(error.isEmpty())
    {
        if(DapRequestBase::testJsonBlock(request.result.isNull(), "the result block was not found", "DapSrvStakeDelegateCommand"))
        {
            auto tmpArray = request.result.toArray();
            if(!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSrvStakeDelegateCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("tx_hash"), "the error tx_hash block is missing", "DapSrvStakeDelegateCommand"))
                {
                    error = "The output of the node has changed. Hash not found";
                }
                else
                {
                    hash = tmpFObject["tx_hash"].toString();
                }
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("status"), "the error status block is missing", "DapSrvStakeDelegateCommand"))
                {
                    error = "The output of the node has changed. Status not found";
                }
                else
                {
                    status = tmpFObject["status"].toString();
                }
            }
        }
    }
    else
    {
        if(DapRequestBase::testJsonBlock(request.error.isNull(), "the error block was not found", "DapSrvStakeDelegateCommand"))
        {
            auto tmpArray = request.error.toArray();
            if(!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSrvStakeDelegateCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("code"), "the code hash block is missing", "DapSrvStakeDelegateCommand"))
                {
                    error = "The output of the node has changed. No error code";
                }
                else
                {
                    error = "Error code: " + tmpFObject["code"].toString();
                }
                if(!DapRequestBase::testJsonBlock(!tmpFObject.contains("message"), "the error message block is missing", "DapSrvStakeDelegateCommand"))
                {
                    error += "The output of the node has changed. No error message";
                }
                else
                {
                    error += " messge: " + tmpFObject["message"].toString();
                }
            }
        }
    }

    QJsonObject resultObject;
    QJsonObject mainResult;
    if(!hash.isEmpty())
    {
        mainResult.insert("success",QJsonValue(true));
        mainResult.insert("message",QJsonValue("VPN order successfully created"));
        mainResult.insert("tx_hash",QJsonValue(hash));
    }
    else
    {
        mainResult.insert("success",QJsonValue(false));
        mainResult.insert("message",QJsonValue(error));
        resultObject.insert(ERROR_KEY, QJsonValue(error));
    }
    addWeb3Result(resultObject, args);
    resultObjectUpdate(mainResult, args.toMap());
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
