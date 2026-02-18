#pragma once
#include <string>
#include <map>
#include <vector>

namespace Command
{
    struct QueueInfoConteiner
    {
        std::string walletAddr;
        std::string ticker;
        std::string nativeTiker;
        std::string value;
        std::string fee;
        std::string netFee;
    };
}

namespace DapWalletSpace
{
struct BalanceType
{
    std::string coins;
    std::string datoshi;
    std::string token;
    std::string description;
};

struct WalletInfoType
{
    std::string walletName;
    std::string address;
    std::string networkName;
    std::vector<BalanceType> tokenList;
    std::string walletSignType;
};
}

namespace NetworkSpace
{
struct NetworkStatus
{
    std::string network;
    std::string currentAddress;
    std::string activeLinks;
    std::string totalLinks;
    std::string currantState;
    std::string targetState;
    std::string syncPercent;
};

struct ValidatorItem
{
    std::string coin  = "0.0";
    std::string datoshi = "0";
};

struct FeeInfoStruct
{
    std::string netCoins   = "0.0";
    std::string netDatoshi = "0";
    std::string netTicker;
    std::string netAddr;
    std::string valTicker;
    std::map<std::string, ValidatorItem> validatorFeeList;
};
}

namespace LedgerSpace
{
struct StatusToken
{
    std::string hash;
    std::string signType;
    std::string bytes;
};

struct TokensData
{
    std::string tokenName;
    std::string type;
    std::string flags;
    std::string supplyCurrent;
    std::string supplyTotal;
    std::string decimals;
    std::string tickerTokenFrom;
    std::string emissionRate;
    std::string totalEmission;
    std::string authValid;
    std::string authTotal;
    std::string descriprion;
    std::vector<StatusToken> statusList;
};
}
