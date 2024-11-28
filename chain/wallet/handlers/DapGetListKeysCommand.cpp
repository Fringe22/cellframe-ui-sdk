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
        R"(pkey_hash: (.+)\n\s+stake_value: (.+)\n\s+effective_value: (.+)\n\s+related_weight: (.+)\n\s+tx_hash: (.+)\n\s+node_addr: (.+)\n\s+sovereign_addr: (.+)\n\s+sovereign_tax: (.+)\n)", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

    if(matchItr.hasNext())
    {
        while (matchItr.hasNext())
        {
            QRegularExpressionMatch match = matchItr.next();
            QJsonObject obj;

            obj.insert("pKey hash",       match.captured(1).simplified());
            obj.insert("stake value",     match.captured(2).simplified());
            obj.insert("effective value", match.captured(3).simplified());
            obj.insert("related weight",  match.captured(4).simplified());
            obj.insert("tx hash",         match.captured(5).simplified());
            obj.insert("node addr",       match.captured(6).simplified());
            obj.insert("sovereign addr",  match.captured(7).simplified());
            obj.insert("sovereign tax",   match.captured(8).simplified());

            arr.append(obj);
        }

        data.insert("keys", arr);

        QRegularExpression rx(R"***(total_keys: (.+)\n\s+total_weight_coins: (.+)\n\s+total_weight_str: (.+)\n\s+total_effective_weight_coins: (.+)\n\s+total_effective_weight: (.+)\n\s+key_delegating_min_value: (.+)\n\s+key_delegating_min_value_ticker: (.+)\n\s+ each_validator_max_related_weight: (.+)\n)***");
        QRegularExpressionMatch match = rx.match(result);

        if(match.hasMatch()) {
            data.insert("total keys",                        match.captured(1).simplified());
            data.insert("total weight coins",                match.captured(2).simplified());
            data.insert("total weight str",                  match.captured(3).simplified());
            data.insert("total effective weight coins",      match.captured(4).simplified());
            data.insert("total effective weight",            match.captured(5).simplified());
            data.insert("key delegating min value",          match.captured(6).simplified());
            data.insert("key delegating min value ticker",   match.captured(7).simplified());
            data.insert("each validator max related weight", match.captured(8).simplified());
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
