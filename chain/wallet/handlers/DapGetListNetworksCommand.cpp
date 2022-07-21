#include "DapGetListNetworksCommand.h"

#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath),
    reading_chains(false)
{
    DapConfigReader configReader;

    reading_chains = configReader.getItemBool("general", "reading_chains", false);
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListNetworksCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    Q_UNUSED(arg1)
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)


    QStringList networksList;
    QProcess process;
    QString command = QString("%1 net list").arg(m_sCliPath);

    if (arg1.toString() == "chains" && reading_chains)
        command += " chains";
    qInfo() << "command:" << command;

    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
    qInfo() << "DapGetListNetworksCommand result:" << result;

    QStringList list;

    if (arg1.toString() == "chains")
    {
        if (reading_chains)
        {
            result.remove(' ');
            result.remove('\r');
            result.remove("Networks:");
            result.remove(':');
            if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
            {
                list = result.split('\n', QString::SkipEmptyParts);
            }

            int i = 0;
            while (i < list.size())
            {
                if (list.at(i).at(0) == '\t')
                    list[i].remove(0, 1);
                // network name
                if (list.at(i).at(0) != '\t')
                {
                    list.insert(i, "[net]");
                    ++i;
                }
                // chain name
                else
                {
                    list[i].remove(0, 1);
                    list.insert(i, "[chain]");
                    ++i;
                }
                ++i;
            }
        }
        else
        {
            QStringList list;

            result.remove(' ');
            result.remove('\r');
            result.remove('\t');
            result.remove("Networks:");
            if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
            {
                list = result.split('\n', QString::SkipEmptyParts);
            }

            QStringList outList;

            for (QString net : list)
            {
                outList.append("[net]");
                outList.append(net);

                outList.append("[chain]");

                if (net == "subzero")
                    outList.append("support");
                else if(net == "kelvin-testnet")
                    outList.append("plasma");
                else if(net != "private")
                    outList.append("main");
                else
                    outList.append("support");
            }

            list = outList;
        }
    }
    else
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

    qDebug() << "list" << list;

    return list;
}
