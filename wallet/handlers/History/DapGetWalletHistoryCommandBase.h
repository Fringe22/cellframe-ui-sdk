#ifndef DAPGETWALLETHISTORYCOMMANDBASE_H
#define DAPGETWALLETHISTORYCOMMANDBASE_H

#include <QObject>
#include <QProcess>
#include <QRegularExpression>
#include <QDate>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QStringList>
#include <QList>

#include "DapAbstractCommand.h"

#include "dap_chain_common.h"
#include "CommandType.h"

class DapGetWalletHistoryCommandBase : public DapAbstractCommand
{
public:
    using ItemInfo = QMap<QString,QString>;

    struct NetCommissionInfo
    {
        QString address = "";
        QString value = "";
        QString tokenName = "";
    };

    DapGetWalletHistoryCommandBase(const std::string& name);

    QString getHistory(const QString& net, const QString& walletName, QString &walletAddr,
                       const NetCommissionInfo &netInfo,
                       QSet<QString> &hashSet,
                       QJsonArray &txHistory, const QVariantMap& params = {});

    QString getMempool(const QString& net, const QString &walletName, QString& walletAddr, const QString &chain,
                        const DapGetWalletHistoryCommandBase::NetCommissionInfo& netInfo,
                        QSet<QString>& hashSet,
                        QJsonArray& txHistory, const QVariantMap& params = {});


    NetCommissionInfo parseNetCommissionInfo(const NetworkSpace::FeeInfoStruct& fee);

public:
    /// Force stop all background operations immediately (called during shutdown)  
    void forceStopAllOperations() override;

protected:
    virtual void mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs = "") {}
    virtual void mempoolTransactionFound(const QString& walletAddr, const QString& txHash, const QString& network) {}

