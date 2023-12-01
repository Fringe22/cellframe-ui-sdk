#include "DapCommandList.h"
#include <QRegExp>
#include <QRegularExpression>
#include <QProcess>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QElapsedTimer>


#ifdef Q_OS_UNIX
// UNIX-socket
#include <QLocalSocket>
#else
// WinSocket
#include <winsock.h>
#endif


/// List all networks or list all chains in selected network
QStringList DapCommandList::getListNetworks() {

    QStringList listNetworks;

    auto command = QString("%1 net list").arg(CLI_PATH);  
    QVariant v_result = requestToNode(command);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return listNetworks;
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING for command: " << command;

        return listNetworks;
    }

    // string
    QString result = objResult["result"].toString();
    if (!result.contains("Socket connection err") &&
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove("\r");
        result.remove("\n");
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        {
            listNetworks = result.split("\t", QString::SkipEmptyParts);
        }
    }
    else
        qWarning() << "Net list ERROR! Result:" << result;

    return listNetworks;
}

/// Create new wallet
QVariant DapCommandList::addWallet(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 wallet new -w %2 -sign %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // sign

    if (!params[2].isEmpty())
        command += " -restore " + params[2];

    if(!params[3].isEmpty())
        command += " -password " + params[3];

    return requestToNode(std::move(command));
}

/// Create password for wallet
QVariant DapCommandList::createPassForWallet(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 wallet convert -w %2 -password %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // password

    return requestToNode(std::move(command));
}

