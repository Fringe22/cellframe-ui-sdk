#include "DapVoitingCreateCommand.h"

DapVoitingCreateCommand::DapVoitingCreateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapVoitingCreateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();
    if(!params.contains("fee"))
    {
        QString fee = "50000000000000000";
        auto docFee = cmdList ->getFee(params[0]);
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;

        params.append("fee");
        params.append(fee);
    }

    QJsonObject transactionObj, resultObject;
    auto result = cmdList->votingCreate(params).toString();

    if(result.contains("successfully"))
    {
        transactionObj.insert(SUCCESS,QJsonValue(true));
        transactionObj.insert(MESSAGE,QJsonValue(result));

        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            transactionObj.insert(HASH, QJsonValue(match.captured(1)));
        }
    }
    else
    {
        transactionObj.insert(SUCCESS,QJsonValue(false));
        transactionObj.insert(MESSAGE,QJsonValue(result));
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, transactionObj);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}
