#ifndef HISTORYITEMSTRUCT_H
#define HISTORYITEMSTRUCT_H

#include "../generic/DapGenericItem.h"
#include <QString>
#include <QMetaType>
#include <tuple>

// History item structure with field metadata
struct HistoryItem : public DapGenericItem
{
    QString tx_status;
    QString tx_hash;
    QString atom;
    QString network;
    QString wallet_name;
    QString date;
    qint64  date_to_secs = 0;
    QString time;
    QString address;
    QString status;
    QString token;
    QString direction;
    QString value;
    QString m_value;
    QString m_token;
    QString m_direction;
    QString fee;
    QString fee_token;
    QString fee_net;
    QString fee_validator;
    QString service_fee;        // DEX service fee (may be different token)
    QString service_fee_token;  // Token for service fee
    QString queue_hash;
    QString x_value;
    QString x_token;
    QString x_direction;
    QString wallet_addr;
    int queue_position = -1;  // Position in queue (-1 = not in queue, used for sorting)

    // Default constructor
    HistoryItem() = default;
    
    // Constructor from original DapHistoryModel::Item
    HistoryItem(const QString& txStatus, const QString& txHash, const QString& network, 
                const QString& value, const QString& token = QString())
        : tx_status(txStatus)
        , tx_hash(txHash)
        , network(network)
        , value(value)
        , token(token)
    {
    }

    // Equality operator for indexOf functionality
    bool operator==(const HistoryItem& other) const
    {
        return tx_hash == other.tx_hash && 
               network == other.network &&
               date_to_secs == other.date_to_secs;
    }

    // Equality operator for base class
    bool operator==(const DapGenericItem& other) const override
    {
        const HistoryItem* otherItem = dynamic_cast<const HistoryItem*>(&other);
        if (!otherItem) return false;
        return *this == *otherItem;
    }

    // Field metadata for template metaprogramming
    static constexpr auto fields()
    {
        return std::make_tuple(
            std::make_pair("tx_status", &HistoryItem::tx_status),
            std::make_pair("tx_hash", &HistoryItem::tx_hash),
            std::make_pair("atom", &HistoryItem::atom),
            std::make_pair("network", &HistoryItem::network),
            std::make_pair("wallet_name", &HistoryItem::wallet_name),
            std::make_pair("date", &HistoryItem::date),
            std::make_pair("date_to_secs", &HistoryItem::date_to_secs),
            std::make_pair("time", &HistoryItem::time),
            std::make_pair("address", &HistoryItem::address),
            std::make_pair("status", &HistoryItem::status),
            std::make_pair("token", &HistoryItem::token),
            std::make_pair("direction", &HistoryItem::direction),
            std::make_pair("value", &HistoryItem::value),
            std::make_pair("m_value", &HistoryItem::m_value),
            std::make_pair("m_token", &HistoryItem::m_token),
            std::make_pair("m_direction", &HistoryItem::m_direction),
            std::make_pair("fee", &HistoryItem::fee),
            std::make_pair("fee_token", &HistoryItem::fee_token),
            std::make_pair("fee_net", &HistoryItem::fee_net),
            std::make_pair("fee_validator", &HistoryItem::fee_validator),
            std::make_pair("service_fee", &HistoryItem::service_fee),
            std::make_pair("service_fee_token", &HistoryItem::service_fee_token),
            std::make_pair("queue_hash", &HistoryItem::queue_hash),
            std::make_pair("x_value", &HistoryItem::x_value),
            std::make_pair("x_token", &HistoryItem::x_token),
            std::make_pair("x_direction", &HistoryItem::x_direction),
            std::make_pair("wallet_addr", &HistoryItem::wallet_addr),
            std::make_pair("queue_position", &HistoryItem::queue_position)
        );
    }

    // Virtual method implementations
    QVariant getFieldValue(const QString& fieldName) const override
    {
        return ::getFieldValue(*this, fieldName);
    }

    bool setFieldValue(const QString& fieldName, const QVariant& value) override
    {
        return ::setFieldValue(*const_cast<HistoryItem*>(this), fieldName, value);
    }

    size_t getFieldCount() const override
    {
        return std::tuple_size_v<decltype(fields())>;
    }

    size_t hashCode() const override
    {
        return qHash(tx_hash) ^ qHash(network) ^ qHash(date_to_secs);
    }
};

// Register the type with Qt's meta-object system
Q_DECLARE_METATYPE(HistoryItem)

#endif // HISTORYITEMSTRUCT_H