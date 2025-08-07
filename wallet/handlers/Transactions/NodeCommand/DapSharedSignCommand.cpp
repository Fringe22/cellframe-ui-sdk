#include "DapSharedSignCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "Response/DapFeeResponse.h"

DapSharedSignCommand::DapSharedSignCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{
}

QVariant DapSharedSignCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    // Build CLI command
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString hashFormat = paramsMap.value(Dap::KeysParam::HASH_FORMAT).toString();

    QString command = QString("wallet shared sign -net %1 -tx %2")
                          .arg(network, txHash);

    if (!walletName.isEmpty())
    {
        command += QString(" -w %1").arg(walletName);
    }

    if (!certName.isEmpty())
    {
        command += QString(" -cert %1").arg(certName);
    }

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    auto request = DapRequestBase::getJsonResult(command, "SharedSign");
    QString error = QString();

    if (!error.isEmpty())
    {
        error = request.error.toString();
    }
    QString hash = QString();
    QString status = QString();
    if (error.isEmpty())
    {
        if (DapRequestBase::testJsonBlock(request.result.isNull(), "the result block was not found", "DapSharedSignCommand"))
        {
            auto tmpArray = request.result.toArray();
            if (!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSharedSignCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("tx_hash"), "the error tx_hash block is missing", "DapSharedSignCommand"))
                {
                    error = "The output of the node has changed. Hash not found";
                }
                else
                {
                    hash = tmpFObject["tx_hash"].toString();
                }
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("status"), "the error status block is missing", "DapSharedSignCommand"))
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
        if (DapRequestBase::testJsonBlock(request.error.isNull(), "the error block was not found", "DapSharedSignCommand"))
        {
            auto tmpArray = request.error.toArray();
            if (!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSharedSignCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("code"), "the code hash block is missing", "DapSharedSignCommand"))
                {
                    error = "The output of the node has changed. No error code";
                }
                else
                {
                    error = "Error code: " + tmpFObject["code"].toString();
                }
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("message"), "the error message block is missing", "DapSharedSignCommand"))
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
    if (!hash.isEmpty())
    {
        mainResult.insert("success", QJsonValue(true));
        mainResult.insert("message", QJsonValue("Shared funds sign transaction successfully created"));
        mainResult.insert("tx_hash", QJsonValue(hash));
    }
    else
    {
        mainResult.insert("success", QJsonValue(false));
        mainResult.insert("message", QJsonValue(error));
        resultObject.insert(ERROR_KEY, QJsonValue(error));
    }
    addWeb3Result(resultObject, args);
    resultObjectUpdate(mainResult, args.toMap());
    resultObject.insert(RESULT_KEY, mainResult);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}