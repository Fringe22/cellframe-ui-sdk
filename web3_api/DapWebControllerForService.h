#pragma once

#include "DapWebControll.h"
#include "DataManager/WalletInfo.h"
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
RemoveItemQueue: (walletAddr, idQueue, addParam, type)
GetQueueHash: (walletAddr, idQueue)
DexOrderPurchase: (hashTx, net, walletName, value)
GetDexOrderList: (net)
GetDexPairs: (net)
GetDexPairRate: (net, tokenFrom, tokenTo)
CreateOrderValidator: (net, valueMin, valueMax, tax, certName)
CreateOrderStaker: (net, walletName, value, tax)
GetWalletOutputs: (net, walletName, value, tokenName)
SrvStakeDelegate: (net, walletName, certName, value)
SrvStakeInvalidate: (net, walletName, hashTx)
 */


class DapWebControllerForService : public DapWebControll
{
    Q_OBJECT

public:
    using strCallback = std::function<QString()>;
    using walletInfoCallBack = std::function<const QMap<QString, CommonWallet::WalletInfo>&()>;
    using feeInfoCallback = std::function<const CommonWallet::FeeInfo&(const QString& network)>;
    using addVariantMapCallback = std::function<void(QVariantMap& params)>;

    explicit DapWebControllerForService(QObject *parent = nullptr);
    void setCommandList(QMap<QString, DapAbstractCommand *> *commanList);

    void setUrlCallback(strCallback handler) { m_urlCallback = handler;}
    void setNodeModeCallback(strCallback handler) { m_nodeModeCallback = handler;}
    void setDataPathCallback(strCallback handler) { m_dataPathForTransaction = handler;}
    void setWalletInfoCallback(walletInfoCallBack handler) { m_walletInfoCallback = handler; }
    void setFeeInfoCallback(feeInfoCallback handler) {m_feeInfoCallback = handler;}
    void setAddTransactionParamsCallBack(addVariantMapCallback handler) {m_addTransactionParamsCallback = handler;}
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
    const QMap<QString, CommonWallet::WalletInfo>& getWalletInfo() const;
    const CommonWallet::FeeInfo getFeeInfo(const QString& network);

    QVariantMap dispatchFromJson(const QUrlQuery& query, QString &method, QString &error);
private:
    QMap<QString, DapAbstractCommand*>* m_servicePool = nullptr;

    strCallback m_urlCallback = nullptr;
    strCallback m_nodeModeCallback = nullptr;
    strCallback m_dataPathForTransaction = nullptr;
    addVariantMapCallback m_addTransactionParamsCallback = nullptr;
    walletInfoCallBack m_walletInfoCallback = nullptr;
    feeInfoCallback m_feeInfoCallback = nullptr;

    QVector<QString> m_commandListWithoutId = {"GetVersions"};
                                               //compose    command
    const QMap<QString, QString> COMPOSE_TX_TYPE = {{"direct", "TxCreateJson"}
                                                   ,{"tx_create", "SendTransaction"}};

