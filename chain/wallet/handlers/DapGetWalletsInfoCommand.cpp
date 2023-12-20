#include <QtDebug>
#include "DapGetWalletsInfoCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"

#include "dapconfigreader.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletsInfoCommand::DapGetWalletsInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletsInfoCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    bool update = params[0] == "true";

    QJsonArray walletsArray;

    // get list networks
    QStringList netlist = cmdList->getListNetworks();

    // get list wallets
    QVariant v_res = cmdList->getListWallets();

    // if json :
    if(v_res.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return QVariant(QString());
    }

    // if string :
    QString res = v_res.toString();
    res.remove("\r");

    QRegularExpression rx(REGULAR_WALLET_ACTIVE, QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(res);
    while (itr.hasNext())
    {
        QJsonObject walletObj;

        QRegularExpressionMatch match = itr.next();
        QString walletName = match.captured(1);
        QString status = match.captured(3);

        if(BACKUP == status) continue;

        walletObj.insert("name", walletName);
        walletObj.insert("status", status);

        if(status == "Active" || status.isEmpty())
        {
            QJsonArray networkArray;
            DapTransactionQueueController* transactionController = DapTransactionQueueController::getTransactionController();
            for (const QString &net: qAsConst(netlist))
            {
                // qDebug() << "Wallet" << walletName << "added network:" << net;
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
                }
                else
                {
                    QString network = match.captured(3);
                    if (network != net)
                        continue;

//                    qDebug() << "Wallet" << walletName << "address" << match.captured(2)
//                             << "network" << match.captured(3);

                    QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
                    QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
                    QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
                    QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
                    QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;

                    QJsonArray tokenArray;

                    while (matchIt.hasNext())
                    {
                        QJsonObject tokenObj;
                        QRegularExpressionMatch match = matchIt.next();
//                        qDebug() << "Token:" << match.captured(3)
//                                 << match.captured(1) << match.captured(2);
                        tokenObj.insert("name", match.captured(3));
                        tokenObj.insert("coins", match.captured(1));
                        tokenObj.insert("datoshi", match.captured(2));
                        tokenObj.insert("availableCoins", "");
                        tokenObj.insert("availableDatoshi", "");
                        if(transactionController)
                        {
                            QString availableDatoshi, availableCoins;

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
        walletsArray.append(walletObj);
    }

    QJsonDocument docResult;
    docResult.setArray(walletsArray);

    if(buffer != docResult.toJson() || update)
    {
        buffer = docResult.toJson();
        return docResult.toJson();
    } else {
        return QVariant(QString("isEqual"));
    }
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
