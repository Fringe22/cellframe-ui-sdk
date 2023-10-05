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

    QString getNormalValue(const QString& val);
    QList<MempoolInfo> mempoolToActualData(const QVariant& v_mempool);
    NetCommissionInfo parseNetCommissionInfo(const QVariant& v_str);

private:
    QString _lastResult;
    QSet<QString> _lastHashSet;

    const QVector<QString> _itemLookingFor = {"OUT", "OUT COND", "OUT EXT", "Signature"};
    const QVector<QString> _itemIgnoredLookingFor = {"Header"};
    const QRegularExpression REGULAR_HISTORY_BEGIN = QRegularExpression(R"(^(\S+) TX hash (\S+) with atom (.+) (\(.+\)))");
    const QRegularExpression REGULAR_HISTORY_INFO_TR = QRegularExpression(R"(\t(recv|send) (\S+) \((\S+)\) (\S+) (\S+) (\S+))");
    const QRegularExpression REGULAR_WALLET_ADDRESS = QRegularExpression(R"([a-zA-Z0-9]{64})");
    const QRegularExpression REGULAR_SPLIT= QRegularExpression(R"(^0x[a-fA-F0-9]{64})");
    const QRegularExpression REGULAR_TX_CREATED = QRegularExpression(R"(^TS Created: (.+))");
    const QRegularExpression REGULAR_NETWORK = QRegularExpression(R"(Network: (\S+) \((\S+)\) (\S+) Addr: (\S+))");
    const QString HEADER_ADDRESS_FOR_NET = "Addr:";
    const QString HEADER_ADDRESS_MEMPOOL = "address";
    const QString HEADER_ADDRESS_MEMPOOL_ALT = "addr";
    const QString TOKEN = "token";
    const QString TICKER = "ticker";
    const QString SUBTYPE = "subtype";
    const QString VALUE = "value";
    const QString TYPE_COMMISSION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_FEE";
    const QString TYPE_M_TRANSACTION = "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK";
    const QMap<QString, QString> TYPES_SERVICE_TRANSACTION = {{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_POS_DELEGATE", " Service stake pos delegate"}
                                                            ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_XCHANGE", "Service exchange,"}
                                                            ,{"DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_PAY", "Service pay"}};

    const QString SENDER_ADDR = "sender addr";

    enum typeHistoryData
    {
        STATE_LOCK = 0,
        VALIDATOR,
        NET,
        EMISSION,
        NULL_ADDR,
        SOME_SERVICE_PAY,
        BASE
    };
};

#endif // DAPGETALLWALLETHISTORYCOMMAND_H
