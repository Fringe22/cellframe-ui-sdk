#include "DapGetWalletInfoCommand.h"


//const QString DapGetWalletInfoCommand::WALLET_NAME = "walletName";
//const QString DapGetWalletInfoCommand::NETWORKS_INFO = "networksInfo";
//const QString DapGetWalletInfoCommand::ADDRESS = "address";
//const QString DapGetWalletInfoCommand::BALANCE = "balance";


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

/*    QString walletName = arg1.toString();

    QStringList networkLists;
    if (!arg2.canConvert<QStringList>())
        networkLists.append(arg2.toString());
    else
        networkLists = arg2.toStringList();


    QProcess process;
    QString command(QString("%1 wallet info -w %2 -net %3")
                    .arg(m_sCliPath)
                    .arg(walletName));

    QJsonObject returnValue;
    QJsonObject networks;
    for (const QString& network: networkLists)
    {
        QString networkCommand = command.arg(network);
        process.start(networkCommand);

        process.waitForFinished(-1);
        QString result(process.readAll());


        //Name:
#ifdef Q_OS_WIN
        QRegularExpression regex(R"(^wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
#else
        QRegularExpression regex(R"(^wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
#endif
        QRegularExpressionMatch match = regex.match(result);
        if (!match.hasMatch()) {
            qWarning() << "Can't parse result" << result;
            return {};
        }
        returnValue.insert(WALLET_NAME, match.captured(1));

        QString networkName = match.captured(3);
        QJsonObject networkInfo {{
            ADDRESS, match.captured(2)
        }};

        //Balance:
        QRegularExpression balanceRegex(R"((\d+.\d+) \((\d+)\) (\w+))");
        QRegularExpressionMatchIterator matchIt = balanceRegex.globalMatch(result);

        QJsonObject balance;
        while (matchIt.hasNext())
        {
            QRegularExpressionMatch match = matchIt.next();
            QString amount = match.captured(2);
            QString token = match.captured(3);
            balance.insert(token, amount);
        }

        networkInfo.insert(BALANCE, balance);
        networks.insert(networkName, networkInfo);
    }
    returnValue.insert(NETWORKS_INFO, networks);
    return returnValue;
    */

    qDebug() << "DapGetWalletInfoCommand::respondToClient";

    QString walletName = arg1.toString();

    QStringList netlist;
    QMap<QString, QStringList> chains;

    QStringList networks = arg2.toString().split("/");

    qDebug() << "networks" << networks;

    for (QString str : networks)
    {
        QStringList networkinfo = str.split(":");

        if (networkinfo.size() == 2)
        {
            QString network = networkinfo.at(0);
            QString chain = networkinfo.at(1);

            qDebug() << "network" << network
                     << "chain" << chain;

            if(network != "private")
            {
                if(network != "subzero")
                    chain = "main";
                else
                    chain = "support";
            }

            if (!netlist.contains(network))
                netlist.append(network);

            if (chains.contains(network))
                chains[network].append(chain);
            else
                chains[network] = QStringList(chain);
        }
    }

    qDebug() << "netlist" << netlist;
    qDebug() << "chains" << chains;

    DapWallet wallet;
    wallet.setName(walletName);

    //check status wallet

    QString status;
    QProcess process;
    QString command = QString("%1 wallet list").arg(m_sCliPath);
    process.start(command);
    process.waitForFinished(-1);
    QString res = QString::fromLocal8Bit(process.readAll());
    res.remove("\r");
    QRegularExpression rx(R"(^Wallet: (\S+)( (\S+))?)", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(res);
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        QString wallet_Name = match.captured(1);
        if(walletName == wallet_Name)
        {
            status = match.captured(3);

            if(!status.isEmpty())
                status = status.remove("(").remove(")");

            wallet.setStatus(status);
            break;
        }
    }
    //------//

    if(status == "Active" || status.isEmpty())
    {
        for (QString net: netlist)
        {
            qDebug() << "Wallet" << walletName << "added network:" << net;
            QProcess process_token;
            QString command = QString("%1 wallet info -w %2 -net %3")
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
                    token->setNetwork(net);

                    qDebug() << "FullBalance" << token->getFullBalance()
                        << "Datoshi" << token->getDatoshi();

                    wallet.addToken(token);
                }
            }
        }
    }

    QByteArray datas;
    QDataStream out(&datas, QIODevice::WriteOnly);
    out << wallet;

    return QJsonValue::fromVariant(datas.toHex());
}

/// Reply from service.
/// @details Performed on the service side.
/// @return Service reply.
QVariant DapGetWalletInfoCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());

    emit serviceResponded(reply->response().toJsonValue().toVariant().toByteArray());

    return reply->response().toJsonValue().toVariant();
}
