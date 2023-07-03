#include "DapGetListWalletsCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListWalletsCommand::DapGetListWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListWalletsCommand::respondToClient(const QVariant &args)
{
    Q_UNUSED(args)

    QJsonDocument walletsDoc;
    QJsonArray walletsArray;

    qDebug() << "DapGetListWalletsCommand::respondToClient";

    QString command = QString("%1 wallet list").arg(m_sCliPath);
    qInfo() << "command:" << command;
    QString resources = requestToNode(command);
    qInfo() << "result:" << resources.simplified();

    QRegularExpression rx(R"(^Wallet: (\S+)( (\S+))?)", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(resources);
    while (itr.hasNext())
    {
        QJsonObject walletObj;
        QRegularExpressionMatch match = itr.next();

        walletObj.insert("name", match.captured(1));

        QString status = match.captured(3);
        if(!status.isEmpty())
            status = status.remove("(").remove(")");

        walletObj.insert("status", status);

        walletsArray.append(walletObj);
    }

    walletsDoc.setArray(walletsArray);

    return walletsDoc.toJson();
}
