#include "DapVoitingDumpCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Poll/DapPollDumpRequest.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapVoitingDumpCommand"

DapVoitingDumpCommand::DapVoitingDumpCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapVoitingDumpCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject resultObject;
    auto requestResult = DapPollDumpRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(requestResult.rawString());
    DapJsonObject request = requestDoc.object();

    std::string errorMsg;
    if(!request.value("errors").isNull())
    {
        DapJsonValue errValue = request.value("errors");
        if(errValue.isString())
        {
            errorMsg = errValue.toString();
        }
        else if(errValue.isArray())
        {
            DapJsonArray errArr = errValue.toArray();
            if(!errArr.isEmpty())
            {
                DapJsonValue firstErr = errArr.at(0);
                if(firstErr.isObject())
                {
                    DapJsonObject firstErrObj = firstErr.toObject();
                    if(firstErrObj.contains("error"))
                    {
                        DapJsonValue innerErr = firstErrObj.value("error");
                        if(innerErr.isObject())
                        {
                            errorMsg = DapJsonDocument(innerErr.toObject()).toJson();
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
                        errorMsg = DapJsonDocument(firstErrObj).toJson();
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
            errorMsg = DapJsonDocument(errValue.toObject()).toJson();
        }
        else
        {
            errorMsg = "Unknown error format received.";
        }

        dapWarning() << "[" LOG_TAG "] Error from node:" << errorMsg;
    }
    else
    {
        DapJsonArray result;
        if(request.contains("result"))
        {
            result = request.value("result").toArray();
        }
        if(result.isEmpty())
        {
            errorMsg = "It is possible to change the output of the node. there is no result.";
        }
        else
        {
            DapJsonObject firstValue = result.at(0).toObject();

            DapJsonObject voteObject;
            DapJsonArray voteArray;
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
                DapJsonArray answerOptions = firstValue.value(RESULTS_NODE_KEY).toArray();
                for(int i = 0; i < answerOptions.size(); ++i)
                {
                    DapJsonObject resultOption;
                    DapJsonObject optionObject = answerOptions.at(i).toObject();

                    if(!optionObject.contains(OPTION_ID_NODE_KEY) || !optionObject.contains(VOTE_TX_NODE_KEY))
                    {
                        dapWarning() << "[" LOG_TAG "] Error getting a option or index, the output of the node may have changed. item:" << DapJsonDocument(optionObject).toJson();
                        DapJsonObject errorOption;
                        errorOption.insert("Error", "Error getting a option or index");
                        voteArray.append(DapJsonValue(errorOption));
                        continue;
                    }
                    resultOption.insert(MUMBER_KEY, optionObject.value(OPTION_ID_NODE_KEY).toInt());
                    resultOption.insert(OPTION_KEY, optionObject.value(VOTE_TX_NODE_KEY).toString());

                    if(!optionObject.contains(VOTING_POWER_NODE_KEY) || !optionObject.contains(VOTE_SHARE_NODE_KEY))
                    {
                        dapWarning() << "[" LOG_TAG "] Problems getting the number of votes, the output of the node may have changed. item:" << DapJsonDocument(optionObject).toJson();
                        resultOption.insert(VOTES_KEY, "Incorrect data");
                    }
                    else
                    {
                        DapJsonObject votes;
                        int count = optionObject.value(VOTING_POWER_NODE_KEY).toInt();
                        int percent = optionObject.value(VOTE_SHARE_NODE_KEY).toInt();
                        votes.insert(COUNT_KEY, count);
                        votes.insert(PERCENT_KEY, percent);
                        resultOption.insert(VOTES_KEY, DapJsonValue(votes));
                    }

                    if(!optionObject.contains(VOTE_SUM_NODE_KEY) || !optionObject.contains(VOTE_SUM_DATOSHI_NODE_KEY) ||
                        !optionObject.contains(VOTE_SUM_WEIGHT_NODE_KEY))
                    {
                        dapWarning() << "[" LOG_TAG "] Problems getting the number of weight, the output of the node may have changed. item:" << DapJsonDocument(optionObject).toJson();
                        resultOption.insert(WEIGHT_KEY, "Incorrect data");
                    }
                    else
                    {
                        DapJsonObject weight;
                        weight.insert(COIN_KEY, optionObject.value(VOTE_SUM_NODE_KEY).toString());
                        weight.insert(DATOSHI_KEY, optionObject.value(VOTE_SUM_DATOSHI_NODE_KEY).toString());
                        weight.insert(PERCENT_KEY, optionObject.value(VOTE_SUM_WEIGHT_NODE_KEY).toString());
                        resultOption.insert(WEIGHT_KEY, DapJsonValue(weight));
                    }
                    voteArray.append(DapJsonValue(resultOption));
                }
                voteObject.insert(OPTIONS_KEY, voteArray);
                if(!firstValue.contains(HASH_NODE_KEY) || !firstValue.contains(QUESTION_NODE_KEY)
                    || !firstValue.contains(TOKEN_NODE_KEY) || !firstValue.contains(TOTAL_SUM_DATOSHI_NODE_KEY)
                    || !firstValue.contains(TOTAL_SUM_NODE_KEY) || !firstValue.contains(VOTES_COUNT_NODE_KEY))
                {
                    dapWarning() << "[" LOG_TAG "] Data acquisition error. item:" << DapJsonDocument(firstValue).toJson();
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
                resultObject.insert(RESULT_KEY, DapJsonValue(voteObject));
            }
            else
            {
                errorMsg = "Problems getting voting response options.";
            }
        }
    }

    if(!errorMsg.empty())
    {
        resultObject.insert(ERROR_KEY, errorMsg);
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapVoitingDumpCommand, "voting")
