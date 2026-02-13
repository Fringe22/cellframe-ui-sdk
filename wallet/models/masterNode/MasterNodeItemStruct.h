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
    bool nodeNotFound = false;
    QString publicKey;
    QString nodeAddress;
    QString nodeIP;
    QString nodePort;
    QString stakeAmount;
    QString stakeHash;
    QString network;

    // Additional fields for dataNodeUpdate
    bool isActive = false;
    QString pKeyHash;
    QString effectiveValue;
    QString relatedWeight;
    QString sovereignAddr;
    QString sovereignTax;
    QString stakeValue;
    QString txHash;
    QString certName;
    QString nodeRole;
    QString txSenderAddr;
    QString txPublicKeyHash;
    QString txCoins;
    QString srvStakeOrder;
    QString blocksCount;
    QString totalBlocks;
    QString rewardsCoinsTotal;
    QString txTokenTicker;
    QString rewardWalletName;
    QString rewardWalletAddress;
    QString stakeWalletName;
    QString stakeWalletAddress;
    QString nativeToken;

    // Validator info
    QString availabilityOrder;
    QString nodePresence;
    QString nodeWeight;
    QString nodeStatus;
    QString blocksSigned;
    QString totalRewards;
    QString networksBlocks;
    QString active;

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
            std::make_pair("nodeNotFound", &MasterNodeItem::nodeNotFound),
            std::make_pair("publicKey", &MasterNodeItem::publicKey),
            std::make_pair("nodeAddress", &MasterNodeItem::nodeAddress),
            std::make_pair("nodeIP", &MasterNodeItem::nodeIP),
            std::make_pair("nodePort", &MasterNodeItem::nodePort),
            std::make_pair("stakeAmount", &MasterNodeItem::stakeAmount),
            std::make_pair("stakeHash", &MasterNodeItem::stakeHash),
            std::make_pair("network", &MasterNodeItem::network),
            
            // Additional fields for dataNodeUpdate
            std::make_pair("isActive", &MasterNodeItem::isActive),
            std::make_pair("pKeyHash", &MasterNodeItem::pKeyHash),
            std::make_pair("effectiveValue", &MasterNodeItem::effectiveValue),
            std::make_pair("relatedWeight", &MasterNodeItem::relatedWeight),
            std::make_pair("sovereignAddr", &MasterNodeItem::sovereignAddr),
            std::make_pair("sovereignTax", &MasterNodeItem::sovereignTax),
            std::make_pair("stakeValue", &MasterNodeItem::stakeValue),
            std::make_pair("txHash", &MasterNodeItem::txHash),
            std::make_pair("rewardWalletAddress", &MasterNodeItem::rewardWalletAddress),
            std::make_pair("certName", &MasterNodeItem::certName),
            std::make_pair("nodeRole", &MasterNodeItem::nodeRole),
            std::make_pair("txSenderAddr", &MasterNodeItem::txSenderAddr),
            std::make_pair("txPublicKeyHash", &MasterNodeItem::txPublicKeyHash),
            std::make_pair("txCoins", &MasterNodeItem::txCoins),
            std::make_pair("srvStakeOrder", &MasterNodeItem::srvStakeOrder),
            std::make_pair("blocksCount", &MasterNodeItem::blocksCount),
            std::make_pair("totalBlocks", &MasterNodeItem::totalBlocks),
            std::make_pair("rewardsCoinsTotal", &MasterNodeItem::rewardsCoinsTotal),
            std::make_pair("txTokenTicker", &MasterNodeItem::txTokenTicker),
            std::make_pair("rewardWalletName", &MasterNodeItem::rewardWalletName),
            std::make_pair("stakeWalletName", &MasterNodeItem::stakeWalletName),
            std::make_pair("stakeWalletAddress", &MasterNodeItem::stakeWalletAddress),
            std::make_pair("nativeToken", &MasterNodeItem::nativeToken),
            // Validator info
            std::make_pair("availabilityOrder", &MasterNodeItem::availabilityOrder),
            std::make_pair("nodePresence", &MasterNodeItem::nodePresence),
            std::make_pair("nodeWeight", &MasterNodeItem::nodeWeight),
            std::make_pair("nodeStatus", &MasterNodeItem::nodeStatus),
            std::make_pair("blocksSigned", &MasterNodeItem::blocksSigned),
            std::make_pair("totalRewards", &MasterNodeItem::totalRewards),
            std::make_pair("networksBlocks", &MasterNodeItem::networksBlocks),
            std::make_pair("active", &MasterNodeItem::active)
        );
    }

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

    size_t hashCode() const override
    {
        return qHash(publicKey) ^ qHash(nodeAddress) ^ qHash(network);
    }
};

Q_DECLARE_METATYPE(MasterNodeItem)

#endif // MASTERNODEITEMSTRUCT_H