#include "DapRemoveChainsOrGdbCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapRemoveChainsOrGdbCommand::respondToClient(const QVariant &args)
{
    QString flag = args.toStringList().first();

    QString command;
    QString result;


    if(flag == "chains")
    {
        command = QString("%1 remove -chains -all").arg(m_sCliPath);
        result = requestToNode(command);

        return result;
    }
    else if(flag == "gdb")
    {
        command = QString("%1 remove -gdb").arg(m_sCliPath);
        result = requestToNode(command);

        return result;
    }
    else
    {
        QString res;

        command = QString("%1 remove -chains -all").arg(m_sCliPath);
        result = requestToNode(command);
        res = result;

        command = QString("%1 remove -gdb").arg(m_sCliPath);
        result = requestToNode(command);
        res += "\n" + result;

        return res;
    }
}
