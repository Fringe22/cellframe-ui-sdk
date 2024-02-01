#include "DapGetOnceWalletInfoCommand.h"

DapGetOnceWalletInfoCommand::DapGetOnceWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapGetOnceWalletInfoCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();
    if(params.isEmpty() && params.size() < 2)
    {
        qWarning() << "incoming data does not match the required";
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
        return resultDoc.toJson();
    }
    QString walletName = params[0];
    QString networkName = params[1];

    QVariant v_result_tokens = cmdList->getWalletInfo(networkName, walletName);

    // if json :
    if(v_result_tokens.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
        return resultDoc.toJson();
    }

    // if string :
    QString result_tokens = v_result_tokens.toString();

    QJsonObject resultObj;
    resultObj.insert("networkName", networkName);
    //Name:
#ifdef Q_OS_WIN
    QRegularExpression regex(R"(wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
#else
    QRegularExpression regex(R"(wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
#endif
    QRegularExpressionMatch match = regex.match(result_tokens);
    if (!match.hasMatch())
    {
        qWarning() << "Can't parse result" << result_tokens;
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, ""}}));
        return resultDoc.toJson();
    }
    else
    {
        QString network = match.captured(3);
        if (network != networkName)
        {
            qDebug() << "Not found current network";
            QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
            return resultDoc.toJson();
        }
        QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
        QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
        QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
        QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
        QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;


        QJsonArray tokenArray;
        while (matchIt.hasNext())
        {
            QRegularExpressionMatch match = matchIt.next();

            QJsonObject tokenObj;

            tokenObj.insert("name", match.captured(3));
            tokenObj.insert("coins", match.captured(1));

            tokenObj.insert("datoshi", match.captured(2));

            tokenArray.append(tokenObj);
        }
        resultObj.insert("tokens", tokenArray);
        resultObj.insert("address", match.captured(2));
        resultObj.insert("name", networkName);
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}



void DapGetOnceWalletInfoCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj[RESULT_KEY].isObject())
    {
        QJsonObject resultObj = replyObj[RESULT_KEY].toObject();
        QJsonDocument resultDoc(resultObj);
        emit serviceResponded(resultDoc.toJson());
    }
    else if(replyObj[RESULT_KEY].isString())
    {
        QString resultStr = replyObj[RESULT_KEY].toString();
        emit serviceResponded(resultStr);
    }
    else
    {
        emit serviceResponded({});
    }
}
