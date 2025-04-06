#ifndef DAPCOMMANDLIST_H
#define DAPCOMMANDLIST_H
#include <QString>
#include <QDebug>
#include <QProcess>
#include <QObject>
#include <QMap>
#include <QJsonValue>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDateTime>
#include <QPair>

#include <QIODevice>
#include <QLocalSocket>
#include <QTcpSocket>
#include "CommandKeys.h"
#include <filesystem>

namespace DapWalletSpace
{
    struct BalanceType
    {
        QString coins = "";
        QString datoshi = "";
        QString token = "";
        QString description = "";
    };

    struct WalletInfoType
    {
        QString walletName = "";
        QString address = "";
        QString networkName = "";
        QList<BalanceType> tokenList;
    };
}

namespace NetworkSpace
{
    struct NetworkStatus
    {
        QString network = "";
        QString currentAddress = "";
        QString activeLinks = "";
        QString totalLinks = "";
        QString currantState = "";
        QString targetState = "";
        QString syncPercent = "";
    };

    struct ValidatorItem
    {
        QString coin = "0.0";
        QString datoshi = "0";
    };

    struct FeeInfoStruct
    {
        QString netCoins = "0.0";
        QString netDatoshi = "0";
        QString netTicker = "";
        QString netAddr = "";
        QString valTicker = "";
        QMap<QString, ValidatorItem> validatorFeeList;
    };
}
Q_DECLARE_METATYPE(NetworkSpace::FeeInfoStruct);
namespace LedgerSpace
{
    struct StatusToken
    {
        QString hash = "";
        QString signType = "";
        QString bytes = "";
        QMap<QString, QString*> respontStruct = {{"hash", &hash}
                                                ,{"pkey_type", &signType}
                                                ,{"bytes", &bytes}};
    };

    struct TokensData{

        QString tokenName = "";
        QString type = "";
        QString flags = "";
        QString supplyCurrent = "";
        QString supplyTotal = "";
        QString decimals = "";
        QString tickerTokenFrom = "";
        QString emissionRate = "";
        QString totalEmission = "";
        QString authValid = "";
        QString authTotal = "";
        QString descriprion = "";
        QList<StatusToken> statusList;

        QMap<QString, QString*> respontStruct = {{"Token name", &tokenName}
                                                ,{"type", &type}
                                                ,{"flags", &flags}
                                                ,{"Supply current", &supplyCurrent}
                                                ,{"Supply total", &supplyTotal}
                                                ,{"Decimals", &decimals}
                                                ,{"ticker_token_from", &tickerTokenFrom}
                                                ,{"emission_rate", &emissionRate}
                                                ,{"Total emissions", &totalEmission}
                                                ,{"description", &descriprion}
                                                ,{"Auth signs total", &authTotal}
                                                ,{"Auth signs valid", &authValid}};
    };
}

namespace Dap {
    template<typename T>
    void getValue(T& data, const QString& str)
    {
        auto tmpList = str.split(":");
        if(tmpList.size() != 2)
        {
            return;
        }

        QString head = tmpList[0].trimmed();
        if(!data.respontStruct.contains(head))
        {
            return;
        }
        *(data.respontStruct[head]) = tmpList[1].trimmed();
    }

    enum RequestType
    {
        CLI = 0,
        JSON
    };

    struct JsonCommandsRespond
    {
        QJsonValue result;
        QJsonValue error;
    };

    const QString RESULT_TEXT_JSON = "result";
    const QString ERROR_TEXT_JSON = "errors";
}

class DapCommandList:public QObject
{
public:
    DapCommandList(QObject *parent=nullptr);

