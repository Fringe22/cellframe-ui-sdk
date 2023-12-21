#ifndef DAPGETALLWALLETHISTORYCOMMAND_H
#define DAPGETALLWALLETHISTORYCOMMAND_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QDate>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QStringList>
#include <QList>

//#include "DapWallet.h"
//#include "DapWalletHistoryEvent.h"
#include "DapAbstractCommand.h"

#include "dap_chain_common.h"

class DapGetAllWalletHistoryCommand : public DapAbstractCommand
{
public:
    using ItemInfo = QMap<QString,QString>;

    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    /// @param asCliPath The path to cli nodes.
    DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    struct MempoolInfo
    {
        QString hash = "";
        QString ts_created = "";
        ItemInfo mainInfo;
        QList<ItemInfo> items;
    };

    struct NetCommissionInfo
    {
        QString address = "";
        QString value = "";
        QString tokenName = "";
    };


    struct HistoryData
    {
        HistoryData() = default;
        HistoryData(const QString& status, const QString& value, const QString& token, const QString& direction, const QString& address);
        QString status = "";
        QString value = "";
        QString token = "";
        QString direction = "";
        QString address = "";
    };

    NetCommissionInfo parseNetCommissionInfo(const QString& str);
    QDateTime convertTimeFromHistory(const QString& a_string);
private:
    QString _lastResult;
    QSet<QString> _lastHashSet;

    const QVector<QString> _itemLookingFor = {"OUT", "OUT COND", "OUT EXT", "Signature"};
    const QVector<QString> _itemIgnoredLookingFor = {"Header"};
    const QRegularExpression REGULAR_HISTORY_BEGIN = QRegularExpression(R"(^(\S+) TX hash (\S+) with atom (.+))");
    const QRegularExpression REGULAR_HISTORY_INFO_TR = QRegularExpression(R"((recv|send) (\S+) \((\S+)\) (\S+) (\S+) (.+))");
    const QRegularExpression REGULAR_HISTORY_PAY = QRegularExpression(R"(pay (\S+) \((\S+)\) fee)");
    const QRegularExpression REGULAR_WALLET_ADDRESS = QRegularExpression(R"([a-zA-Z0-9]{64})");
    const QRegularExpression REGULAR_SPLIT= QRegularExpression(R"(^0x[a-fA-F0-9]{64})");
    const QRegularExpression REGULAR_TX_CREATED = QRegularExpression(R"(^TS Created: (.+))");
    const QRegularExpression REGULAR_NETWORK = QRegularExpression(R"(Network: (\S+) \((\S+)\) (\S+) Addr: (\S+))");
    const QRegularExpression REGULAR_MEMPOOL_BEGIN = QRegularExpression(R"(DATUM_TX hash (0x[a-fA-F0-9]{64}) (.\S+), (.+) +(.\S+))");
    const QRegularExpression REGULAR_MEMPOOL_FROM = QRegularExpression(R"(From: (\S+))");
    const QRegularExpression REGULAR_MEMPOOL_TO = QRegularExpression(R"(To: (.\S+) \((.\S+)\) (.\S+) (.\S+))");
    const QRegularExpression REGULAR_MEMPOOL_FEE = QRegularExpression(R"(Fee: (.\S+) \((.+)\) (.+))");
    const QRegularExpression REGULAR_MEMPOOL_CHANGE = QRegularExpression(R"(hange: (.\S+) \((.\S+)\) (.\S+))");
    const QRegularExpression REGULAR_MEMPOOL_TIME = QRegularExpression(R"((\w{2}) (\w{3}) (\w{2}) (.+))");

    const QString HEADER_ADDRESS_FOR_NET = "Addr:";
    const QString HEADER_ADDRESS_MEMPOOL = "address";
    const QString HEADER_ADDRESS_MEMPOOL_ALT = "addr";
    const QString TOKEN = "token";
    const QString TICKER = "ticker";
    const QString SUBTYPE = "subtype";
    const QString VALUE = "value";
    const QString TYPE_COMMISSION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE";
    const QString REWARD_HISTORY = "reward";
    const QString TYPE_M_TRANSACTION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK";
    const QMap<QString, QString> TYPES_SERVICE_TRANSACTION = {{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_POS_DELEGATE", " Service stake pos delegate"}
                                                              ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_XCHANGE", "Service exchange,"}
                                                              ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_PAY", "Service pay"}};


    const QString DATA_KEY = "date";                    // - date transaction
    const QString DATE_TO_SECS_KEY = "date_to_secs";    // - time transaction
    const QString TX_HASH_KEY = "tx_hash";
    const QString TX_STATUS_KEY = "tx_status";
    const QString STATUS_KEY = "status";
    const QString NETWORK_KEY = "network";
    const QString WALLET_NAME_KEY = "wallet_name";
    const QString ATOM_KEY = "atom";
    const QString FEE_KEY = "fee";                      // - - commission validator
    const QString FEE_NET_KEY = "fee_net";              // - commission for network
    const QString FEE_TOKEN_KEY = "fee_token";          // - token type for fee
    const QString M_VALUE_KEY = "m_value";
    const QString M_TOKEN = "m_token";
    const QString DIRECTION_KEY = "direction";
    const QString VALUE_KEY = "value";                  // - main value
    const QString TOKEN_KEY = "token";                  // - - token type
    const QString ADDRESS_KEY = "address";
    const QString M_DIRECTION_KEY = "m_direction";

    const QString SENDER_ADDR = "sender addr";

    const QStringList MONTH_LIST {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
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
        FEE_REWARD
    };
};

#endif // DAPGETALLWALLETHISTORYCOMMAND_H