/// Displays the current fee
QVariant DapCommandList::getFee(const QString &net) {

    auto command = QString("%1 net -net %2 get fee").arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// Orders list
QVariant DapCommandList::getListOrders(const QString &net) {

    auto command = QString("%1 net_srv -net %2 order find").arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// Ledger information
QVariant DapCommandList::getListTokens(const QString &net) {

    auto command = QString("%1 ledger list coins -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// Get request list of wallets
QVariant DapCommandList::getRequestListWallets() {

    auto command = QString("%1 wallet list").arg(CLI_PATH);

    return requestToNode(std::move(command));
}

/// Get list of wallets
QStringList DapCommandList::getListWallets() {

    QStringList resultList;

    const QString BACKUP = "Backup";
    const QString REGULAR_WALLET_ACTIVE = R"(^Wallet: (\S+)( \((\S+)\))?)";

    QVariant v_result = getRequestListWallets();

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return resultList;
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return resultList;
    }

    // string
    QString result = objResult["result"].toString();
    QRegularExpression rx(REGULAR_WALLET_ACTIVE, QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(result);
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        QString walletName = match.captured(1);
        if(BACKUP == match.captured(3)) continue;
        resultList.append(walletName);
        qDebug() << "getListWallets().append(" << walletName << ")";
    }

    return resultList;
}

/// Make transaction
QVariant DapCommandList::createTransaction(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 tx_create -net %2 -from_wallet %4 -to_addr %5 -token %6 -value %7 -fee %8 ")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // wallet name
                       .arg(params[2]) // address
                       .arg(params[3]) // token
                       .arg(params[4]) // value
                       .arg(params[5]); // commission

    return requestToNode(std::move(command));
}

/// Displays the current net status
QVariant DapCommandList::getNetworkState(const QString &net) {

    auto command = QString("%1 net -net %2 get status").arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// Display information of wallet
QVariant DapCommandList::getWalletInfo(const QString &net, const QString &wallet) {

    auto command = QString("%1 wallet info -w %2 -net %3").arg(CLI_PATH).arg(wallet).arg(net);

    return requestToNode(std::move(command));
}

/// Transaction history by wallet name
QVariant DapCommandList::getTXHistory(const QString &net, const QString &wallet) {

    auto command = QString("%1 tx_history -net %2 -w %3").arg(CLI_PATH).arg(net).arg(wallet);

    return requestToNode(std::move(command));
}

/// Get the exchange orders list within specified net name
QVariant DapCommandList::getXchangeOrdersList(const QString &net) {

    auto command = QString("%1 srv_xchange orders -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// List of all token pairs
QVariant DapCommandList::getXchangeTokenPairsList(const QString &net) {

    auto command = QString("%1 srv_xchange token_pair -net %2 list all")
                       .arg(CLI_PATH).arg(net);

    return requestToNode(std::move(command));
}

/// Get average rate for token pair
QVariant DapCommandList::getXchangeAverage(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange token_pair -net %2 price average"
                           " -token_from %3 -token_to %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token from
                       .arg(params[2]); // token to

    if(!(params[3].isEmpty() && params[4].isEmpty()))
        command += QString(" -time_from %1 -time_to %2")
                       .arg(params[3]) // time from
                       .arg(params[4]); // time to

    return requestToNode(std::move(command));
}

/// Print rate history for token pair
QVariant DapCommandList::getXchangeHistory(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange token_pair -net %2 price history"
                           " -token_from %3 -token_to %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token from
                       .arg(params[2]); // token to

    if(!(params[3].isEmpty() && params[4].isEmpty()))
        command += QString(" -time_from %1 -time_to %2")
                       .arg(params[3]) // time from
                       .arg(params[4]); // time to

    return requestToNode(std::move(command));
}

/// List of exchange transactions
QVariant DapCommandList::getXchangeList(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange tx_list -net %2")
                       .arg(CLI_PATH)
                       .arg(params[1]); // net

    if(params[0] == "GetOrdersPrivate")
        command += QString(" -addr %1 ")
                       .arg(params[2]); // address

    if(!(params[3].isEmpty() && params[4].isEmpty()))
        command += QString(" -time_from %1 -time_to %2")
                       .arg(params[3]) // time from
                       .arg(params[4]); // time to

    return requestToNode(std::move(command));
}

/// Proc mempool entrie with specified hash for selected chain network
QVariant DapCommandList::mempoolProcess(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 mempool_proc -net %2 -chain %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]); // chain

    return requestToNode(std::move(command));
}

/// Find and establish links and stay online
QVariant DapCommandList::networkGoTo(const QVariant &args) {

    QStringList params = args.toStringList();

    QString target = params[1] == "true" ? "online" : "offline";

    auto command = QString("%1 net -net %2 go %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(target);

    return requestToNode(std::move(command));
}

/// Find and establish links and stay online
QVariant DapCommandList::networkSingleSync(const QString &net) {

    auto command = QString("%1 net -net %2 go sync")
                       .arg(CLI_PATH)
                       .arg(net);

    return requestToNode(std::move(command));
}

/// Stop application and exit
void DapCommandList::restartNode() {

    auto command = QString("%1 exit").arg(CLI_PATH);

    requestToNode(std::move(command));
}

/// Delete chain files or global database
QVariant DapCommandList::removeChainsOrGdb(const QVariant &args) {

    QString flag = args.toStringList().first();

    QString command;
    QVariant result;

    if(flag == "chains")
    {
        command = QString("%1 remove -chains -all").arg(CLI_PATH);
        result = requestToNode(command);
    }
    else if(flag == "gdb")
    {
        command = QString("%1 remove -gdb").arg(CLI_PATH);
        result = requestToNode(command);
    }
    else
    {
        command = QString("%1 remove -chains -all").arg(CLI_PATH);
        result = requestToNode(command);

        command = QString("%1 remove -gdb").arg(CLI_PATH);
        QVariant result_2 = requestToNode(command);

        // check is it json
        QJsonDocument chainsResult = QJsonDocument::fromVariant(result);
        if(chainsResult.isNull()) return QVariant();
        QJsonObject chains = chainsResult.object();

        QJsonDocument gdbResult = QJsonDocument::fromVariant(result_2);
        if(gdbResult.isNull()) return QVariant();
        QJsonObject gdb = gdbResult.object();

        // concatenate
        QJsonObject both;
        both["chains"] = chains;
        both["gdb"] = gdb;

        QJsonDocument bothResult(both);
        result = bothResult.toVariant();
    }

    return result;
}

/// Send a response to the client
QVariant DapCommandList::runCmd(const QVariant &args) {

    QStringList params = args.toStringList();

    QString modePath = params[2].toInt() > 0 ? CLI_PATH : TOOLS_PATH;

    auto command = QString("%1 %2").arg(modePath).arg(params[0]);

    return requestToNode(std::move(command));
}

/// Token declaration
QVariant DapCommandList::tokenDecl(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 token_decl -net %2 -token %3 -total_supply %4 -certs %5 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20")
                       .arg(CLI_PATH)
                       .arg(params[1]) // net
                       .arg(params[2]) // name
                       .arg(params[0]) // supply
                       .arg(params[3]); // cert

    return requestToNode(std::move(command));
}

/// Token emission
QVariant DapCommandList::tokenEmission(const QVariant &args) {

    QStringList params = args.toStringList();

    QString command = QString("%1 token_emit -net %2 -addr %3 -token %4 -certs %5 -emission_value %6")
                          .arg(CLI_PATH)
                          .arg(params[2]) // net
                          .arg(params[1]) // addr
                          .arg(params[3]) // name
                          .arg(params[4]) // cert
                          .arg(params[0]); // amount

    return requestToNode(std::move(command));
}

/// Return software version
QVariant DapCommandList::getVersion() {

    auto command = QString("%1 version").arg(CLI_PATH);

    QVariant v_result = requestToNode(command);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return "";
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING for command: getVersion()";

        return "";
    }

    // string
    QString result = objResult["result"].toString();
    result = result.trimmed();

    QRegularExpression regex(R"(version (\S+))");
    QRegularExpressionMatch match = regex.match(result);

    if(!match.hasMatch())
    {
        qWarning() << "getVersion(): The output of the node version information has changed";
        return "";
    }

    QString version = match.captured(1);
    if(version.isEmpty())
    {
        qWarning() << "getVersion(): Couldn't find out the node version";
        return "";
    }

    return version;
}

/// Activate or deactivate wallet
QVariant DapCommandList::walletActivateOrDeactivate(const QVariant &args) {

    QStringList params = args.toStringList();

    bool activate = params[1] == "activate";
    QString target = activate == true ? "activate" : "deactivate";

    auto command = QString("%1 wallet %2 -w %3 -password %4")
                       .arg(CLI_PATH)
                       .arg(target) // "activate" or "deactivate"
                       .arg(params[0]) // name wallet
                       .arg(params[2]); // password

    if(activate) command += QString(" -ttl %1").arg(params[3]);

    return requestToNode(std::move(command));
}

/// Create a new order and tx with specified amount of datoshi to exchange with specified rate (buy / sell)
QVariant DapCommandList::xchangeOrderCreate(const QVariant &args) {

    QStringList params = args.toStringList();

    QString checkPut = params[5];

    QString rate;
    if(checkPut.contains(".") && checkPut[checkPut.length() - 1] != ".")
        rate = checkPut;
    else
        rate = QString::number(params[5].toDouble(), 'f', 1);

    auto command = QString("%1 srv_xchange order create -net %2 -token_sell %3 -token_buy %4 -wallet %5 -coins %6 -rate %7")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token sell
                       .arg(params[2]) // token buy
                       .arg(params[3]) // wallet name
                       .arg(params[4]) // coins
                       .arg(rate); // rate

    return requestToNode(std::move(command));
}

/// Exchange tokens with specified order within specified net name. Specify how many datoshies to sell with rate specified by order
QVariant DapCommandList::xchangeOrderPurchase(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange purchase -order %2 -net %3 -wallet %4 -coins %5")
                       .arg(CLI_PATH)
                       .arg(params[0]) // order hash
                       .arg(params[1]) // net
                       .arg(params[2]) // wallet name
                       .arg(params[3]); // coins

    return requestToNode(std::move(command));
}

/// Remove order with specified order hash in specified net name
QVariant DapCommandList::xchangeOrderRemove(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange price remove -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token sell
                       .arg(params[0]) // net
                       .arg(params[3]); // token buy

    return requestToNode(std::move(command));
}

/// List mempool (entries or transaction) for (selected chain network or wallet)
QVariant DapCommandList::getListMempool(const QString &net, const QString &wallet) {

    auto command = QString("%1 mempool_list -net %2 -w %3 -chain main ")
                       .arg(CLI_PATH)
                       .arg(net)
                       .arg(wallet);

    return requestToNode(command);
}

// Convert old 'cli-rpc' cmd to new 'json-rpc'
QString convertCliToJson(const QString &cmd) {

    QStringList cmdStringList = cmd.split(" ");

    QString cmdMethod = cmdStringList[1];
    QString cmdID = "100"; // temp

    if(!cmdMethod.isEmpty()) {

        QJsonObject jsonObj;
        QJsonArray jsonArr;
        QString jsonRequest;

        // method
        jsonObj["method"] = cmdMethod;

        // params
        QString jsonParams = cmdMethod;
        for(int i = 2 ; i < cmdStringList.size() ; i++ ) {
            jsonParams.append(";");
            jsonParams.append(cmdStringList[i]);
        }
        jsonArr.append(QJsonValue(jsonParams));
        jsonObj["params"] = jsonArr;

        // id
        jsonObj["id"] = cmdID;

        QJsonDocument jsonDoc(jsonObj);
        jsonRequest = QString::fromUtf8(jsonDoc.toJson());

        return jsonRequest;
    } else {
        qWarning() << "Unknown command: " << cmd;
        return "";
    }
}

QVariant DapCommandList::requestToNodeThroughCli(QString cmd) {

    QString result;

    QProcess process;
    process.start(cmd);
    /// TODO: if you need a list of output commands, then uncomment.
    /// In the usual case, it is better to avoid this because it causes logging redundancy.
    //qQDebug() << "command:" << cmd;

    if(process.waitForFinished(10000)) {
        result = QString::fromLatin1(process.readAll());
    } else {
        qWarning() << QString("Timeout request: %1").arg(cmd);
        return QVariant();
    }

    QJsonObject obj;
    obj["result"] = result;
    QJsonDocument jsonAnswer(obj);

    return jsonAnswer.toVariant();
}



QVariant DapCommandList::requestToNode(QString cmd) {

    // uncomment it if you need old cli-rpc
    //return requestToNodeThroughCli(cmd);

    // Convert old 'cli-rpc' cmd to new 'json-rpc'
    QString jsonRequest = convertCliToJson(cmd);
    if(jsonRequest.isEmpty()) {
        return QVariant();
    }

    // HTTP request
    QString answer;
    QString httpRequest = "POST http://localhost/connect HTTP/1.1\r\n"
                          "Host: localhost\r\n"
                          "Content-Type: application/json\r\n"
                          "Content-Length: " + QString::number(jsonRequest.length()) + "\r\n"
                                                                    "\r\n" + jsonRequest;

#ifdef Q_OS_UNIX
    // Linux & Mac (unix-socket)
    QLocalSocket socket;
    socket.setServerName(socketPath);
    socket.connectToServer();

    if (socket.waitForConnected()) {
        // send request
        socket.write(httpRequest.toUtf8());
        // read reply
        if (socket.waitForReadyRead()) {
            QByteArray responseData = socket.readAll();
            answer = QString::fromUtf8(responseData);
        } else {
            qWarning() << "Error. Can't read answer from Unix-socket:" << socket.errorString();
        }

        // close socket
        socket.close();
    } else {
        // connecting error
        qWarning() << "Connection to Unix-socket failed:" << socket.errorString();
        return QVariant();
    }
#else
    // Windows (winsock)
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        qWarning() << "Can't init winsock";
        return QVariant();
    }
    // create
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        qWarning() << "Can't create winsock";
        WSACleanup();
        return QVariant();
    }
    // set
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(socketPort);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    // connect
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR) {
        qWarning() << "Winsock can't connect";
        closesocket(clientSocket);
        WSACleanup();
        return QVariant();
    }
    // send data
    if (send(clientSocket, httpRequest.toUtf8(), httpRequest.length(), 0) == SOCKET_ERROR) {
        qWarning() << "Winsock can't send data";
        closesocket(clientSocket);
        WSACleanup();
        return QVariant();
    }
    // read data
    char buffer[1024];
    while (true) {
        ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead == -1) {
            qWarning() << "Error while read data from socket";
            break;
        } else if (bytesRead == 0) {
            break;
        } else {
            buffer[bytesRead] = '\0';
            answer.append(buffer);
        }
    }
    // close socket
    closesocket(clientSocket);
    WSACleanup();
#endif

    // Get http body
    int bodyIndex = answer.indexOf("\r\n\r\n");
    if (bodyIndex != -1) {
        answer.remove(0, bodyIndex + 4);
    } else {
        qWarning() << "can't parsing body of HTTP answer, because 'CRLFCRLF' not found. [cmd:" << cmd << "]";
        return QVariant();
    }

    // Parsing json answer
    QJsonDocument jsonAnswer = QJsonDocument::fromJson(answer.toUtf8());
    if (jsonAnswer.isNull()) {
        qWarning() << "can't parsing answer, because it's not a JSON object";
        return QVariant();
    }

    return jsonAnswer.toVariant();
}