    QVariant getListNetworksRequest(const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QStringList getListNetworks(const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant addWallet(const QVariant &args);
    QVariant createPassForWallet(const QString &walletName, const QString &pass);
    QVariant getFeeComand(const QString &net, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    NetworkSpace::FeeInfoStruct getFee(const QString &net, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant getListOrders(const QVariant &args, QString &error);
    QVariant getListTokensCommand(const QString &net, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QMap<QString, LedgerSpace::TokensData> getListTokens(const QString &net, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant getLedgerTxHashCommand(const QString &net, const QString &hash, QString &error, const QString &nodeMode);
    QVariant getRequestListWallets(const QString &url);
    QMap<QString,QString> getListWallets(const QString &url);
    QVariant getNetworkStateCommand(const QString &net, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant getNetworkIdCommand(const QString &net);
    NetworkSpace::NetworkStatus getNetworkState(const QString &net, QString &error, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant getWalletInfoCommand(const QString &net, const QString &walletName, const QString &walletAddr, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    DapWalletSpace::WalletInfoType getWalletInfo(const QString &net, const QString &walletName, const QString &walletAddr, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant getTXHistory(const QString &net, const QString &walletAddr, const QString &nodeMode);
    QVariant createTransaction(const QVariant &args);
    QVariant createJsonTransaction(const QVariant &args);
    QVariant getXchangeOrdersList(const QString &net, const QString &nodeMode);
    QVariant getXchangeTokenPairsList(const QString &net, const QString &nodeMode);
    QVariant getXchangeAverageCommand(const QVariant &args);
    QPair<qint64, QString> getXchangeAverage(const QVariant &args);
    QVariant getXchangeHistory(const QVariant &args);
    QVariant getXchangeList(const QVariant &args);
    QVariant mempoolProcess(const QVariant &args);
    QVariant networkGoTo(const QVariant &args);
    QVariant networkSingleSync(const QString &net);
    QVariant removeChainsOrGdb(const QVariant &args);
    QVariant runCmd(const QVariant &args);
    QVariant tokenDecl(const QVariant &args);
    QVariant tokenEmission(const QVariant &args);
    QString getVersion(const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant nodeDumpCommand(const QString &net);
    QVariant nodeListCommand(const QString &net);
    QVariant walletActivateOrDeactivate(const QVariant &args);
    QVariant xchangeOrderCreate(const QVariant &args);
    QVariant txCondCreate(const QVariant &args);
    QVariant stakeLockHold(const QVariant &args);
    QVariant stakeLockTake(const QVariant &args);
    QVariant historyInfoByHash(const QVariant &args);
    QVariant xchangeOrderPurchase(const QVariant &args);
    QVariant xchangeOrderRemove(const QVariant &args);
    QVariant getListMempool(const QString &net, const QString &addr, const QString &chain, const QString &nodeMode);
    QVariant getMempoolHashInfo(const QVariant &args);
    QVariant createVPNOrder(const QVariant &args);
    QVariant createStakeOrder(const QVariant &args);
    QVariant createOrderStaker(const QVariant &args);
    QVariant createOrderValidator(const QVariant &args);
    QVariant getListKeysCommand(const QString &net, const QString &nodeMode);
    QVariant getListChains();
    QVariant addNodeCommand(const QVariant &args);
    QVariant delNode(const QVariant &args);
    QVariant getServiceLimits(const QVariant &args);
    QVariant srvStakeDelegate(const QVariant &args);
    QVariant srvStakeInvalidate(const QVariant &args);
    QVariant votingCreate(const QVariant &args);
    QVariant votingVote(const QVariant &args);
    QVariant votingList(const QVariant &args);
    QVariant votingDump(const QVariant &args);

    const std::string getWalletPath(const QString &nodeMode);

    Dap::JsonCommandsRespond getJsonResult(const QVariant& resultVar, const QString &command);

    QString getError(const QJsonValue &json);

    void restartNode();   
    bool testJsonBlock(bool expression, const QString& message, const QString& commentForLog);

    static bool getParamForPairList(const QStringList &list, const QString &paramName, QString& param);
    static QString getNodeMode(const QVariant &params);
private:
    QVariant requestToNodeJSON(QString cmd, const QString &nodeMode);
    QVariant requestToNodeCLI(QString cmd, const QString &nodeMode);
    QVariant requestToNode(const QString &, Dap::RequestType type, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
};

#endif // DAPCOMMANDLIST_H
