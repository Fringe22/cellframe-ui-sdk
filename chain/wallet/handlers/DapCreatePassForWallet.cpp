#include "DapCreatePassForWallet.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    if(params.first().isEmpty())
    {
        return QVariant(QString("Error, password is not created"));
    }

    auto command = QString("%1 wallet convert -w %2 -password %3").arg(CLI_PATH).arg(params[0]).arg(params[1]);
    QString result = requestToNode(command);
    if(result.contains(SUCCESSFULL_MESSAGE))
    {
        return QVariant(QString("Success"));
    }

    return QVariant(QString("Error, password is not created"));
}
