#include "DapCommandList.h"
#include <QFile>
#include <QTcpSocket>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <string>

#define SOCKET_PATH "/opt/cellframe-node/var/run/node_cli"

DapCommandList::DapCommandList()
{
}

/// List all networks or list all chains in selected network
QStringList DapCommandList::getListNetworks() {

    auto command = QString("%1 net list").arg(CLI_PATH);

    QStringList listNetworks;
    QString result = requestToNode(command);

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
QString DapCommandList::addWallet(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 wallet new -w %2 -sign %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // sign

    if (!params[2].isEmpty())
        command += " -restore "+params[2];

    if(!params[3].isEmpty())
        command += " -password "+params[3];

    return requestToNode(command);
}

/// Create password for wallet
QString DapCommandList::createPassForWallet(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 wallet convert -w %2 -password %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // wallet name
                       .arg(params[1]); // password

    return requestToNode(command);
}

/// Displays the current fee
QString DapCommandList::getFee(const QString &net) {

    auto command = QString("%1 net -net %2 get fee").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

// Не проверено
/// Orders list
QString DapCommandList::getListOrders(const QString &net) {

    auto command = QString("%1 net_srv -net %2 order find").arg(CLI_PATH).arg(net);

    return requestToNode(command).remove("\r");
}

// Не проверено
/// Ledger information
QString DapCommandList::getListTokens(const QString &net) {

    auto command = QString("%1 ledger list coins -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Get list of wallets
QString DapCommandList::getListWallets() {

    auto command = QString("%1 wallet list").arg(CLI_PATH);

    return requestToNode(command);
}

/// Make transaction
QString DapCommandList::createTransaction(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 tx_create -net %2 -from_wallet %4 -to_addr %5 -token %6 -value %7 -fee %8 ")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // wallet name
                       .arg(params[2]) // address
                       .arg(params[3]) // token
                       .arg(params[4]) // value
                       .arg(params[5]); // commission

    return requestToNode(command);
}

/// Displays the current net status
QString DapCommandList::getNetworkState(const QString &net) {

    auto command = QString("%1 net -net %2 get status").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Display information of wallet
QString DapCommandList::getWalletInfo(const QString &net, const QString &wallet) {

    auto command = QString("%1 wallet info -w %2 -net %3").arg(CLI_PATH).arg(wallet).arg(net);

    return requestToNode(command);
}

/// Transaction history by wallet name
QString DapCommandList::getTXHistory(const QString &net, const QString &wallet) {

    auto command = QString("%1 tx_history -net %2 -w %3").arg(CLI_PATH).arg(net).arg(wallet);

    return requestToNode(command);
}

/// Get the exchange orders list within specified net name
QString DapCommandList::getXchangeOrdersList(const QString &net) {

    auto command = QString("%1 srv_xchange orders -net %2").arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// List of all token pairs
QString DapCommandList::getXchangeTokenPairsList(const QString &net) {

    auto command = QString("%1 srv_xchange token_pair -net %2 list all")
                  .arg(CLI_PATH).arg(net);

    return requestToNode(command);
}

/// Get average rate for token pair
QString DapCommandList::getXchangeAverage(const QVariant &args) {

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

    return requestToNode(command);
}

/// Print rate history for token pair
QString DapCommandList::getXchangeHistory(const QVariant &args) {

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

    return requestToNode(command);
}

// Возвращает пустую строку
/// List of exchange transactions
QString DapCommandList::getXchangeList(const QVariant &args) {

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

    return requestToNode(command);
}

// Не проверено
/// Proc mempool entrie with specified hash for selected chain network
QString DapCommandList::mempoolProcess(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 mempool_proc -net %2 -chain %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]); // chain

    return requestToNode(command);
}

/// Find and establish links and stay online
QString DapCommandList::networkGoTo(const QVariant &args) {

    QStringList params = args.toStringList();

    QString target = params[1] == "true" ? "online" : "offline";

    auto command = QString("%1 net -net %2 go %3")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(target);

    return requestToNode(command);
}

/// Find and establish links and stay online
QString DapCommandList::networkSingleSync(const QString &net) {

    auto command = QString("%1 net -net %2 go sync")
                       .arg(CLI_PATH)
                       .arg(net);

    return requestToNode(command);
}

/// Stop application and exit
void DapCommandList::restartNode() {

    auto command = QString("%1 exit").arg(CLI_PATH);

    requestToNode(command);
}

/// Delete chain files or global database
QString DapCommandList::removeChainsOrGdb(const QVariant &args) {

    QString flag = args.toStringList().first();

    QString command;
    QString result;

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

        result += "\n";

        command = QString("%1 remove -gdb").arg(CLI_PATH);
        result += requestToNode(command);
    }

    return result;
}

/// Send a response to the client
QString DapCommandList::runCmd(const QVariant &args) {
    qInfo() << "DapCommandList::runCmd";
    QStringList params = args.toStringList();

    QString modePath = params[2].toInt() > 0 ? CLI_PATH : TOOLS_PATH;

    QString command = QString("%1 %2").arg(modePath).arg(params[0]);

    QString result = requestToNodeHTTP(command);

    if(params[1] == "isConsole")
    {
        if(result.length() > 14000)
        {
            int deleteLen = result.length() - 14000;
            result.remove(0,deleteLen);
        }
    }

    return result;
}

/// Token declaration
QString DapCommandList::tokenDecl(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 token_decl -net %2 -token %3 -total_supply %4 -certs %5 -signs_total 1 -signs_emission 1 -decimals 18 -type CF20")
                       .arg(CLI_PATH)
                       .arg(params[1]) // net
                       .arg(params[2]) // name
                       .arg(params[0]) // supply
                       .arg(params[3]); // cert

    return requestToNode(command);
}

// Не проверено
/// Token emission
QString DapCommandList::tokenEmission(const QVariant &args) {

    QStringList params = args.toStringList();

    QString command = QString("%1 token_emit -net %2 -addr %3 -token %4 -certs %5 -emission_value %6")
                          .arg(CLI_PATH)
                          .arg(params[2]) // net
                          .arg(params[1]) // addr
                          .arg(params[3]) // name
                          .arg(params[4]) // cert
                          .arg(params[0]); // amount

    return requestToNode(command);
}

/// Return software version
QString DapCommandList::getVersion() {

    QString command = QString("%1 version").arg(CLI_PATH);

    return requestToNode(command);
}

/// Activate or deactivate wallet
QString DapCommandList::walletActivateOrDeactivate(const QVariant &args) {

    QStringList params = args.toStringList();

    bool activate = params[1] == "activate";
    QString target = activate == true ? "activate" : "deactivate";

    auto command = QString("%1 wallet %2 -w %3 -password %4")
                       .arg(CLI_PATH)
                       .arg(target) // "activate" or "deactivate"
                       .arg(params[0]) // name wallet
                       .arg(params[2]); // password

    if(activate) command += QString(" -ttl %1").arg(params[3]);

    return requestToNode(command);
}

// Не проверено
/// Create a new order and tx with specified amount of datoshi to exchange with specified rate (buy / sell)
QString DapCommandList::xchangeOrderCreate(const QVariant &args) {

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

    return requestToNode(command);
}

// Не проверено
/// Exchange tokens with specified order within specified net name. Specify how many datoshies to sell with rate specified by order
QString DapCommandList::xchangeOrderPurchase(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange purchase -order %2 -net %3 -wallet %4 -coins %5")
                       .arg(CLI_PATH)
                       .arg(params[0]) // order hash
                       .arg(params[1]) // net
                       .arg(params[2]) // wallet name
                       .arg(params[3]); // coins

    return requestToNode(command);
}

// Не проверено
/// Remove order with specified order hash in specified net name
QString DapCommandList::xchangeOrderRemove(const QVariant &args) {

    QStringList params = args.toStringList();

    auto command = QString("%1 srv_xchange price remove -net_sell %2 -token_sell %3 -net_buy %2 -token_buy %4")
                       .arg(CLI_PATH)
                       .arg(params[0]) // net
                       .arg(params[1]) // token sell
                       .arg(params[0]) // net
                       .arg(params[3]); // token buy

    return requestToNode(command);
}

/// List mempool (entries or transaction) for (selected chain network or wallet)
QString DapCommandList::getListMempool(const QString &net, const QString &wallet) {

    auto command = QString("%1 mempool_list -net %2 -w %3 -chain main ")
                       .arg(CLI_PATH)
                       .arg(net)
                       .arg(wallet);

    return requestToNode(command);
}


QString DapCommandList::requestToNodeHTTP(QString cmd) {
    qInfo() << "DapCommandList::requestToNodeHTTP";

    QStringList cmdList = cmd.split(" ");

    QString cmdMethod = cmdList[1];
    QString cmdID = "100"; // temp

    // create json data
    /// example: {"method":"ledger", "params":["ledger;tx;-all;-net;KelVPN"], "id":"10"}
    std::string jsonData;
    if(!cmdMethod.isEmpty()) {
        // method
        QJsonObject jsonObj;
        jsonObj["method"] = cmdMethod;

        // params
        QJsonArray jsonArr;
        QString jsonParams = cmdMethod;
        for(int i = 2 ; i < cmdList.size() ; i++ ) {
            jsonParams.append(";");
            jsonParams.append(cmdList[i]);
        }
        jsonArr.append(QJsonValue(jsonParams));
        jsonObj["params"] = jsonArr;

        // id
        jsonObj["id"] = cmdID;

        QJsonDocument jsonDoc(jsonObj);
        jsonData = jsonDoc.toJson().toStdString();
        qInfo() << "Command: " << QString::fromUtf8(jsonData.c_str()).simplified();
    } else {
        qWarning() << "Command not found: " << cmd;
        return "";
    }

    // http request
    std::string http_request = "POST http://localhost/connect HTTP/1.1\r\n"
                               "Host: localhost\r\n"
                               "Content-Type: application/json\r\n"
                               "Content-Length: " + std::to_string(jsonData.length()) + "\r\n"
                               "\r\n" + jsonData;

    // create unix-socket
    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd == -1) {
        qWarning() << "Can't create unix-socket file: " << strerror(errno);
        return "";
    }

    // connect to unix-socket
    sockaddr_un server_addr;
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path));

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        qWarning() << "Connecting error: " << strerror(errno);
        close(sockfd);
        return "";
    }

    // send post request to node
    if (send(sockfd, http_request.c_str() , http_request.length(), 0) == -1) {
        qInfo() << "Can't send data: " << strerror(errno);
        close(sockfd);
        return "";
    }

    // receive answer from node
    QString answer;
    char buffer[1024];
    int bytes_received;
    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        answer += QString::fromUtf8(buffer, bytes_received);
    }

    if (bytes_received == -1) {
        qInfo() << "Can't receive data: " << strerror(errno);
        close(sockfd);
        return "";
    }

    // close socket
    close(sockfd);

    // get http body
    int bodyIndex = answer.indexOf("\r\n\r\n");
    if (bodyIndex != -1) {
        answer.remove(0, bodyIndex + 4);
    } else {
        qWarning() << "Can't parsing body of HTTP answer, because \r\n\r\n not found";
        return  "";
    }

    // parse json answer
    QJsonDocument jsonDoc = QJsonDocument::fromJson(answer.toUtf8());
    if (!jsonDoc.isObject()) {
        qWarning() << "Can't parsing answer, because it's not a JSON object";
        return "";
    }
    QJsonObject jsonObj = jsonDoc.object();

    //int typeValue = jsonObj["type"].toInt();
    //int idValue = jsonObj["id"].toInt();
    QString resultValue = jsonObj["result"].toString();

    qInfo() << "Result: " << resultValue.simplified();

    return resultValue;
}

QString DapCommandList::requestToNode(QString cmd) {

    // json-rpc mode
    if(HTTP_MODE) return requestToNodeHTTP(cmd);

    // cli or tool mode
    QProcess process;
    process.start(cmd);
    qInfo() << "command:" << cmd;

    if(process.waitForFinished(10000)) {
        auto result = QString::fromLatin1(process.readAll());
        qInfo() << "result:" << result.simplified();

        return result;
    } else {
        qWarning() << QString("Timeout request: %1").arg(cmd);

        return QString();
    }
}
