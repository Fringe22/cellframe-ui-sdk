#pragma once
#include <QObject>
#include <QString>
#include <QMap>

namespace Command
{
    struct QueueInfoConteiner
    {
        QString walletAddr = QString();
        QString ticker = QString();
        QString nativeTiker = QString();
        QString value = QString();
        QString fee = QString();
        QString netFee = QString();
    };
}
    Q_DECLARE_METATYPE(Command::QueueInfoConteiner)

namespace DapWalletSpace
{
struct BalanceType
{
    QString coins = "";
    QString datoshi = "";
    QString token = "";
    QString description = "";
};

struct WalletInfoType
{
    QString walletName = "";
    QString address = "";
    QString networkName = "";
    QList<BalanceType> tokenList;
    QString walletSignType = "";
};
}

namespace NetworkSpace
{
struct NetworkStatus
{
    QString network = "";
    QString currentAddress = "";
    QString activeLinks = "";
    QString totalLinks = "";
    QString currantState = "";
    QString targetState = "";
    QString syncPercent = "";
};

struct ValidatorItem
{
    QString coin = "0.0";
    QString datoshi = "0";
};

struct FeeInfoStruct
{
    QString netCoins = "0.0";
    QString netDatoshi = "0";
    QString netTicker = "";
    QString netAddr = "";
    QString valTicker = "";
    QMap<QString, ValidatorItem> validatorFeeList;
};
}
Q_DECLARE_METATYPE(NetworkSpace::FeeInfoStruct);
namespace LedgerSpace
{
struct StatusToken
{
    QString hash = "";
    QString signType = "";
    QString bytes = "";
    QMap<QString, QString*> respontStruct = {{"hash", &hash}
                                              ,{"pkey_type", &signType}
                                              ,{"bytes", &bytes}};
};

struct TokensData{

    QString tokenName = "";
    QString type = "";
    QString flags = "";
    QString supplyCurrent = "";
    QString supplyTotal = "";
    QString decimals = "";
    QString tickerTokenFrom = "";
    QString emissionRate = "";
    QString totalEmission = "";
    QString authValid = "";
    QString authTotal = "";
    QString descriprion = "";
    QList<StatusToken> statusList;

    QMap<QString, QString*> respontStruct = {{"Token name", &tokenName}
                                              ,{"type", &type}
                                              ,{"flags", &flags}
                                              ,{"Supply current", &supplyCurrent}
                                              ,{"Supply total", &supplyTotal}
                                              ,{"Decimals", &decimals}
                                              ,{"ticker_token_from", &tickerTokenFrom}
                                              ,{"emission_rate", &emissionRate}
                                              ,{"Total emissions", &totalEmission}
                                              ,{"description", &descriprion}
                                              ,{"Auth signs total", &authTotal}
                                              ,{"Auth signs valid", &authValid}};
};
}
