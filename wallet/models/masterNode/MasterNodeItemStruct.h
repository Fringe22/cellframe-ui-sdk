#ifndef MASTERNODEITEMSTRUCT_H
#define MASTERNODEITEMSTRUCT_H

#include "../generic/DapGenericItem.h"
#include <QString>
#include <QMetaType>
#include <tuple>

// Master node item structure for use with DapGenericModel
struct MasterNodeItem : public DapGenericItem
{
    // Main node info
    bool isMaster = false;
    bool isRegNode = false;
    bool isOffline = false;
    QString publicKey;
    QString nodeAddress;
    QString nodeIP;
    QString nodePort;
    QString stakeAmount;
    QString stakeHash;
    QString walletName;
    QString walletAddr;
    QString network;

    // Validator info
    bool availabilityOrder = false;
    bool nodePresence = false;
    QString nodeWeight;
    QString nodeStatus;
    QString blocksSigned;
    QString totalRewards;
    QString networksBlocks;

    // Default constructor
    MasterNodeItem() = default;

    // Equality operator for indexOf functionality
    bool operator==(const MasterNodeItem& other) const
    {
        return publicKey == other.publicKey &&
               nodeAddress == other.nodeAddress &&
               network == other.network;
    }

    // Equality operator for base class
    bool operator==(const DapGenericItem& other) const override
    {
        const MasterNodeItem* otherItem = dynamic_cast<const MasterNodeItem*>(&other);
        if (!otherItem) return false;
        return *this == *otherItem;
    }

    // Field metadata for template metaprogramming
    static constexpr auto fields()
    {
        return std::make_tuple(
            std::make_pair("isMaster", &MasterNodeItem::isMaster),
            std::make_pair("isRegNode", &MasterNodeItem::isRegNode),
            std::make_pair("isOffline", &MasterNodeItem::isOffline),
            std::make_pair("publicKey", &MasterNodeItem::publicKey),
            std::make_pair("nodeAddress", &MasterNodeItem::nodeAddress),
            std::make_pair("nodeIP", &MasterNodeItem::nodeIP),
            std::make_pair("nodePort", &MasterNodeItem::nodePort),
            std::make_pair("stakeAmount", &MasterNodeItem::stakeAmount),
            std::make_pair("stakeHash", &MasterNodeItem::stakeHash),
            std::make_pair("walletName", &MasterNodeItem::walletName),
            std::make_pair("walletAddr", &MasterNodeItem::walletAddr),
            std::make_pair("network", &MasterNodeItem::network),
            std::make_pair("availabilityOrder", &MasterNodeItem::availabilityOrder),
            std::make_pair("nodePresence", &MasterNodeItem::nodePresence),
            std::make_pair("nodeWeight", &MasterNodeItem::nodeWeight),
            std::make_pair("nodeStatus", &MasterNodeItem::nodeStatus),
            std::make_pair("blocksSigned", &MasterNodeItem::blocksSigned),
            std::make_pair("totalRewards", &MasterNodeItem::totalRewards),
            std::make_pair("networksBlocks", &MasterNodeItem::networksBlocks)
        );
    }

    // Virtual method implementations
    QVariant getFieldValue(const QString& fieldName) const override
    {
        return ::getFieldValue(*this, fieldName);
    }

    bool setFieldValue(const QString& fieldName, const QVariant& value) override
    {
        return ::setFieldValue(*const_cast<MasterNodeItem*>(this), fieldName, value);
    }

    size_t getFieldCount() const override
    {
        return std::tuple_size_v<decltype(fields())>;
    }
};

// Register the type with Qt's meta-object system
Q_DECLARE_METATYPE(MasterNodeItem)

#endif // MASTERNODEITEMSTRUCT_H 