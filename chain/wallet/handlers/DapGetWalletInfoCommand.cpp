#include "DapGetWalletInfoCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"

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
QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

//    qDebug() << "DapGetWalletInfoCommand::respondToClient";

    QString tempResult;

    QJsonObject walletObj;

    QString walletName = params[0];
    QString update = params[1];

    // get list networks
    QStringList netlist = cmdList->getListNetworks();

    // get list wallets
    QVariant v_res = cmdList->getRequestListWallets();

    // if json :
    if(v_res.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return QJsonDocument().toJson();
    }

    // if string :
    QString res = v_res.toString();
    res.remove("\r");

    // check status wallet
    QString status;

    QRegularExpression rx(REGULAR_WALLET_ACTIVE, QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(res);
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        QString wallet_Name = match.captured(1);
        if(walletName == wallet_Name)
        {
            status = match.captured(3);
            if(BACKUP == status) continue;
            walletObj.insert("status", status);
            break;
        }
    }
    walletObj.insert("name", walletName);

    //------//

    if(status == "Active" || status.isEmpty())
    {
        QJsonArray networkArray;

        DapTransactionQueueController* transactionController = DapTransactionQueueController::getTransactionController();

        for (const QString &net: netlist)
        {
            // get wallet addresses
            QVariant v_result_tokens = cmdList->getWalletInfo(net, walletName);

            // if json :
            if(v_result_tokens.type() == QMetaType::QJsonDocument) {
                qWarning() << "NEED JSON PARSING";
                break;
            }

            // if string :
            QString result_tokens = v_result_tokens.toString();

            //Name:
    #ifdef Q_OS_WIN
            QRegularExpression regex(R"(wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
    #else
            QRegularExpression regex(R"(wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
    #endif
            QRegularExpressionMatch match = regex.match(result_tokens);
            if (!match.hasMatch())
            {
                qWarning() << "Can't parse result" << result_tokens;
                return "";
            }
            else
            {
                QString network = match.captured(3);
                if (network != net)
                    continue;

//                qDebug() << "Wallet" << walletName << "address" << match.captured(2)
//                         << "network" << match.captured(3);

                QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
                QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
                QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;


                QJsonArray tokenArray;
                while (matchIt.hasNext())
                {
                    QRegularExpressionMatch match = matchIt.next();
//                    qDebug() << "Token:" << match.captured(3)
//                             << match.captured(1) << match.captured(2);

                    QJsonObject tokenObj;

                    tokenObj.insert("name", match.captured(3));
                    tokenObj.insert("coins", match.captured(1));

                    tokenObj.insert("datoshi", match.captured(2));
                    tokenObj.insert("availableCoins", "");
                    tokenObj.insert("availableDatoshi", "");
                    if(transactionController)
                    {
                        QString availableDatoshi, availableCoins;
                        transactionController->setCommisionInfoCallback([this](const QString& net){
                            return cmdList->getNetCommissionInfo(net);
                        });
                        if(transactionController->getAvailableBalance(walletName, match.captured(2), net,
                                                                       match.captured(3), availableDatoshi, availableCoins))
                        {
                            tokenObj.insert("availableCoins", availableCoins);
                            tokenObj.insert("availableDatoshi", availableDatoshi);
                        }
                    }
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

//    if (tempResult != lastResult || update == "true")
//    {
//        lastResult = tempResult;

        QJsonDocument doc;
        doc.setObject(walletObj);
        return doc.toJson();
//    }
//    else
//        return QVariant(QString("isEqual"));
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
