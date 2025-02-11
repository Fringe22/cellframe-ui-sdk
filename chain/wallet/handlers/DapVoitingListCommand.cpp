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

    QRegularExpression regular(
        R"(\n*voting_tx: (.+)\n+\s+question: \"(.+)\"\n+\s*\n*)", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

    if(matchItr.hasNext())
    {
        QJsonArray resultArray;
        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();

            QJsonObject object;
            object.insert("hash",     match.captured(1).simplified());
            object.insert("question", match.captured(2).simplified());
            resultArray.append(std::move(object));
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
