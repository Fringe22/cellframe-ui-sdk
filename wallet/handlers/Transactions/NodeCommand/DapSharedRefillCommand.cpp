#include "DapSharedRefillCommand.h"
#include "Factory/DapWorkerFactory.h"
#include "Response/DapFeeResponse.h"

DapSharedRefillCommand::DapSharedRefillCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{
}

QVariant DapSharedRefillCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    if (!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        auto docFee = DapFeeResponse().getFee(paramsMap);
        if (!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;
        paramsMap.insert(Dap::KeysParam::FEE, fee);
    }

    // Build CLI command
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString hashFormat = paramsMap.value(Dap::KeysParam::HASH_FORMAT).toString();

    QString command = QString("wallet shared refill -net %1 -w %2 -value %3 -fee %4 -tx %5")
                          .arg(network, walletName, value, fee, txHash);

    if (!hashFormat.isEmpty())
    {
        command += QString(" -H %1").arg(hashFormat);
    }

    auto request = DapRequestBase::getJsonResult(command, "SharedRefill");
    QString error = QString();

    if (!error.isEmpty())
    {
        error = request.error.toString();
    }
    QString hash = QString();
    QString status = QString();
    if (error.isEmpty())
    {
        if (DapRequestBase::testJsonBlock(request.result.isNull(), "the result block was not found", "DapSharedRefillCommand"))
        {
            auto tmpArray = request.result.toArray();
            if (!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSharedRefillCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("tx_hash"), "the error tx_hash block is missing", "DapSharedRefillCommand"))
                {
                    error = "The output of the node has changed. Hash not found";
                }
                else
                {
                    hash = tmpFObject["tx_hash"].toString();
                }
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("status"), "the error status block is missing", "DapSharedRefillCommand"))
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
        if (DapRequestBase::testJsonBlock(request.error.isNull(), "the error block was not found", "DapSharedRefillCommand"))
        {
            auto tmpArray = request.error.toArray();
            if (!DapRequestBase::testJsonBlock(tmpArray.isEmpty(), "the array is empty", "DapSharedRefillCommand"))
            {
                error = "result is not an array";
            }
            else
            {
                auto tmpFObject = tmpArray[0].toObject();
                if (!DapRequestBase::testJsonBlock(!tmpFObject.contains("code"), "the code hash block is missing", "DapSharedRefillCommand"))
                {
                    error = "The output of the node has changed. No error code";
                }
                else
                {
                    error = "Error code: " + tmpFObject["code"].toString();
                }
            }
        }
    }

    QVariantMap result;
    result["error"] = error;
    result["hash"] = hash;
    result["status"] = status;

    return result;
}
