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

        // check is it json
        QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
        if(jsonResult.isNull()) return token;
        QJsonObject objResult = jsonResult.object();

        // json
        if(objResult["result"].isObject() || objResult["result"].isArray()) {
            qWarning() << "NEED JSON PARSING";

            return token;
        }

        // string
        QString result = objResult["result"].toString();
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

    return token;
}
