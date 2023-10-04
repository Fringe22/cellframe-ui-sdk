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

    QVariant v_resources = cmdList->getListWallets();

    // if json :
    if(v_resources.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return QString("Success");
    }

    // if string :
    QString resources = v_resources.toString();
    QRegularExpression rx(REGULAR_WALLET_ACTIVE, QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(resources);
    while (itr.hasNext())
    {
        QJsonObject walletObj;
        QRegularExpressionMatch match = itr.next();
        walletObj.insert("name", match.captured(1));

        QString status = match.captured(3);
        walletObj.insert("status", status);

        if(BACKUP == match.captured(3)) continue;
        walletsArray.append(walletObj);
    }

    walletsDoc.setArray(walletsArray);

    return walletsDoc.toJson();
}
