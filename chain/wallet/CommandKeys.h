#pragma once
#include <QString>

namespace Dap
{

struct NodeMode
{
    static const QString LOCAL_MODE;
    static const QString REMOTE_MODE;
};

struct CommandParamKeys
{
    static const QString NODE_MODE_KEY;
    static const QString RESULT_KEY;

    static const QString COMMAND_KEY;
    static const QString DATA_KEY;
    static const QString WALLET_ADDRESS_KEY;
    static const QString NETWORK_KEY;
    static const QString WALLET_NAME_KEY;
    static const QString LIMIT_KEY;
    static const QString OFFSET_KEY;
    static const QString NET_FEE_INFO_KEY;
};

struct KeysParam
{
    //Network
    static const QString NETWORK_NAME;
    static const QString NET;
    static const QString NETWORK_ADDRESS;
    static const QString CHAIN;
    static const QString NETWORK_LIST;

    //Wallet
    static const QString WALLET_NAME;
    static const QString WALLET_ADDRESS;
    static const QString WALLET_PATH;
    static const QString WALLET_PASSWORD;

    //TX
    static const QString SUBTYPE;
    static const QString TYPE_TX;
    static const QString PREV_HASH;
    static const QString OUT_PREV_IDX;
    static const QString ADDR_FROM;
    static const QString ADDR_TO;
    static const QString ADDR;
    static const QString VALUE;
    static const QString AMOUNT;
    static const QString AMOUNT_DATOSHI;
    static const QString FEE;
    static const QString FEE_DATOSHI;
    static const QString FEE_NET;
    static const QString FEE_NET_DATOSHI;
    static const QString FEE_NET_ADDR;
    static const QString TOKEN_TICKER;
    static const QString TOKEN_NAME;
    static const QString TOKEN_NATIVE;

    static const QString HASH;
    static const QString SIGN;
    static const QString WEB3;
    static const QString RESULT_ARRAY;
    static const QString WALLET_ADDRESSES;
    static const QString TOKEN_1;
    static const QString TOKEN_2;

    static const QString PATH_WALLETS_FROM;
    static const QString PATH_WALLETS_TO;
    static const QString PATH_LIST;
};

struct JsonKeys
{
    static const QString WALLET_NAME;
    static const QString WALLET_ADDRESS;
    static const QString NETWORK_NAME;
    static const QString PASSWORD;
    static const QString TTL;
    static const QString NAME;
    static const QString NETWORK;
    static const QString ADDRESS;
    static const QString TOKENS;
    static const QString TOKEN_NAME;
    static const QString BALANCE;
    static const QString DATOSHI;
    static const QString AVAILABLE_COINS;
    static const QString AVAILABLE_DATOSHI;
    static const QString PATH;
    static const QString STATUS;

    static const QString RESULT_KEY;
    static const QString ERROR_KEY;
};

struct WalletStatus
{
    static const QString NON_ACTIVE_KEY;
    static const QString ACTIVE_KEY;
    static const QString INVALID_KEY;
    static const QString NON_PROTECT_KEY;
};

struct CommonKeys
{
    static const QString DEFAULT;
};

}
