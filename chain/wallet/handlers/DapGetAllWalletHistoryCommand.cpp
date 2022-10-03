#include "DapGetAllWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetAllWalletHistoryCommand::DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapGetAllWalletHistoryCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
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

    qDebug() << "DapGetAllWalletHistoryCommand::respondToClient"; // << arg1.toString();

    QList<DapWalletHistoryEvent> events;

    QStringList networks = arg1.toString().split("/");

    for (QString str : networks)
    {
        QStringList networkinfo = str.split(":");

        if (networkinfo.size() == 3)
        {
            QProcess process;

            QString command = QString("%1 tx_history -net %2 -chain %3 -addr %4").arg(m_sCliPath)
                    .arg(networkinfo.at(0)).arg(networkinfo.at(1)).arg(networkinfo.at(2));
            qInfo() << "command:" << command;
            process.start(command);
            process.waitForFinished(-1);
            QByteArray result = process.readAll();
//            qInfo() << "result:" << result;

            if(!result.isEmpty())
            {

                QRegularExpression regular(R"(^TX hash (\S+) (.+)\n\t(.+)\n\trecv (\S+) (\S+) (\S+) (\S+))", QRegularExpression::MultilineOption);
                QRegularExpressionMatchIterator matchItr = regular.globalMatch(result);

                while (matchItr.hasNext())
                {
                    DapWalletHistoryEvent event;
                    QRegularExpressionMatch match = matchItr.next();

                    QDateTime date = QDateTime::fromString(match.captured(3));
                    QLocale setLocale  = QLocale(QLocale::English, QLocale::UnitedStates);
                    event.setDate(date.toString("yyyy-MM-dd"));
                    event.setStatus(match.captured(7) == "send" ? "Sent" : "Received");
                    event.setDatoshi(match.captured(4));
                    event.setName(match.captured(5));
                    event.setWallet(arg2.toString());
                    event.setNetwork(networkinfo.at(0));
                    event.setSecsSinceEpoch(date.toSecsSinceEpoch());

                    QStringList s = match.capturedTexts();
                    QString txHash = s[0].split(" ")[0].split("\n")[0];
                    event.setHash(match.captured(1));

                    events.append(event);
                }
            }
        }
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << events;

    return QJsonValue::fromVariant(datas.toHex());
}
