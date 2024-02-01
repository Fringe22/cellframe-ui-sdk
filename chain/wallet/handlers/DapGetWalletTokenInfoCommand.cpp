#include "DapGetWalletTokenInfoCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapGetWalletTokenInfoCommand::DapGetWalletTokenInfoCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletTokenInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QString walletName = params[0];
    QString net = params[1];

    QStringList token;
    if(!(net.isEmpty() || net.isNull()
         || walletName.isEmpty() || walletName.isNull()))
    {
        QVariant v_result = cmdList->getWalletInfo(net, walletName);

        // if json :
        if(v_result.type() == QMetaType::QJsonDocument) {
            qWarning() << "NEED JSON PARSING";
            QJsonArray resultArr;
            for(auto item: token) resultArr.append(QJsonValue({item}));
            QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultArr}}));
            return resultDoc.toJson();
        }

        // if string :
        QString result = v_result.toString();

        QRegExp regex("wallet: (.+)\\s+addr:\\s+(.+)\\s+(balance)|(\\d+.\\d+)\\s\\((\\d+)\\)\\s(\\w+)");

        int pos = 0;
        while((pos = regex.indexIn(result, pos)) != -1)
        {
            if(regex.cap(2).isEmpty())
            {
                token.append(regex.cap(6));
                token.append(regex.cap(4));
                token.append(regex.cap(5));
            }
            pos += regex.matchedLength();
        }
    }

    QJsonArray resultArr;
    for(auto item: token) resultArr.append(QJsonValue({item}));
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultArr}}));
    return resultDoc.toJson();

}

void DapGetWalletTokenInfoCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[RESULT_KEY].toArray();

    QStringList resultList;
    for(int i = 0; i < resultArr.size(); i++) resultList.append(resultArr.at(i).toString());

    emit serviceResponded(resultList);
}

