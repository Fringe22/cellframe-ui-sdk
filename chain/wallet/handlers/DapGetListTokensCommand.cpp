#include "DapGetListTokensCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListTokensCommand::DapGetListTokensCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListTokensCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QJsonArray array;

    QStringList netlist = cmdList->getListNetworks();
    QString tempResult;

    bool update = params[0] == "update";

    for (const QString &net : qAsConst(netlist))
    {
        QJsonObject obj;
        obj.insert("network", net);
//        qDebug()<<net;
        QJsonArray arrTokens;

        QVariant v_result = cmdList->getListTokens(net);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            break;
        }

        // if string :
        QString result = v_result.toString();
        tempResult.append(result);

        QRegularExpression rx(R"(^-->[aA-zZ\t\n\0-9\:]*___)", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator itr = rx.globalMatch(result);
        while (itr.hasNext())
        {
            QJsonObject tokenObject;

            QRegularExpressionMatch match = itr.next();

            QString data = match.captured(0);

            QRegularExpression regex(R"(^-->Token name \'(.+)\'\, type (.+)\, flags: (.+)\n\tSupply \(current\/total\) (.+)\n\tDecimals: (.+)\n\tAuth signs \(valid\/total\) (.+))");
            QRegularExpressionMatch matchData = regex.match(data);

            QRegularExpression regexEmissions("\tTotal emissions (.+)");
            QRegularExpressionMatch matchEmissions = regexEmissions.match(data);

            /*
             * 1 - token name
             * 2 - type
             * 3 - flags
             * 4 - supply
             * 5 - decimals
             * 6 - auth signs
             */

            tokenObject.insert("name", matchData.captured(1));
            tokenObject.insert("type", matchData.captured(2));
            tokenObject.insert("flags", matchData.captured(3));

            QStringList supply = matchData.captured(4).split("/");
            tokenObject.insert("current_supply", supply[0]);

#ifdef Q_OS_WINDOWS
                supply[1] = supply[1].remove("\r");
#endif
            tokenObject.insert("total_supply", supply[1]);
            tokenObject.insert("decimals", matchData.captured(5));
            tokenObject.insert("auth_signs", matchData.captured(6));

            tokenObject.insert("total_emissions", matchEmissions.captured(1));


            // tsd parse
            QRegularExpression regexTSD(R"(TSD and Signs:[aA-zZ\t\n\0-9\:]*\nsignatures:)");
            QRegularExpressionMatch matchTSD = regexTSD.match(data);

            QRegularExpression regexTikerFrom("ticker_token_from: (.+)");
            QRegularExpressionMatch matchTikerFrom = regexTikerFrom.match(matchTSD.captured(0));

            QRegularExpression regexRate("emission_rate: (.+)");
            QRegularExpressionMatch matchRate = regexRate.match(matchTSD.captured(0));

            QJsonObject tsdObj;

            tsdObj.insert("tsd_ticker_from", matchTikerFrom.captured(1));
            tsdObj.insert("tsd_rate", matchRate.captured(1));
            tokenObject.insert("tsd", tsdObj);
            //


            //signature parse
            QRegularExpression regexSignatures(R"(signatures:[aA-zZ\t\n\0-9\:]*\t)");
            QRegularExpressionMatch matchSignatures = regexSignatures.match(data);

            QRegularExpression rxSign(R"([0-9]\) (.+))", QRegularExpression::MultilineOption);
            QRegularExpressionMatchIterator itrSign = rxSign.globalMatch(matchSignatures.captured(0));
            QJsonArray signaturesArray;

            while (itrSign.hasNext())
            {
                QJsonObject signatureObj;
                QRegularExpressionMatch matchSign = itrSign.next();


                QStringList signData = matchSign.captured(1).split(", ");

                if(signData.length() != 3)
                    continue;

                signatureObj.insert("sign_key"  , signData[0]);
                signatureObj.insert("sign_type" , signData[1]);
                signatureObj.insert("sign_size" , signData[2]);

                signaturesArray.append(signatureObj);
            }
            //

            tokenObject.insert("signatures", signaturesArray);
            arrTokens.append(tokenObject);
        }

        obj.insert("tokens", arrTokens);
        array.append(obj);
    }

    QJsonDocument resultDoc;
    if (tempResult != lastResult || !update)
    {
        lastResult = tempResult;
        resultDoc.setObject(QJsonObject({{RESULT_KEY, array}}));
    }
    else
    {
        resultDoc.setObject(QJsonObject({{RESULT_KEY, QString("isEqual")}}));
    }

    return resultDoc.toJson();
}

void DapGetListTokensCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj[RESULT_KEY].isArray())
    {
        QJsonArray resultArr = replyObj[RESULT_KEY].toArray();
        QJsonDocument resultDoc(resultArr);
        emit serviceResponded(resultDoc.toJson());
    }
    else
    {
        QString resultStr = replyObj[RESULT_KEY].toString();
        emit serviceResponded(resultStr);
    }
}

QString DapGetListTokensCommand::deleteZeros(QString balance)
{
    if(balance == "0") return balance;
    if(balance.length() > 19)
        balance.insert(balance.length()-18,'.');
    else{
        int size = balance.length();
        for(int i = 0; i < 18-size; i++)
            balance.insert(0,'0');
        balance.insert(0,'.');
    }

    while (balance.back() == '0')
        balance.remove(balance.length()-1, 1);
    if (balance.back() == '.')
        balance.remove(balance.length()-1, 1);

    balance.remove( QRegExp("^[0]*") );
    if(balance.at(0) == '.')
        balance.insert(0,'0');

    return balance;
}
