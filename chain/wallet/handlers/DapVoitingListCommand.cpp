#include "DapVoitingListCommand.h"

DapVoitingListCommand::DapVoitingListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapVoitingListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    auto result = cmdList->votingList(args).toString();
    QJsonObject resultObject;
    if(result.isEmpty())
    {
        resultObject.insert(ERROR_KEY, "Error. Noda gave an empty answer.");
    }
    else if(result.contains("List of votings"))
    {
        QJsonArray resultArray;
        auto list = result.split('\n');
        int size = list.size();
        QString hash, question;

        for(int i = 0; i < size; i++)
        {

            QRegularExpressionMatch match = REGULAR_HASH.match(list[i]);
            if(match.hasMatch())
            {
                hash = match.captured(1);
            }
            else if(list[i].contains("Voting question"))
            {
                i++;
                question = list[i].trimmed();
            }

            if(!hash.isEmpty() && !question.isEmpty())
            {
                QJsonObject object;
                object.insert("hash", hash);
                object.insert("question", question);
                resultArray.append(std::move(object));
                question.clear();
                hash.clear();
            }
        }
        resultObject.insert(RESULT_KEY, std::move(resultArray));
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
