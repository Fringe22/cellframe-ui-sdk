#include "DapGetListKeysCommand.h"

DapGetListKeysCommand::DapGetListKeysCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListKeysCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    auto net = params[0];

    auto result = cmdList->getListKeysCommand(net).toString();

    QJsonObject resultObj;
    QJsonArray arr;
    QJsonObject data;

    QRegularExpression regular(
        R"(^Pkey hash: (.+)\n\tStake value: (.+)\n\tEffective value: (.+)\n\tRelated weight: (.+)\n\tTx hash: (.+)\n\tNode addr: (.+))", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

    if(matchItr.hasNext())
    {
        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();
            QJsonObject obj;

            obj.insert("pKey hash", match.captured(1).simplified());
            obj.insert("stake value", match.captured(2).simplified());
            obj.insert("effective value", match.captured(3).simplified());
            obj.insert("related weight", match.captured(4).simplified());
            obj.insert("tx hash", match.captured(5).simplified());
            obj.insert("node addr", match.captured(6).simplified());

            arr.append(obj);
        }

        data.insert("keys", arr);

        QRegularExpression rx(R"***(Total keys count: (.+)\nInactive keys count: (.+)\nMinimum value for key delegating: (.+))***");
        QRegularExpressionMatch match = rx.match(result);

        if(match.hasMatch()) {
            data.insert("total keys count", match.captured(1).simplified());
            data.insert("inactive keys count", match.captured(2).simplified());
            data.insert("minimum value for key delegating", match.captured(3).simplified());
        }

        resultObj.insert(RESULT_KEY, data);
    }
    else
    {
        resultObj.insert(ERROR_KEY, result);
    }

    addWeb3Result(resultObj, args);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
