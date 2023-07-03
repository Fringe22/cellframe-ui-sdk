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
    QStringList params = args.toStringList();

    qDebug() << "DapGetWalletTokenInfoCommand::respondToClient";

    QStringList token;
    if(!(params[0].isEmpty() || params[0].isNull()
         || params[1].isEmpty() || params[1].isNull()))
    {
        QString command = QString("%1 wallet info -w %2 -net %3").arg(CLI_PATH).arg(params[0]).arg(params[1]);
        qInfo() << "command:" << command;
        QString result = requestToNode(command);
        qInfo() << "result:" << result.simplified();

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
