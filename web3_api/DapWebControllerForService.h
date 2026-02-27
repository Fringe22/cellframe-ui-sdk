#pragma once

#include "DapWebControll.h"
#include "DataManager/DapDataManager.h"
#include "DataManager/WalletInfo.h"
#include "handlers/DapAbstractCommand.h"

/*
GetWallets: ()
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
CondTxCreate: (net, tokenName, walletName, certName, pKeyHash, value, unit, srv_uid)
SendTransaction: (net, walletName, addr, tokenName, value)
GetLedgerTxHash: (net, hashTx)
CreateCertificate: (certName, certType, categoryCert)
CreateOrder: (net, direction, srv_uid, value, unit, tokenName, units, addr, certName, region, continent, ext, expires, hashTx)
GetMempoolTxHash:(net, hashTx)
GetOrdersList: (net, direction, srv_uid, unit, tokenName, price_min, price_max)
GetCertificates: (categoryCert)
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
SrvStakeDelegate: (net, walletName, certName, value, nodeAddr)
SrvStakeInvalidate: (net, walletName, hashTx)
TxSharedHold(net, walletName, tokenName, value, pKeyHashes, signMinimum, tag, fee)
TxSharedTake(net, walletName, hashTx, tokenName, addr, value, fee)
TxSharedRefill(net, walletName, hashTx, tokenName, value, fee, tsdArray)
TxSharedSign(net, walletName, hashTx, certName)
CondTxRefill: (net, walletName, value, hashTx, fee)
CondTxRemove: (net, walletName, hashTx, srv_uid, fee)
CondTxInfo: (net, hashTx, hashFormat)
CondTxList: (net, walletName, addr, pKeyHash, status, hashFormat) status {all|spent|unspent}
GetVpnServerList: (net)
 */


class DapWebControllerForService : public DapWebControll
{
    Q_OBJECT

public:
    using StrCallback = std::function<QString()>;
    using AddVariantMapCallback = std::function<void(QVariantMap& params)>;
    using DataManagerCallback = std::function<DapDataManager*()>;
    using CommandsFilterCallback = std::function<QSet<Commands>()>;
    using CreateCertificateCallback = std::function<void(const QString&, QVariantMap&, QStringList&)>;
    using CertificateDirectoriesCallback = std::function<QStringList()>;

    explicit DapWebControllerForService(QObject *parent = nullptr);

    void setCommandFilterCallback(CommandsFilterCallback handler) { m_commandsFilterCallback = handler;}

    void setUrlCallback(StrCallback handler) { m_urlCallback = handler;}
    void setNodeModeCallback(StrCallback handler) { m_nodeModeCallback = handler;}
    void setDataPathCallback(StrCallback handler) { m_dataPathForTransaction = handler;}
    void setDataManagerCallback(DataManagerCallback handler) { m_datamanagerCallback = handler;}
    void setAddTransactionParamsCallBack(AddVariantMapCallback handler) {m_addTransactionParamsCallback = handler;}
    void setCreateCertificateCallback(CreateCertificateCallback handler) { m_createCertificateCallback = handler;}
    void setCertificateDirectoriesCallback(CertificateDirectoriesCallback handler) { m_certificateDirectoriesCallback = handler;}

signals:
    void transactionsSuccessSignal(bool isSuccess);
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
    QMap<QString, CommonWallet::WalletInfo> getWalletInfo() const;
    const CommonWallet::FeeInfo getFeeInfo(const QString& network);
    DapDataManager* getDataManager() const;
    QVariantMap dispatchFromJson(const QUrlQuery& query, QString &method, QString &error);
    QSet<Commands> getCommandFilter();
    void createCertificate(const QString& storage, QVariantMap& params, QStringList& commands) const;
    QStringList getCertificateDirectories() const;

private:
    DataManagerCallback m_datamanagerCallback = nullptr;
    StrCallback m_urlCallback = nullptr;
    StrCallback m_nodeModeCallback = nullptr;
    StrCallback m_dataPathForTransaction = nullptr;
    AddVariantMapCallback m_addTransactionParamsCallback = nullptr;
    CommandsFilterCallback m_commandsFilterCallback = nullptr;
    CreateCertificateCallback m_createCertificateCallback = nullptr;
    CertificateDirectoriesCallback m_certificateDirectoriesCallback = nullptr;

    QSet<Commands> m_commandFilter = {};

    QVector<QString> m_commandListWithoutId = {"GetVersions"};
                                               //compose    command
    const QMap<QString, QString> COMPOSE_TX_TYPE = {{"direct", "TxCreateJson"}
                                                   ,{"tx_create", "SendTransaction"}};

