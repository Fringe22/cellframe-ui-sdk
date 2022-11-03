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

    qDebug() << "DapGetWalletInfoCommand::respondToClient";

    QJsonObject walletObj;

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

            if (!netlist.contains(network))
                netlist.append(network);
        }
    }

    qDebug() << "netlist" << netlist;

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

            walletObj.insert("status", status);
            break;
        }
    }

    walletObj.insert("name", walletName);

    //------//

    if(status == "Active" || status.isEmpty())
    {
        QJsonArray networkArray;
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

                qDebug() << "Wallet" << walletName << "address" << match.captured(2)
                         << "network" << match.captured(3);

                QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
                QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
                QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;


                QJsonArray tokenArray;
                while (matchIt.hasNext())
                {
                    QRegularExpressionMatch match = matchIt.next();
                    qDebug() << "Token:" << match.captured(3)
                             << match.captured(1) << match.captured(2);

                    QJsonObject tokenObj;

                    tokenObj.insert("name", match.captured(3));
                    tokenObj.insert("coins", match.captured(1));
                    tokenObj.insert("datoshi", match.captured(2));

                    tokenArray.append(tokenObj);
                }
                QJsonObject networkObj;
                networkObj.insert("tokens", tokenArray);
                networkObj.insert("address", match.captured(2));
                networkObj.insert("name", net);

                networkArray.append(networkObj);
            }
        }
        walletObj.insert("networks", networkArray);
    }
    return walletObj;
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
