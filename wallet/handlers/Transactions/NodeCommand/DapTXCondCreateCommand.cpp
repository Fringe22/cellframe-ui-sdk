#include "DapTXCondCreateCommand.h"

DapTXCondCreateCommand::DapTXCondCreateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapTransactionBaseCommand(asServicename, parent, asCliPath)
{
}

QVariant DapTXCondCreateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    auto request = cmdList->getJsonResult(cmdList->txCondCreate(args), "condTransaction");

    auto createDocArray = [&]() -> QVariant
    {
        QJsonObject mainObj;
        mainObj.insert(RESULT_KEY, resultObj);
        if(!request.error.isNull())
        {
            mainObj.insert(ERROR_KEY, request.error);
        }
        QJsonDocument resultDoc(mainObj);
        return resultDoc.toJson();
    };

    if(!request.error.toString().isEmpty())
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(request.result));
        return createDocArray();
    }
    else if(!request.result.isNull())
    {
        auto arrayObject = request.result.toArray();
        if(arrayObject.isEmpty())
        {
            resultObj.insert(SUCCESS,QJsonValue(false));
            resultObj.insert(MESSAGE,QJsonValue(request.result.toString().trimmed()));
            return createDocArray();
        }

        auto firstValue = arrayObject[0].toObject();
        if(!firstValue.contains("create_tx_cond"))
        {
            resultObj.insert(SUCCESS,QJsonValue(false));
            resultObj.insert(MESSAGE,QJsonValue(request.result.toString().trimmed()));
            return createDocArray();
        }

        bool isCond = firstValue["create_tx_cond"].toBool();
        if(isCond)
        {
            resultObj.insert(SUCCESS,QJsonValue(true));
            resultObj.insert(MESSAGE,QJsonValue(request.result.toString().trimmed()));
            resultObj.insert(HASH, QJsonValue(firstValue["hash"].toString()));
        }
        else
        {
            resultObj.insert(SUCCESS,QJsonValue(false));
            resultObj.insert(MESSAGE,QJsonValue(request.result.toString().trimmed()));
        }
        return createDocArray();
    }
    resultObj.insert(SUCCESS,QJsonValue(false));
    return createDocArray();
}