    ///                                         command                 type_command        variant instruction
    const QMap<QString, QPair<QString, QStringList>>
                            m_serviceSignals = {{"GetNetworks",         {DATA_MANAGERS,     {"DapGetListNetworkManager"}}}
                                               , {"GetWallets",         {DATA_MANAGERS,     {"DapGetListWalletManager"}}}
                                               , {"GetVersions",        {"",                {"DapGetNodeVersionCommand"}}}
                                               , {"GetDataWallet",      {DATA_MANAGERS,      {"DapGetWalletInfoManagerCommand"}}}
                                               , {"GetTransactions",    {"",                {"DapTransactionListCommand"}}}
                                               , {"GetMempoolList",     {"",                {"DapMempoolListCommand"}}}
                                               , {"GetFee",             {"",                {"DapGetFeeCommand"}}}
                                               , {"GetNetId",           {"",                {"DapNetIdCommand"}}}
                                               , {"CondTxCreate",       {TRANSACTION_KEY,   {"DapTxCond"}}}
                                               , {"SendTransaction",    {TRANSACTION_KEY,   {"DapTxCreate"}}}
                                               , {"GetLedgerTxHash",    {"",                {"DapLedgerTxHashCommand"}}}
                                               , {"CreateCertificate",  {CERTIFICATE_KEY,   {"CreateCertificateCommand", "CreateCertificateDirectCommand"}}}
                                               , {"CreateOrder",        {"",                {"DapCreateVPNOrder"}}}
                                               , {"GetMempoolTxHash",   {"",                {"MempoolCheckCommand"}}}
                                               , {"GetOrdersList",      {"",                {"DapGetListOrdersCommand"}}}
                                               , {"GetCertificates",    {CERTIFICATE_KEY,   {"GetCertificateListCommand"}}}
                                               , {"StakeLockHold",      {TRANSACTION_KEY,   {"DapTxStakeLock"}}}
                                               , {"GetListKeys",        {"",                {"DapGetListKeysCommand"}}}
                                               , {"NodeDump",           {"",                {"DapNodeDumpCommand"}}}
                                               , {"NodeList",           {"",                {"DapNodeListCommand"}}}
                                               , {"GetNodeIP",          {"",                {"DapGetNodeIPCommand"}}}
                                               , {"StakeLockTake",      {TRANSACTION_KEY,   {"DapTxStakeTake"}}}
                                               , {"TxCreateJson",       {TRANSACTION_KEY,   {"DapTxJson"}}}
                                               , {"GetNodeNetState",    {"",                {"DapGetNetworksStateCommand"}}}
                                               , {"NodeAdd",            {"",                {"DapAddNodeCommand"}}}
                                               , {"GetServiceLimits",   {"",                {"DapGetServiceLimitsCommand"}}}
                                               , {"VotingCreate",       {TRANSACTION_KEY,   {"DapTxVoting"}}}
                                               , {"VotingVote",         {TRANSACTION_KEY,   {"DapTxVote"}}}
                                               , {"VotingList",         {"",                {"DapVoitingListCommand"}}}
                                               , {"VotingDump",         {"",                {"DapVoitingDumpCommand"}}}
                                               , {"RemoveItemQueue",    {"",                {"DapRemoveTransactionsQueueCommand"}}}
                                               , {"GetQueueHash",       {"",                {"DapTransactionsInfoQueueCommand"}}}
                                               , {"DexOrderPurchase",   {TRANSACTION_KEY,   {"DapTxDexPurchase"}}}
                                               , {"GetDexOrderList",    {"",                {"DapGetXchangeOrdersList"}}}
                                               , {"GetDexPairs",        {"",                {"DapGetXchangeTokenPair"}}}
                                               , {"GetDexPairRate",     {"",                {"DapGetXchangeTokenPriceAverage"}}}
                                               , {"CreateOrderStaker",  {TRANSACTION_KEY,   {"DapTxOrderStaker"}}}
                                               , {"CreateOrderValidator", {"",              {"DapCreateOrderValidatorCommand"}}}
                                               , {"GetWalletOutputs",   {WALLET_CHECK_KEY,  {"DapGetWalletOutputsCommand"}}}
                                               , {"SrvStakeDelegate",   {TRANSACTION_KEY,   {"DapTxStakeDelegate"}}}
                                               , {"SrvStakeInvalidate", {TRANSACTION_KEY,   {"DapTxStakeInvalidate"}}}
                                               , {"TxSharedHold",       {TRANSACTION_KEY,   {"DapTxSharedHold"}}}
                                               , {"TxSharedTake",       {TRANSACTION_KEY,   {"DapTxSharedTake"}}}
                                               , {"TxSharedRefill",     {TRANSACTION_KEY,   {"DapTxSharedRefill"}}}
                                               , {"TxSharedSign",       {TRANSACTION_KEY,   {"DapTxSharedSign"}}}
                                               , {"CondTxRefill",       {TRANSACTION_KEY,   {"DapTxCondRefill"}}}
                                               , {"CondTxRemove",       {TRANSACTION_KEY,   {"DapTxCondRemove"}}}
                                               , {"CondTxInfo",         {"",                {"DapTxCondInfoCommand"}}}
                                               , {"CondTxList",         {"",                {"DapTxCondListCommand"}}}
                                               , {"GetVpnServerList",   {"",                {"DapGetVpnServerListCommand"}}}
                                               };


    const QString RESULT_KEY = "result";

    const QString ERROR_KEY = "error";
    static const QString TRANSACTION_KEY;
    static const QString CERTIFICATE_KEY;
    static const QString WALLET_CHECK_KEY;
    static const QString DATA_MANAGERS;
};
