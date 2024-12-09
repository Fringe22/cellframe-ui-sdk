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
        auto docFee = getFee()[getParamsByKey("net", params)];
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;

        params.append("fee");
        params.append(fee);
    }

    QJsonObject transactionObj, resultObject;

    bool isWalletBlocked = false;
    QString tmpParam;
    cmdList->getParamForPairList(params, "walletName", tmpParam);
    if(!tmpParam.isEmpty())
    {
        auto wallets = getListWallets();
        if(wallets.contains(tmpParam) && wallets[tmpParam] == WALLET_NON_ACTIVE_KEY)
        {
            resultObject.insert(ERROR_KEY, "The wallet is blocked.");
            transactionObj.insert(SUCCESS,QJsonValue(false));
            transactionObj.insert(MESSAGE,QJsonValue(""));
            isWalletBlocked = true;
        }
    }

    if(!isWalletBlocked)
    {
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
            else
            {
                qWarning() << "[DapVoitingCreateCommand] Create voting I can't get a hash";
            }
        }
        else
        {
            transactionObj.insert(SUCCESS,QJsonValue(false));
            transactionObj.insert(MESSAGE,QJsonValue(result));
        }
    }

    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, transactionObj);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}
