#include "DapVoitingDumpCommand.h"

DapVoitingDumpCommand::DapVoitingDumpCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapVoitingDumpCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto result = cmdList->votingDump(args).toString();
    QJsonObject resultObject;
    if(result.isEmpty())
    {
        resultObject.insert(ERROR_KEY, "Error. Noda gave an empty answer.");
    }
    else if(result.contains("Dump of voting"))
    {
        auto list = result.split('\n');

        int size = list.size();
        for(auto& item: list)
        {
            item = item.trimmed();
        }
        QString hash;
        QJsonObject voteObject;
        QJsonArray voteArray, additionalInfo;
        bool isResults = false;

        for(int i = 0; i < size; i++)
        {
            if(hash.isEmpty())
            {
                QRegularExpressionMatch match = REGULAR_HASH.match(list[i]);
                if(match.hasMatch())
                {
                    hash = match.captured(1);
                    voteObject.insert("hash", hash);

                    i+=2;
                    QString& str = list[i];
                    str = str.trimmed();
                    if(str.isEmpty())
                    {
                        resultObject.insert(ERROR_KEY, "Perhaps the node's response was changed, it was not possible to get the data.");
                        break;
                    }
                    voteObject.insert("question", str);
                }
            }
            else
            {
                if(!isResults)
                {
                    if(list[i].contains("Results:"))
                    {
                        voteObject.insert("additionalInfo", additionalInfo);
                        isResults = true;
                        continue;
                    }
                    else if(!list[i].isEmpty())
                    {
                        additionalInfo.append(list[i]);
                    }
                    continue;
                }

                QRegularExpressionMatch voteMatch = REGULAR_VOTE.match(list[i]);
                if(voteMatch.hasMatch())
                {
                    QJsonObject option;
                    option.insert("number", voteMatch.captured(1));
                    option.insert("option", voteMatch.captured(2));

                    i++;
                    QRegularExpressionMatch votesMatch = REGULAR_VOTE_PERCENT.match(list[i]);
                    if(votesMatch.hasMatch())
                    {
                        QJsonObject votes;
                        votes.insert("count", votesMatch.captured(1));
                        votes.insert("percent", votesMatch.captured(2));
                        option.insert("votes", std::move(votes));
                    }
                    else
                    {
                        qWarning() << "[DapVoitingDumpCommand] Votes: Incorrect data. : " << list[i];
                        option.insert("votes", "Incorrect data");
                    }

                    i++;
                    QRegularExpressionMatch weightMatch = REGULAR_VOTE_WEIGHT.match(list[i]);
                    if(weightMatch.hasMatch())
                    {
                        QJsonObject weight;
                        weight.insert("coin", weightMatch.captured(1));
                        weight.insert("datoshi", weightMatch.captured(2));
                        weight.insert("token", weightMatch.captured(3));
                        weight.insert("percent", weightMatch.captured(4));
                        option.insert("weight", std::move(weight));
                    }
                    else
                    {
                        qWarning() << "[DapVoitingDumpCommand] Weight: Incorrect data. : " << list[i];
                        option.insert("weight", "Incorrect data");
                    }
                    voteArray.append(std::move(option));
                }

                QRegularExpressionMatch totalNumberMatch = REGULAR_TOTAL_NUMBER.match(list[i]);
                if(totalNumberMatch.hasMatch())
                {
                    voteObject.insert("totalNamber", totalNumberMatch.captured(1));
                }
                QRegularExpressionMatch totalWidthMatch = REGULAR_TOTAL_WIDTH.match(list[i]);
                if(totalWidthMatch.hasMatch())
                {
                    voteObject.insert("totalCoins", totalWidthMatch.captured(1));
                    voteObject.insert("totalDatoshi", totalWidthMatch.captured(2));
                    voteObject.insert("token", totalWidthMatch.captured(3));
                }
            }

        }
        voteObject.insert("options", voteArray);

        resultObject.insert(RESULT_KEY, std::move(voteObject));
    }
    else
    {
        resultObject.insert(ERROR_KEY, result);
    }

    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}