    ///                                         command                 type_command        variant instruction
    QMap<QString, QPair<QString, QStringList>>
                            m_serviceSignals = {{"GetNetworks",         {"",                {"DapGetListNetworkManager"}}}
                                               , {"GetWallets",         {"",                {"DapGetListWalletManager"}}}
                                               , {"GetVersions",        {"",                {"DapVersionController"}}}
                                               , {"GetDataWallet",      {WALLET_CHECK_KEY,  {"DapGetWalletInfoCommand"}}}
                                               , {"GetTransactions",    {"",                {"DapTransactionListCommand"}}}
                                               , {"GetMempoolList",     {"",                {"DapMempoolListCommand"}}}
                                               , {"GetFee",             {"",                {"DapGetFeeCommand"}}}
                                               , {"GetNetId",           {"",                {"DapNetIdCommand"}}}
                                               , {"CondTxCreate",       {TRANSACTION_KEY,   {"DapTXCondCreateCommand", "DapTxCond"}}}
                                               , {"SendTransaction",    {TRANSACTION_KEY,   {"DapCreateTransactionCommand", "DapTxCreate"}}}
                                               , {"GetLedgerTxHash",    {"",                {"DapLedgerTxHashCommand"}}}
                                               , {"CreateCertificate",  {"",                {"DapCertificateManagerCommands"}}}
                                               , {"CreateOrder",        {"",                {"DapCreateVPNOrder"}}}
                                               , {"GetMempoolTxHash",   {"",                {"MempoolCheckCommand"}}}
                                               , {"GetOrdersList",      {"",                {"DapGetListOrdersCommand"}}}
                                               , {"GetCertificates",    {"",                {"DapCertificateManagerCommands"}}}
                                               , {"StakeLockHold",      {TRANSACTION_KEY,   {"DapStakeLockHoldCommand", "DapTxStakeLock"}}}
                                               , {"GetListKeys",        {"",                {"DapGetListKeysCommand"}}}
                                               , {"NodeDump",           {"",                {"DapNodeDumpCommand"}}}
                                               , {"NodeList",           {"",                {"DapNodeListCommand"}}}
                                               , {"GetNodeIP",          {"",                {"DapGetNodeIPCommand"}}}
                                               , {"StakeLockTake",      {TRANSACTION_KEY,   {"DapStakeLockTakeCommand", "DapTxStakeTake"}}}
                                               , {"TxCreateJson",       {TRANSACTION_KEY,   {"DapCreateJsonTransactionCommand", "DapTxJson"}}}
                                               , {"GetNodeNetState",    {"",                {"DapGetNetworksStateCommand"}}}
                                               , {"NodeAdd",            {"",                {"DapAddNodeCommand"}}}
                                               , {"GetServiceLimits",   {"",                {"DapGetServiceLimitsCommand"}}}
                                               , {"VotingCreate",       {TRANSACTION_KEY,   {"DapVoitingCreateCommand", "DapTxVoting"}}}
                                               , {"VotingVote",         {TRANSACTION_KEY,   {"DapVoitingVoteCommand", "DapTxVote"}}}
                                               , {"VotingList",         {"",                {"DapVoitingListCommand"}}}
                                               , {"VotingDump",         {"",                {"DapVoitingDumpCommand"}}}
                                               , {"RemoveItemQueue",    {"",                {"DapRemoveTransactionsQueueCommand"}}}
                                               , {"GetQueueHash",       {"",                {"DapTransactionsInfoQueueCommand"}}}
                                               , {"DexOrderPurchase",   {TRANSACTION_KEY,   {"DapXchangeOrderPurchase", "DapTxDexPurchase"}}}
                                               , {"GetDexOrderList",    {"",                {"DapGetXchangeOrdersList"}}}
                                               , {"GetDexPairs",        {"",                {"DapGetXchangeTokenPair"}}}
                                               , {"GetDexPairRate",     {"",                {"DapGetXchangeTokenPriceAverage"}}}
                                               , {"CreateOrderStaker",  {TRANSACTION_KEY,   {"DapOrderCreateStakerCommand", "DapTxOrderStaker"}}}
                                               , {"CreateOrderValidator", {"",              {"DapCreateOrderValidatorCommand"}}}
                                               , {"GetWalletOutputs",   {WALLET_CHECK_KEY,  {"DapGetWalletOutputsCommand"}}}
                                               , {"SrvStakeDelegate",   {TRANSACTION_KEY,   {"DapSrvStakeDelegateCommand", "DapTxStakeDelegate"}}}
                                               , {"SrvStakeInvalidate", {TRANSACTION_KEY,   {"DapSrvStakeInvalidate", "DapTxStakeInvalidate"}}}
                                               };

    QSet<QString> m_listCommand = {"DapGetListNetworkManager"
                                    , "DapTxCreate"
                                    , "DapTxJson"
                                    , "DapTxVote"
                                    , "DapTxDexPurchase"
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
                                    , "DapTxOrderStaker"
                                    , "DapCreateOrderValidatorCommand"
                                    , "DapTxCond"
                                    , "DapTxStakeLock"
                                    , "DapTxStakeTake"
                                    , "DapTxVoting"
                                    , "DapGetListWalletManager"
                                    , "DapGetWalletOutputsCommand"
                                    , "DapSrvStakeDelegateCommand"
                                    , "DapTxStakeDelegate"
                                    , "DapSrvStakeInvalidate"
                                    , "DapTxStakeInvalidate"
                                    };

    const QString RESULT_KEY = "result";

    const QString ERROR_KEY = "error";
    static const QString TRANSACTION_KEY;
    static const QString WALLET_CHECK_KEY;
};
