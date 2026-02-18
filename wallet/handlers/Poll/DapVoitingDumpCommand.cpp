#include "DapVoitingDumpCommand.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Poll/DapPollDumpRequest.h"

DapVoitingDumpCommand::DapVoitingDumpCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{}

QVariant DapVoitingDumpCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QJsonObject resultObject;
    auto requestResult = DapPollDumpRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()));
    QJsonDocument requestDoc = Dap::toQJsonDocument(requestResult);
    auto request = requestDoc.object();
    QString errorMsg;
    if(!request["errors"].isNull())
    {
        QJsonValue errValue = request["errors"];
        if(errValue.isString())
        {
            errorMsg = errValue.toString();
        }
        else if(errValue.isArray())
        {
            QJsonArray errArr = errValue.toArray();
            if(!errArr.isEmpty())
            {
                QJsonValue firstErr = errArr[0];
                if(firstErr.isObject())
                {
                    QJsonObject firstErrObj = firstErr.toObject();
                    if(firstErrObj.contains("error"))
                    {
                        QJsonValue innerErr = firstErrObj["error"];
                        if(innerErr.isObject())
                        {
                            errorMsg = QJsonDocument(innerErr.toObject()).toJson(QJsonDocument::Compact);
                        }
                        else if(innerErr.isString())
                        {
                            errorMsg = innerErr.toString();
                        }
                        else
                        {
                            errorMsg = "Unknown error format in errors array.";
                        }
                    }
                    else
                    {
                        errorMsg = QJsonDocument(firstErrObj).toJson(QJsonDocument::Compact);
                    }
                }
                else if(firstErr.isString())
                {
                    errorMsg = firstErr.toString();
                }
                else
                {
                    errorMsg = "Unknown error format in errors array element.";
                }
            }
            else
            {
                errorMsg = "Empty errors array received.";
            }
        }
        else if(errValue.isObject())
        {
            errorMsg = QJsonDocument(errValue.toObject()).toJson(QJsonDocument::Compact);
        }
        else
        {
            errorMsg = "Unknown error format received.";
        }

        qWarning() << "[DapVoitingDumpCommand] Error from node:" << errorMsg;
    }
    else
    {
        QJsonArray result;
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

            QJsonObject voteObject;
            QJsonArray voteArray, additionalInfo;
            if(firstValue.contains(HASH_NODE_KEY))
            {
                voteObject.insert(HASH_KEY, firstValue.value(HASH_NODE_KEY).toString());
            }
            else
            {
                errorMsg = "Problems getting the hash of the vote.";
            }
            if(firstValue.contains(QUESTION_NODE_KEY))
            {
                voteObject.insert(QUESTION_KEY, firstValue.value(QUESTION_NODE_KEY).toString());
            }
            else
            {
                errorMsg = "Problems getting the question of the vote.";
            }
            if(firstValue.contains(RESULTS_NODE_KEY))
            {
                QJsonArray answerOptions = firstValue.value(RESULTS_NODE_KEY).toArray();
                for(const auto optionValue: answerOptions)
                {
                    QJsonObject resultOption;
                    auto optionObject = optionValue.toObject();

                    {
                        if(!optionObject.contains(OPTION_ID_NODE_KEY) || !optionObject.contains(VOTE_TX_NODE_KEY))
                        {
                            qWarning() << "[DapVoitingDumpCommand] Error getting a option or index, the output of the node may have changed. item: " << optionObject;
                            QJsonObject errorOption;
                            errorOption.insert("Error", "Error getting a option or index");
                            voteArray.append(errorOption);
                            continue;
                        }
                        else
                        {
                            resultOption.insert(MUMBER_KEY, optionObject.value(OPTION_ID_NODE_KEY).toInt());
                            resultOption.insert(OPTION_KEY, optionObject.value(VOTE_TX_NODE_KEY).toString());
                        }
                    }
                    {
                        if(!optionObject.contains(VOTING_POWER_NODE_KEY) || !optionObject.contains(VOTE_SHARE_NODE_KEY))
                        {
                            qWarning() << "[DapVoitingDumpCommand] Problems getting the number of votes, the output of the node may have changed. item: " << optionObject;
                            resultOption.insert(VOTES_KEY, "Incorrect data");
                        }
                        else
                        {
                            QJsonObject votes;
                            int count = optionObject.value(VOTING_POWER_NODE_KEY).toInt();
                            int percent = optionObject.value(VOTE_SHARE_NODE_KEY).toInt();
                            votes.insert(COUNT_KEY, count);
                            votes.insert(PERCENT_KEY, percent);
                            resultOption.insert(VOTES_KEY, std::move(votes));
                        }

                    }
                    {
                        if(!optionObject.contains(VOTE_SUM_NODE_KEY) || !optionObject.contains(VOTE_SUM_DATOSHI_NODE_KEY) ||
                            !optionObject.contains(VOTE_SUM_WEIGHT_NODE_KEY))
                        {
                            qWarning() << "[DapVoitingDumpCommand] Problems getting the number of weight, the output of the node may have changed. item: " << optionObject;
                            resultOption.insert(WEIGHT_KEY, "Incorrect data");
                        }
                        else
                        {
                            QJsonObject weight;
                            weight.insert(COIN_KEY, optionObject.value(VOTE_SUM_NODE_KEY).toString());
                            weight.insert(DATOSHI_KEY, optionObject.value(VOTE_SUM_DATOSHI_NODE_KEY).toString());
                            weight.insert(PERCENT_KEY, optionObject.value(VOTE_SUM_WEIGHT_NODE_KEY).toString());
                            resultOption.insert(WEIGHT_KEY, std::move(weight));
                        }

                    }
                    voteArray.append(resultOption);
                }
                voteObject.insert(OPTIONS_KEY, voteArray);
                if(!firstValue.contains(HASH_NODE_KEY) || !firstValue.contains(QUESTION_NODE_KEY)
                    || !firstValue.contains(TOKEN_NODE_KEY) || !firstValue.contains(TOTAL_SUM_DATOSHI_NODE_KEY)
                    || !firstValue.contains(TOTAL_SUM_NODE_KEY) || !firstValue.contains(VOTES_COUNT_NODE_KEY))
                {
                    qWarning() << "[DapVoitingDumpCommand] Data acquisition error. item: " << firstValue;
                    errorMsg = "Data acquisition error.";
                }
                else
                {
                    voteObject.insert(HASH_KEY, firstValue.value(HASH_NODE_KEY).toString());
                    voteObject.insert(QUESTION_KEY, firstValue.value(QUESTION_NODE_KEY).toString());
                    voteObject.insert(TOKEN_KEY, firstValue.value(TOKEN_NODE_KEY).toString());
                    voteObject.insert(TOTAL_DATOSHI_KEY, firstValue.value(TOTAL_SUM_DATOSHI_NODE_KEY).toString());
                    voteObject.insert(TOTAL_COINS_KEY, firstValue.value(TOTAL_SUM_NODE_KEY).toString());
                    voteObject.insert(TOTAL_NAMBER_KEY, firstValue.value(VOTES_COUNT_NODE_KEY).toInt());
                }
                resultObject.insert(RESULT_KEY, std::move(voteObject));
            }
            else
            {
                errorMsg = "Problems getting voting response options.";
            }

        }
    }

    if(!errorMsg.isEmpty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }


    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapVoitingDumpCommand, "voting")
