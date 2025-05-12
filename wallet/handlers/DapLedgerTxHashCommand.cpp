#include "DapLedgerTxHashCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/DapLedgerInfoRequest.h"

DapLedgerTxHashCommand::DapLedgerTxHashCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapLedgerTxHashCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString errorMsg;

    auto respond = DapLedgerInfoRequest().requestToNode(paramsMap);
    auto respondStruct = DapRequestBase::getJsonResult(respond, "ledger info");

    QJsonObject result;

    if(respondStruct.result.isNull())
    {
        errorMsg = "Error";
    }
    else
    {
        result = respondStruct.result.toArray().first().toObject();
    }

    QJsonObject resultObj;
    QJsonDocument resultDoc;

    auto getErrorMessageFromData = [](const QJsonObject& resultToCheck){
        const QString errsCode = "errors";
        const QString msgsCode = "message";
        if (resultToCheck.contains(errsCode) && resultToCheck[errsCode].isArray())
        {
            auto arr = resultToCheck[errsCode].toArray();
            if (!arr.isEmpty() && arr[0].isObject())
            {
                auto msgsObj = arr[0].toObject();
                if (msgsObj.contains(msgsCode) && msgsObj[msgsCode].isString())
                {
                    return msgsObj[msgsCode].toString();
                }
            }
        }
        return QString();
    };

    if(errorMsg.isEmpty())
    {
        QString dataErrMsg = getErrorMessageFromData(result);
        if (!dataErrMsg.isEmpty())
        {
            resultObj.insert(ERROR_KEY, dataErrMsg);
        }
        else
        {
            resultObj.insert(RESULT_KEY, result);
        }
    }
    else
    {
        resultObj.insert(ERROR_KEY, errorMsg);
    }

    addWeb3Result(resultObj, args);
    resultDoc.setObject(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapLedgerTxHashCommand> reg("DapLedgerTxHashCommand");
