#include <QtDebug>
#include "DapGetWalletsInfoCommand.h"

#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletsInfoCommand::DapGetWalletsInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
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
QVariant DapGetWalletsInfoCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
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

    qDebug() << "DapGetWalletsInfoCommand::respondToClient";

    QList<DapWallet> wallets;

    QStringList netlist;
    QMap<QString, QStringList> chains;

    QProcess processN;
    QString command;
    if (reading_chains)
        command = QString("%1 net list chains").arg(m_sCliPath);
    else
        command = QString("%1 net list").arg(m_sCliPath);

    qInfo() << "command:" << command;
    processN.start(command);
    processN.waitForFinished(-1);
    QString result = QString::fromLatin1(processN.readAll());
    qInfo() << "result:" << result;

    if (reading_chains)
    {
        result.remove(' ');
        result.remove('\r');
        result.remove("Networks:");
        result.remove(':');

        QStringList list;


        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        {
            list = result.split("\n", QString::SkipEmptyParts);
        }

        qDebug() << "Result list" << list;

        for (QString str: list)
        {
            if (str.at(0) == '\t')
                str.remove(0, 1);

            // network name
            if (str.at(0) != '\t')
            {
                netlist.append(str);
                qDebug() << "network name" << str;
            }
            // chain name
            else
            {
                str.remove(0, 1);

                if (netlist.isEmpty())
                    continue;

                qDebug() << "chain name" << str;

                if (chains.contains(netlist.last()))
                    chains[netlist.last()].append(str);
                else
                    chains[netlist.last()] = QStringList(str);
            }
        }
    }
    else
    {
        result.remove(' ');
        result.remove('\r');
        result.remove('\t');
        result.remove("Networks:");

        QStringList list;

        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        {
            list = result.split('\n', QString::SkipEmptyParts);
        }

        QStringList outList;

        for (QString net : list)
        {
            netlist.append(net);
            outList.append("[net]");
            outList.append(net);
            outList.append("[chain]");

            if (net != "private")
            {
                if(net != "subzero")
                    chains[netlist.last()] = QStringList("main");
                else
                    chains[netlist.last()] = QStringList("support");
            }
            else
                chains[netlist.last()] = QStringList("zero");
        }

        list = outList;
    }

    qDebug() << "netlist" << netlist;
    qDebug() << "chains" << chains;

    QProcess process;
    command = QString("%1 wallet list").arg(m_sCliPath);
    qInfo() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString res = QString::fromLocal8Bit(process.readAll());
    qInfo() << "result:" << res;
    res.remove("\r");
    QRegularExpression rx("wallet:\\s(.+)\\s", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(res);
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        QString walletName = match.captured(1);
        DapWallet wallet;
        wallet.setName(walletName);

        for (QString net: netlist)
        {
            qDebug() << "Wallet" << walletName << "added network:" << net;
            QProcess process_token;
            command = QString("%1 wallet info -w %2 -net %3")
                    .arg(m_sCliPath)
                    .arg(walletName)
                    .arg(net);
            qInfo() << "command:" << command;
            process_token.start(command);

            process_token.waitForFinished(-1);
            QByteArray result_tokens = process_token.readAll();
            qInfo() << "result:" << result_tokens;

            //Name:
#ifdef Q_OS_WIN
            QRegularExpression regex(R"(^wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
#else
            QRegularExpression regex(R"(^wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
#endif
            QRegularExpressionMatch match = regex.match(result_tokens);
            if (!match.hasMatch())
            {
                qWarning() << "Can't parse result" << result_tokens;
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

                QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
                QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
                QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;

                while (matchIt.hasNext())
                {
                    QRegularExpressionMatch match = matchIt.next();
                    qDebug() << "Token:" << match.captured(3)
                             << match.captured(1) << match.captured(2);

                    DapWalletToken *token = new DapWalletToken();
                    token->setName(match.captured(3));
                    token->setFullBalance(match.captured(1));
                    token->setDatoshi(match.captured(2));
//                    token->setBalance(match.captured(1).toDouble());
//                    token->setEmission(match.captured(2).toULongLong());
                    token->setNetwork(net);

//                    QString balanceWithoutZeros = match.captured(1);
//                    while (balanceWithoutZeros.back() == '0')
//                        balanceWithoutZeros.remove(balanceWithoutZeros.length()-1, 1);
//                    if (balanceWithoutZeros.back() == '.')
//                        balanceWithoutZeros.remove(balanceWithoutZeros.length()-1, 1);

//                    balanceWithoutZeros.remove( QRegExp("^[0]*") );
//                    if(!balanceWithoutZeros.isEmpty())
//                    {
//                        if (balanceWithoutZeros.at(0) == '.')
//                            balanceWithoutZeros.insert(0,'0');
//                    }
//                    else
//                        balanceWithoutZeros.insert(0,'0');

//                    token->setBalanceWithoutZeros(balanceWithoutZeros);

                    qDebug() << "FullBalance" << token->getFullBalance()
//                        << "BalanceWithoutZeros" << token->getBalanceWithoutZeros()
                        << "Datoshi" << token->getDatoshi();

                    wallet.addToken(token);
                }
            }

        }
        wallets.append(wallet);
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << wallets;

    return QJsonValue::fromVariant(datas.toHex());
}


/// Reply from service.
/// @details Performed on the service side.
/// @return Service reply.
QVariant DapGetWalletsInfoCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());

    emit serviceResponded(reply->response().toJsonValue().toVariant().toByteArray());

    return reply->response().toJsonValue().toVariant();
}
