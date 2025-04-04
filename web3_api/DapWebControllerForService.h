#pragma once

#include "DapWebControll.h"
#include "handlers/DapAbstractCommand.h"

/*
GetWallets: (walletPath)
GetNetworks: (no param)
GetVersions: (no param)
GetMempoolList: (net, addr, chain)
GetTransactions: (net, addr)
GetDataWallet: (walletName,  walletPath)
GetFee: (net)
GetNetId:(net)
GetListKeys:(net)
NodeDump:(net)
NodeList:(net)
GetNodeNetState:(net)
CondTxCreate: (net, tokenName, walletName, certName, value, unit, srv_uid)
SendTransaction: (net, walletName, addr, tokenName, value)
GetLedgerTxHash: (net, hashTx)
CreateCertificate: ( "2", certName, certType, categoryCert)
CreateOrder: (net, direction, srv_uid, value, unit, tokenName, units, addr, certName, region, continent, ext, expires, hashTx)
GetMempoolTxHash:(net, hashTx)
GetOrdersList: (net, direction, srv_uid, unit, tokenName, price_min, price_max)
GetCertificates: ("9" , categoryCert)
StakeLockHold: (net, walletName, timeStaking, tokenName, value, reinvest)
GetNodeIP: (net, addr, jsonArray)
GetNodeStatus: ()
StakeLockTake: (net, walletName, hashTx)
NodeAdd: (net, addr, ip, port)
GetServiceLimits: (net, srv_uid, pr_hash, cl_hash)
VotingCreate: (net, walletName, question, voteOptions, expire, maxVotesCount, delegatedKeyRequired, voteChangingAllowed)
VotingVote: (net, walletName, hashTx, optionIdx, certName)
VotingList: (net)
VotingDump: (net, hashTx)
RemoveItemQueue: (net, walletName, idQueue, addParam, type)
GetQueueHash: (net, walletName, idQueue)
DexOrderPurchase: (hashTx, net, walletName, value)
GetDexOrderList: (net)
GetDexPairs: (net)
GetDexPairRate: (net, tokenFrom, tokenTo)
CreateOrderValidator: (net, valueMin, valueMax, tax, certName)
CreateOrderStaker: (net, walletName, value, tax)

 */


class DapWebControllerForService : public DapWebControll
{
    Q_OBJECT

public:
    using strCalback = std::function<QString()>;

    explicit DapWebControllerForService(QObject *parent = nullptr);
    void setCommandList(QMap<QString, DapAbstractCommand *> *commanList);
    void setPathWallets(const QStringList& list);

    void setUrlCallback(strCalback handler) { m_urlCallback = handler;}
    void setNodeModeCallback(strCalback handler) { m_nodeModeCallback = handler;}
protected slots:
    void clientRequest(QString req, int clientIndex) override;

private slots:
    void respondFromService(const QVariant& result);

private:
    void sendSignalToService(const QString &commandName, const QVariant& args);

    bool isValidValue(const QString& value, const int idUser);
    
    QVariantMap getParameterMap(const QUrlQuery& query);

    QString getUrlNode();
    QString getNodeMode();

private:
    QMap<QString, DapAbstractCommand*>* m_servicePool = nullptr;

    strCalback m_urlCallback = nullptr;
    strCalback m_nodeModeCallback = nullptr;

    QVector<QString> m_commandListWithoutId = {"GetVersions"};

