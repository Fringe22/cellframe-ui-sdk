#include "DapRunCmdCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapRunCmdCommand::DapRunCmdCommand(const QString &asServicename, QObject *parent, const QString &asCliPath, const QString &asToolPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
    , m_sToolPath(asToolPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Command.
/// @param arg2...arg10 Parameters.
/// @return Reply to client.
QVariant DapRunCmdCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    QString modePath = "";

    if(params[2].toInt())
        modePath = m_sCliPath;
    else
        modePath = m_sToolPath;

    qDebug() << "DapRunCmdCommand::respondToClient";
    QString command = QString("%1 %2").arg(modePath).arg(params[0]);
    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();


    if(params[1] == "isConsole")
    {
        if(result.length() > 14000)
        {
            int deleteLen = result.length() - 14000;
            result.remove(0,deleteLen);
        }
    }

    QJsonArray response;
    response.append(QJsonValue(params[0]));
    response.append(QJsonValue(result));



    return response;
}