protected:

    struct MempoolInfo
    {
        QString hash = "";
        QString ts_created = "";
        ItemInfo mainInfo;
        QList<ItemInfo> items;
    };

    struct HistoryData
    {
        HistoryData() = default;
        HistoryData(const QString& status, const QString& value, const QString& value_datoshi, const QString& token, const QString& direction, const QString& address);
        QString status = ""; //tx_type
        QString value = "";
        QString value_datoshi = "";
        QString token = "";
        QString direction = "";
        QString address = "";
    };

    struct MempoolItem
    {
        QString value = QString();
        QString coins = QString();
        QString token = QString();
        QString addr = QString();
    };

    enum MemoolTypes
    {
        SECTION_TO = 0,
        SECTION_CHANGE,
        SECTION_FEE,
        SECTION_SRV,
        SECTION_SRV_XCHANGE,
        SECTION_SRV_DEX,
        SECTION_SRV_STAKE_LOCK,
        SECTION_FROM_EMMISSION,
        SECTION_SRV_STAKE_POS_DELEGATE,
        SECTION_SRV_EMIT_DELEGATE,
        SECTION_SRV_WALLET_SHARED,
        SECTION_OPERATION
    };
    QVariant m_argsCash;

    QMap<QString,QJsonArray> m_queueObject;

    const QRegularExpression REGULAR_WALLET_ADDRESS = QRegularExpression(R"([a-zA-Z0-9]{64})");

    const QString VALUE_MEMPOOL = "value";
    const QString COINS_MEMPOOL = "coins";
    const QString TOKEN_MEMPOOL = "token";
    const QString ADDR_MEMPOOL = "addr";
    const QString MONEY_MEMPOOL = "money";

    const QString LADGER_RC_MEMPOOL = "ledger_rc";
    const QString FROM_MEMPOOL = "from";
    const QString TIME_MEMPOOL = "time_stamp";
    const QString CREATED_MEMPOOL = "created";
    const QString TYPE_MEMPOOL = "datum_type";
    const QString HASH_MEMPOOL = "datum_hash";
    const QString SERVICE_MEMPOOL = "service";
    const QString MAIN_TIKER_MEMPOOL = "main_ticker";
    const QString SECTION_TO_MEMPOOL = "to";
    const QString SECTION_CHANGE_MEMPOOL = "change";
    const QString SECTION_FEE_MEMPOOL = "fee";
    const QString SECTION_SRV_MEMPOOL = "srv_pay";
    const QString SECTION_SRV_XCHANGE_MEMPOOL = "srv_xchange";
    const QString SECTION_SRV_DEX_MEMPOOL = "srv_dex";
    const QString SECTION_SRV_STAKE_LOCK_MEMPOOL = "srv_stake_lock";
    const QString SECTION_FROM_EMMISSION_MEMPOOL = "from_emission";
    const QString SECTION_SRV_STAKE_POS_DELEGATE_MEMPOOL = "srv_stake_pos_delegate";
    const QString SECTION_SRV_EMIT_DELEGATE_MEMPOOL = "srv_emit_delegate";
    const QString SECTION_SRV_WALLET_SHARED_MEMPOOL = "srv_wallet_shared";
    const QString SECTION_OPERATION_MEMPOOL = "operation";

    const QMap<QString, MemoolTypes> MATCHING_TYPE_MEMPOOL = {{SECTION_TO_MEMPOOL, MemoolTypes::SECTION_TO}
                                                             ,{SECTION_CHANGE_MEMPOOL, MemoolTypes::SECTION_CHANGE}
                                                             ,{SECTION_FEE_MEMPOOL, MemoolTypes::SECTION_FEE}
                                                             ,{SECTION_SRV_MEMPOOL, MemoolTypes::SECTION_SRV}
                                                             ,{SECTION_SRV_XCHANGE_MEMPOOL, MemoolTypes::SECTION_SRV_XCHANGE}
                                                             ,{SECTION_SRV_DEX_MEMPOOL, MemoolTypes::SECTION_SRV_DEX}
                                                             ,{SECTION_SRV_STAKE_LOCK_MEMPOOL, MemoolTypes::SECTION_SRV_STAKE_LOCK}
                                                             ,{SECTION_FROM_EMMISSION_MEMPOOL, MemoolTypes::SECTION_FROM_EMMISSION}
                                                             ,{SECTION_SRV_EMIT_DELEGATE_MEMPOOL, MemoolTypes::SECTION_SRV_EMIT_DELEGATE}
                                                             ,{SECTION_SRV_WALLET_SHARED_MEMPOOL, MemoolTypes::SECTION_SRV_WALLET_SHARED}
                                                             ,{SECTION_SRV_STAKE_POS_DELEGATE_MEMPOOL, MemoolTypes::SECTION_SRV_STAKE_POS_DELEGATE}
                                                             ,{SECTION_OPERATION_MEMPOOL, MemoolTypes::SECTION_OPERATION}};

    const QString TYPE_COMMISSION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE";
    const QString SRV_XCHANGE = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_XCHANGE";
    const QString SRV_DEX = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_DEX";
    // DEX address patterns from tx_history CLI output
    const QString DEX_ORDER_CREATE = "DEX order (create)";
    const QString DEX_ORDER_CANCEL = "DEX order (cancel)";
    const QString DEX_ADDRESS_SUFFIX = "(DEX)";
    const QString REWARD_HISTORY = "reward collecting";
    const QString TYPE_M_TRANSACTION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK";
    const QString TYPE_WALLET_SHARED = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_WALLET_SHARED";
    const QMap<QString, QString> TYPES_SERVICE_TRANSACTION = {{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_POS_DELEGATE", " Service stake pos delegate"}
                                                              ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_XCHANGE", "Service exchange,"}
                                                              ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_PAY", "Service pay"}};

    const QString TX_OUT_COND_SUBTYPE_WALLET_SHARED_KEY = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_WALLET_SHARED";

    const QString DATA_KEY = "date";                    // - date transaction
    const QString DATE_TO_SECS_KEY = "date_to_secs";    // - time transaction
    const QString TX_HASH_KEY = "tx_hash";
    const QString TX_STATUS_KEY = "tx_status";
    const QString STATUS_KEY = "status";
    const QString WALLET_NAME_KEY = "wallet_name";
    const QString ATOM_KEY = "atom";
    const QString FEE_KEY = "fee";                      // - - network fee (DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE)
    const QString FEE_TOKEN_KEY = "fee_token";          // - token type for network fee
    const QString SERVICE_FEE_KEY = "service_fee";      // - service fee (DEX validator etc)
    const QString SERVICE_FEE_TOKEN_KEY = "service_fee_token"; // - token type for service fee
    const QString M_VALUE_KEY = "m_value";
    const QString M_TOKEN = "m_token";
    const QString DIRECTION_KEY = "direction";
    const QString VALUE_KEY = "value";                  // - main value
    const QString TOKEN_KEY = "token";                  // - - token type
    const QString ADDRESS_KEY = "address";
    const QString M_DIRECTION_KEY = "m_direction";
    const QString XCHANGE_DIRECTION_KEY = "x_direction";
    const QString XCHANGE_VALUE_KEY = "x_value";
    const QString XCHANGE_TOKEN_KEY = "x_token";
    const QString FEE_NET_KEY = "fee_net";              // - commission for network
    const QString NETWORK_KEY = "network";
    const QString SERVICE_KEY = "service";
    const QString ACTION_KEY = "action";

    enum typeHistoryData
    {
        STATE_LOCK = 0,
        VALIDATOR,
        NET,
        EMISSION,
        NULL_ADDR,
        SOME_SERVICE_PAY,
        BASE,
        REWARD,
        FEE_REWARD,
        XCHANGE,
        SRV_PAY,
        VOTE,
        SHARED,
        DEX,
        SERVICE_FEE     // Service fee (DEX validator, etc) - separate token possible
    };
};

#endif // DAPGETWALLETHISTORYCOMMANDBASE_H
