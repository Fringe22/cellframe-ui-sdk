#include "DapStakeLockHoldCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"
#include "handlers/Requests/RequestValidator/StakeLock/DapStakeLockHoldRequest.h"

DapStakeLockHoldCommand::DapStakeLockHoldCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapTransactionBaseCommand(asServicename, parent, asCliPath)
{
}

QVariant DapStakeLockHoldCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObject;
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

    QJsonObject resultObj;

    QByteArray resultArray(DapStakeLockHoldRequest().requestToNode(paramsMap).toJsonDocument().toJson());
    QString result(resultArray);
    result.replace("\\n", " ");
    result.replace(QRegularExpression("[\\r\\n]+"), " ");
    QJsonObject mainResult;


    if(result.contains("TX STAKE LOCK CREATED"))
    {
        mainResult.insert(SUCCESS,QJsonValue(true));
        mainResult.insert(MESSAGE,QJsonValue(result));

        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            mainResult.insert(HASH, QJsonValue(match.captured(1)));
        }
    }
    else
    {
        mainResult.insert(SUCCESS,QJsonValue(false));
        mainResult.insert(MESSAGE,QJsonValue(result));
        resultObject.insert(ERROR_KEY, result);
    }
    resultObject.insert(RESULT_KEY, mainResult);
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc;

    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapStakeLockHoldCommand> reg("DapStakeLockHoldCommand");
