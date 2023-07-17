#include "DapGetListNetworksCommand.h"

#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    Q_UNUSED(args)

    QStringList list;
    QString command = QString("%1 net list").arg(m_sCliPath);

    qInfo() << "command:" << command;

    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    if (!result.contains("Socket connection err") &&
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove('\r');
        result.remove('\t');
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        {
            list = result.split('\n', QString::SkipEmptyParts);
        }
    }
    else
        qWarning() << "Net list ERROR! Result:" << result;

//    qDebug() << "list" << list;

    return list;
}