    QMap<QString, QString> m_serviceSignals = {{"GetNetworks", "DapGetListNetworksCommand"}
                                               , {"GetWallets", "DapGetListWalletsCommand"}
                                               , {"GetVersions", "DapVersionController"}
                                               , {"GetDataWallet", "DapGetWalletInfoCommand"}
                                               , {"GetTransactions", "DapTransactionListCommand"}
                                               , {"GetMempoolList", "DapMempoolListCommand"}
                                               , {"GetFee", "DapGetFeeCommand"}
                                               , {"GetNetId", "DapNetIdCommand"}
                                               , {"CondTxCreate", "DapTxCond"}//"DapTXCondCreateCommand"}
                                               , {"SendTransaction", "DapCreateTransactionCommand"}
                                               , {"GetLedgerTxHash", "DapLedgerTxHashCommand"}
                                               , {"CreateCertificate", "DapCertificateManagerCommands"}
                                               , {"CreateOrder", "DapCreateVPNOrder"}
                                               , {"GetMempoolTxHash", "MempoolCheckCommand"}
                                               , {"GetOrdersList", "DapGetListOrdersCommand"}
                                               , {"GetCertificates", "DapCertificateManagerCommands"}
                                               , {"StakeLockHold", "DapTxStakeLock"}//"DapStakeLockHoldCommand"}
                                               , {"GetListKeys", "DapGetListKeysCommand"}
                                               , {"NodeDump", "DapNodeDumpCommand"}
                                               , {"NodeList", "DapNodeListCommand"}
                                               , {"GetNodeIP", "DapGetNodeIPCommand"}
                                               , {"StakeLockTake", "DapTxStakeTake"}// "DapStakeLockTakeCommand"}
                                               , {"TxCreateJson", "DapCreateJsonTransactionCommand"}
                                               , {"GetNodeNetState", "DapGetNetworksStateCommand"}
                                               , {"NodeAdd", "DapAddNodeCommand"}
                                               , {"GetServiceLimits", "DapGetServiceLimitsCommand"}
                                               , {"VotingCreate", "DapTxVoting"} //"DapVoitingCreateCommand"}
                                               , {"VotingVote", "DapVoitingVoteCommand"}
                                               , {"VotingList", "DapVoitingListCommand"}
                                               , {"VotingDump", "DapVoitingDumpCommand"}
                                               , {"RemoveItemQueue", "DapRemoveTransactionsQueueCommand"}
                                               , {"GetQueueHash", "DapTransactionsInfoQueueCommand"}
                                               , {"DexOrderPurchase", "DapXchangeOrderPurchase"}
                                               , {"GetDexOrderList", "DapGetXchangeOrdersList"}
                                               , {"GetDexPairs", "DapGetXchangeTokenPair"}
                                               , {"GetDexPairRate", "DapGetXchangeTokenPriceAverage"}
                                               , {"CreateOrderStaker", "DapOrderCreateStakerCommand"}
                                               , {"CreateOrderValidator", "DapCreateOrderValidatorCommand"}
                                               };

    QSet<QString> m_listCommand = {"DapGetListNetworksCommand"
                                    , "DapGetListWalletsCommand"
                                    , "DapVersionController"
                                    , "DapGetWalletInfoCommand"
                                    , "DapTransactionListCommand"
                                    , "DapMempoolListCommand"
                                    , "DapTXCondCreateCommand"
                                    , "DapLedgerTxHashCommand"
                                    , "DapCertificateManagerCommands"
                                    , "DapGetFeeCommand"
                                    , "DapNetIdCommand"
                                    , "DapCreateTransactionCommand"
                                    , "DapCreateVPNOrder"
                                    , "MempoolCheckCommand"
                                    , "DapGetListOrdersCommand"
                                    , "DapStakeLockHoldCommand"
                                    , "DapGetListKeysCommand"
                                    , "DapNodeDumpCommand"
                                    , "DapNodeListCommand"
                                    , "DapGetNodeIPCommand"
                                    , "DapStakeLockTakeCommand"
                                    , "DapCreateJsonTransactionCommand"
                                    , "DapGetNetworksStateCommand"
                                    , "DapAddNodeCommand"
                                    , "DapGetServiceLimitsCommand"
                                    , "DapVoitingCreateCommand"
                                    , "DapVoitingVoteCommand"
                                    , "DapVoitingListCommand"
                                    , "DapVoitingDumpCommand"
                                    , "DapRemoveTransactionsQueueCommand"
                                    , "DapTransactionsInfoQueueCommand"
                                    , "DapXchangeOrderPurchase"
                                    , "DapGetXchangeOrdersList"
                                    , "DapGetXchangeTokenPair"
                                    , "DapGetXchangeTokenPriceAverage"
                                    , "DapOrderCreateStakerCommand"
                                    , "DapCreateOrderValidatorCommand"
                                    , "DapTxCond"
                                    , "DapTxStakeLock"
                                    , "DapTxStakeTake"
                                    , "DapTxVoting"
                                    };

    QStringList m_pathWalets;

    const QString RESULT_KEY = "result";

    const QString ERROR_KEY = "error";
};
