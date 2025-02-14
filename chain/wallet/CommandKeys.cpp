#include "CommandKeys.h"

namespace Dap
{

const QString NodeMode::LOCAL_MODE  = "local";
const QString NodeMode::REMOTE_MODE = "remote";

const QString CommandParamKeys::NODE_MODE_KEY = "nodeMode";

const QString CommandParamKeys::RESULT_KEY    = "result";
const QString CommandParamKeys::COMMAND_KEY   = "command";
const QString CommandParamKeys::DATA_KEY      = "data";

const QString CommandParamKeys::WALLET_ADDRESS_KEY = "walletAddress";
const QString CommandParamKeys::NETWORK_KEY = "network";
const QString CommandParamKeys::WALLET_NAME_KEY = "walletName";
const QString CommandParamKeys::LIMIT_KEY = "limit";
const QString CommandParamKeys::OFFSET_KEY = "offset";
const QString CommandParamKeys::NET_FEE_INFO_KEY = "netFeeInfo";

const QString KeysParam::TYPE_TX          = "type";
const QString KeysParam::SUBTYPE          = "subtype";

const QString KeysParam::PREV_HASH        = "prev_hash";
const QString KeysParam::OUT_PREV_IDX     = "out_prev_idx";

const QString KeysParam::TOKEN_NAME       = "token_name";
const QString KeysParam::TOKEN_TICKER     = "token";
const QString KeysParam::TOKEN_NATIVE     = "token_native";

const QString KeysParam::FEE_DATOSHI      = "fee_datoshi";
const QString KeysParam::FEE              = "fee";

const QString KeysParam::FEE_NET          = "fee_net";
const QString KeysParam::FEE_NET_DATOSHI  = "fee_net_datoshi";
const QString KeysParam::FEE_NET_ADDR     = "fee_net_addr";

const QString KeysParam::VALUE            = "value";
const QString KeysParam::AMOUNT_DATOSHI   = "amount_datoshi";
const QString KeysParam::AMOUNT           = "amount";

const QString KeysParam::ADDR             = "addr";
const QString KeysParam::ADDR_TO          = "addr_to";
const QString KeysParam::ADDR_FROM        = "addr_from";

const QString KeysParam::WALLET_ADDRESS   = "wallet_address";
const QString KeysParam::WALLET_NAME      = "wallet";
const QString KeysParam::WALLET_PATH      = "wallet_path";
const QString KeysParam::WALLET_PASSWORD  = "wallet_password";

const QString KeysParam::NETWORK_ADDRESS  = "network_address";
const QString KeysParam::NETWORK_NAME     = "network";
const QString KeysParam::NET              = "net";
const QString KeysParam::CHAIN            = "chain";
const QString KeysParam::NETWORK_LIST     = "network_list";

const QString KeysParam::RESULT_ARRAY     = "result_array";

const QString KeysParam::WALLET_ADDRESSES   = "walletAddreses";
const QString KeysParam::TOKEN_1            = "token1";
const QString KeysParam::TOKEN_2            = "token2";

const QString KeysParam::HASH               = "hash";
const QString KeysParam::SIGN               = "sign";
const QString KeysParam::WEB3               = "web3";
const QString KeysParam::PATH_WALLETS_FROM  = "pathWalletsFrom";
const QString KeysParam::PATH_WALLETS_TO    = "pathWalletsTo";
const QString KeysParam::PATH_LIST          = "pathList";

const QString JsonKeys::WALLET_NAME         = "walletName";
const QString JsonKeys::WALLET_ADDRESS      = "walletAddress";
const QString JsonKeys::NETWORK_NAME        = "networkName";
const QString JsonKeys::PASSWORD            = "password";
const QString JsonKeys::TTL                 = "ttl";
const QString JsonKeys::NAME                = "name";
const QString JsonKeys::NETWORK             = "network";
const QString JsonKeys::ADDRESS             = "address";
const QString JsonKeys::TOKENS              = "tokens";
const QString JsonKeys::TOKEN_NAME          = "tokenName";
const QString JsonKeys::BALANCE             = "balance";
const QString JsonKeys::DATOSHI             = "datoshi";
const QString JsonKeys::AVAILABLE_COINS     = "availableCoins";
const QString JsonKeys::AVAILABLE_DATOSHI   = "availableDatoshi";
const QString JsonKeys::PATH                = "path";
const QString JsonKeys::STATUS              = "status";

const QString JsonKeys::RESULT_KEY          = "result";
const QString JsonKeys::ERROR_KEY           = "error";

const QString WalletStatus::NON_ACTIVE_KEY  = "non-Active";
const QString WalletStatus::ACTIVE_KEY      = "Active";
const QString WalletStatus::INVALID_KEY     = "Invalid";
const QString WalletStatus::NON_PROTECT_KEY = "";


const QString CommonKeys::DEFAULT           = "default";
}
