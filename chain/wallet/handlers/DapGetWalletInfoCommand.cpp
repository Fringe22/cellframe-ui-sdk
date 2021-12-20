#include "DapGetWalletInfoCommand.h"


const QString DapGetWalletInfoCommand::WALLET_NAME = "walletName";
const QString DapGetWalletInfoCommand::NETWORKS_INFO = "networksInfo";
const QString DapGetWalletInfoCommand::ADDRESS = "address";
const QString DapGetWalletInfoCommand::BALANCE = "balance";


/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    QString walletName = arg1.toString();

    QStringList netlist;
    QMap<QString, QStringList> chains;

//    QStringList networkLists;
    if (!arg2.canConvert<QStringList>())
        netlist.append(arg2.toString());
    else
    {
        QStringList tempList = arg2.toStringList();

        int i = 0;
        int net = -1;

        while (i < tempList.size())
        {
            if (tempList.at(i) == "[net]")
            {
                ++i;
                if (i >= tempList.size())
                    break;

                ++net;
                netlist.append(tempList.at(i));

                ++i;
                if (i >= tempList.size())
                    break;

                while (i < tempList.size()
                       && tempList.at(i) == "[chain]")
                {
                    ++i;
                    if (i >= tempList.size())
                        break;

                    if (chains.contains(netlist.last()))
                        chains[netlist.last()].append(tempList.at(i));
                    else
                        chains[netlist.last()] = QStringList(tempList.at(i));

                    ++i;
                    if (i >= tempList.size())
                        break;
                }
            }
            else
                ++i;
        }
    }

    qDebug() << "DapGetWalletInfoCommand::respondToClient"
             << "walletName" << walletName
             << "netlist" << netlist
             << "chains" << chains;

    QProcess process;
    QString command(QString("%1 wallet info -w %2 -net %3")
                    .arg(m_sCliPath)
                    .arg(walletName));

    DapWallet wallet;
    wallet.setName(walletName);

    for (const QString& net: netlist)
    {
        QString networkCommand = command.arg(net);

        qInfo() << "command:" << networkCommand;
        process.start(networkCommand);
        process.waitForFinished(-1);

        QString result(process.readAll());
        qInfo() << "result:" << result;

        //Name:
#ifdef Q_OS_WIN
        QRegularExpression regex(R"(^wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
#else
        QRegularExpression regex(R"(^wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
#endif
        QRegularExpressionMatch match = regex.match(result);
        if (!match.hasMatch())
        {
            qWarning() << "Can't parse result" << result;
        }
        else
        {
            QString network = match.captured(3);
            if (network != net)
                continue;

            wallet.addNetwork(net);

            wallet.addAddress(net, match.captured(2));

            if (chains.contains(net))
                wallet.addChains(net, chains.value(net));

            qDebug() << "Wallet" << walletName << "address" << match.captured(2)
                     << "network" << match.captured(3);

            QRegularExpression balanceRegex(R"((\d+.\d+) \((\d+)\) (\w+))");
            QRegularExpressionMatchIterator matchIt = balanceRegex.globalMatch(result);

            while (matchIt.hasNext())
            {
                QRegularExpressionMatch match = matchIt.next();
                qDebug() << "Token:" << match.captured(3)
                         << match.captured(1) << match.captured(2);

                DapWalletToken *token = new DapWalletToken();
                token->setName(match.captured(3));
                token->setBalance(match.captured(1).toDouble());
                token->setEmission(match.captured(2).toULongLong());
                token->setNetwork(net);

                wallet.addToken(token);
            }
        }
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << wallet;

    return QJsonValue::fromVariant(datas.toHex());
}
