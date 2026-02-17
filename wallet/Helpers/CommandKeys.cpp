#include "CommandKeys.h"

namespace Dap
{

const QString NodeMode::LOCAL_MODE                        = "local";
const QString NodeMode::REMOTE_MODE                       = "remote";
const QString NodeMode::LIGHT_MODE                        = "superLight";

const QString CommandParamKeys::RESULT_KEY                = "result";
const QString CommandParamKeys::COMMAND_KEY               = "command";
const QString CommandParamKeys::DATA_KEY                  = "data";

const QString CommandParamKeys::LIMIT_KEY                 = "limit";
const QString CommandParamKeys::OFFSET_KEY                = "offset";

const QString KeysParam::NODE_MODE_KEY                    = "nodeMode";
const QString KeysParam::TYPE_TX                          = "type";
const QString KeysParam::TYPE                             = "type";
const QString KeysParam::SUBTYPE                          = "subtype";

const QString KeysParam::PREV_HASH                        = "prev_hash";
const QString KeysParam::OUT_PREV_IDX                     = "out_prev_idx";

const QString KeysParam::TOKEN_NAME                       = "token_name";
const QString KeysParam::TOKEN_TICKER                     = "token";
const QString KeysParam::TOKEN_NATIVE                     = "token_native";
const QString KeysParam::TOKEN_SELL                       = "token_sell";
const QString KeysParam::TOKEN_BUY                        = "token_buy";

const QString KeysParam::FEE_DATOSHI                      = "fee_datoshi";
const QString KeysParam::FEE                              = "fee";

const QString KeysParam::FEE_NET                          = "fee_net";
const QString KeysParam::FEE_NET_DATOSHI                  = "fee_net_datoshi";
const QString KeysParam::FEE_NET_ADDR                     = "fee_net_addr";
const QString KeysParam::FEE_NET_TIKER                    = "fee_net_tiker";

const QString KeysParam::VALUE                            = "value";
const QString KeysParam::AMOUNT_DATOSHI                   = "amount_datoshi";
const QString KeysParam::AMOUNT                           = "amount";
const QString KeysParam::AMOUNT_LIST                      = "amountList";

const QString KeysParam::ADDR                             = "addr";
const QString KeysParam::ADDR_TO                          = "addr_to";
const QString KeysParam::ADDRESSES_TO                     = "addresses_to";
const QString KeysParam::ADDR_FROM                        = "addr_from";

const QString KeysParam::WALLET_ADDRESS                   = "wallet_address";
const QString KeysParam::WALLET_NAME                      = "wallet";
const QString KeysParam::WALLET_PATH                      = "wallet_path";
const QString KeysParam::WALLET_PASSWORD                  = "wallet_password";

const QString KeysParam::NEED_SIGN_KEY                    = "isNeedSign";

const QString KeysParam::NETWORK_ADDRESS                  = "network_address";
const QString KeysParam::NETWORK_NAME                     = "network";
const QString KeysParam::NET                              = "net";
const QString KeysParam::CHAIN                            = "chain";
const QString KeysParam::NETWORK_LIST                     = "network_list";
const QString KeysParam::NETWORK_ACTIVE_TYPE              = "network_active_type";
const QString KeysParam::NODE_URL                         = "nodeUrl";
const QString KeysParam::IS_NODE_WALLET                   = "isNodeWallet";
const QString KeysParam::NODE_ADDR                        = "nodeAddr";

const QString KeysParam::TOTAL_SUPPLY                     = "totalSupply";
const QString KeysParam::RESULT_ARRAY                     = "result_array";
const QString KeysParam::DOMAIN_NAME                      = "domain_name";

const QString KeysParam::WALLET_ADDRESSES                 = "walletAddreses";
const QString KeysParam::TOKEN_FROM                       = "tokenFrom";
const QString KeysParam::TOKEN_TO                         = "tokenTo";
const QString KeysParam::TOKEN_IN                         = "tokenIn";

const QString KeysParam::TX_HASH                          = "tx_hash";
const QString KeysParam::PR_HASH                          = "pr_hash";
const QString KeysParam::CL_HASH                          = "cl_hash";
const QString KeysParam::HASH                             = "hash";
const QString KeysParam::PKEY_HASH                        = "pkey_hash";
const QString KeysParam::SIGN                             = "sign";
const QString KeysParam::SIGNATURES                       = "signatures";
const QString KeysParam::SIGN_TOTAL                       = "signTotal";
const QString KeysParam::SIGN_EMISSION                    = "signEmission";
const QString KeysParam::DECIMAL                          = "decimal";
const QString KeysParam::WEB3                             = "web3";
const QString KeysParam::PATH_WALLETS_FROM                = "pathWalletsFrom";
const QString KeysParam::PATH_WALLETS_TO                  = "pathWalletsTo";
const QString KeysParam::PATH_WALLET                      = "pathWallet";
const QString KeysParam::PATH_LIST                        = "pathList";
const QString KeysParam::CERT_TYPE                        = "certType";
const QString KeysParam::CERT_NAME                        = "certName";
const QString KeysParam::CERT_NAME_NEW                    = "newCertName";
const QString KeysParam::TIME_STAKING                     = "timeStaking";
const QString KeysParam::REINVEST                         = "reinvest";
const QString KeysParam::STAKE_NO_BASE_FLAG               = "stakeNoBaseFlag";
const QString KeysParam::SRV_UID                          = "srv_uid";
const QString KeysParam::UNIT                             = "unit";
const QString KeysParam::UNITS                            = "units";
const QString KeysParam::CATEGORY_CERT                    = "categoryCert";
const QString KeysParam::DIRECTION                        = "direction";
const QString KeysParam::PRICE_MAX                        = "price_max";
const QString KeysParam::PRICE_MIN                        = "price_min";
const QString KeysParam::EXPIRE                           = "expire";
const QString KeysParam::EXPIRES                          = "expires";
const QString KeysParam::EXT                              = "ext";
const QString KeysParam::REGION                           = "region";
const QString KeysParam::CONTINENT                        = "continent";
const QString KeysParam::IP                               = "ip";
const QString KeysParam::JSON_ARRAY                       = "jsonArray";
const QString KeysParam::JSON                             = "json";
const QString KeysParam::PORT                             = "port";
const QString KeysParam::DATE_SEC                         = "date_to_secs";
const QString KeysParam::DATA_PATH                        = "dataPath";
const QString KeysParam::TSD_ARRAY                        = "tsdArray";
const QString KeysParam::CUSTOM_PATHS                     = "customPaths";
const QString KeysParam::STORAGE_KEY                      = "storegeKey";

const QString KeysParam::PATH_CERT_DIST                   = "distPathCert";
const QString KeysParam::PATH                             = "filePath";
const QString KeysParam::QUESTION                         = "question";
const QString KeysParam::VOTE_OPTIONS                     = "voteOptions";
const QString KeysParam::MAX_VOTES_COUNT                  = "maxVotesCount";
const QString KeysParam::DELEGATED_KEY_REQUIRED           = "delegatedKeyRequired";
const QString KeysParam::VOTE_CHANGING_ALLOWED            = "voteChangingAllowed";
const QString KeysParam::OPTION_IDX                       = "optionIdx";
const QString KeysParam::ID_QUEUE                         = "idQueue";
const QString KeysParam::ADD_PARAM                        = "addParam";
const QString KeysParam::WEB3_METHOD                      = "method";
const QString KeysParam::CERT_COMAND_NAMBER               = "certCommandNumber";
const QString KeysParam::PATH_CERT                        = "pathCert";
const QString KeysParam::SIGN_CERT                        = "signCert";
const QString KeysParam::RATE                             = "rate";
const QString KeysParam::FROM                             = "from";

const QString KeysParam::VALUE_MIN                        = "valueMin";
const QString KeysParam::VALUE_MAX                        = "valueMax";
const QString KeysParam::TAX                              = "tax";

const QString KeysParam::SEED                             = "seed";

const QString KeysParam::HASH_QUEUE_KEY                   = "queueHash";
const QString KeysParam::SELF_KEY                         = "self";

const QString KeysParam::DIRECTORY                        = "directory";
const QString KeysParam::COMMAND_KEY                      = "commandKey";
const QString KeysParam::IS_CONSOLE_KEY                   = "isConsole";
const QString KeysParam::CONSOLE_MODE_KEY                 = "consoleMode";

const QString KeysParam::TEST_EXPENSES                    = "testExpenses";
const QString KeysParam::FLAG                             = "flag";

const QString CategoryCert::PRIVATE                       = "private";
const QString CategoryCert::PUBLIC                        = "public";
const QString CategoryCert::USER_CERT                     = "user";

const QString TypeVersionKeys::GUI_VERSION                = "version";
const QString TypeVersionKeys::NODE_VERSION               = "version node";

const QString JsonKeys::WALLET_NAME                       = "walletName";
const QString JsonKeys::WALLET_ADDRESS                    = "walletAddress";
const QString JsonKeys::NETWORK_NAME                      = "networkName";
const QString JsonKeys::PASSWORD                          = "password";
const QString JsonKeys::TTL                               = "ttl";
const QString JsonKeys::NAME                              = "name";
const QString JsonKeys::NETWORK                           = "network";
const QString JsonKeys::NETWORKS                          = "networks";
const QString JsonKeys::ADDRESS                           = "address";
const QString JsonKeys::TOKENS                            = "tokens";
const QString JsonKeys::TOKEN_NAME                        = "tokenName";
const QString JsonKeys::BALANCE                           = "balance";
const QString JsonKeys::DATOSHI                           = "datoshi";
const QString JsonKeys::AVAILABLE_COINS                   = "availableCoins";
const QString JsonKeys::AVAILABLE_DATOSHI                 = "availableDatoshi";
const QString JsonKeys::PATH                              = "path";
const QString JsonKeys::STATUS                            = "status";
const QString JsonKeys::SIGNS                             = "signs";
const QString JsonKeys::SIGN_DEPRICATED                   = "signDeprecated";

const QString JsonKeys::RESULT_KEY                        = "result";
const QString JsonKeys::ERROR_KEY                         = "error";
const QString JsonKeys::ERRORS_AS_NODE_KEY                = "errors";

const QString JsonKeys::TX_HASH                           = "tx_hash";
const QString JsonKeys::SUCCESS                           = "success";
const QString JsonKeys::MESSAGE                           = "message_key";
const QString JsonKeys::LAST_VERSION                      = "last_version";
const QString JsonKeys::NUMBER_ERROR                      = "number_error";

const QString CertKeys::FILE_NAME                         = "fileName";
const QString CertKeys::COMPLETE_BASE_NAME                = "completeBaseName";
const QString CertKeys::FILE_PATH                         = "filePath";
const QString CertKeys::DIRECTORY                         = "directory";
const QString CertKeys::ACCESS_KEY_TYPE                   = "accessKeyType";

// Keys from DumpCertificateCommand
const QString CertKeys::NAME                              = "name";
const QString CertKeys::SIGNATURE                         = "signature";
const QString CertKeys::PRIVATE_KEY_SIZE                  = "privateKeySize";
const QString CertKeys::PUBLIC_KEY_SIZE                   = "publicKeySize";
const QString CertKeys::PUBLIC_KEY                        = "publicKey";
const QString CertKeys::META_SECTION_COUNT                = "metaSectionCount";
const QString CertKeys::SIGNATURE_CHAIN_SIZE              = "signatureChainSize";
const QString CertKeys::METADATA                          = "metadata";

// Metadata object keys
const QString CertKeys::METADATA_KEY                      = "key";
const QString CertKeys::METADATA_TYPE                     = "type";
const QString CertKeys::METADATA_LENGTH                   = "length";
const QString CertKeys::METADATA_VALUE                    = "value";


// ========================================
// Stake and Validator Keys Definitions
// ========================================

// Total stake information keys
const QString JsonKeys::TOTAL_KEYS                        = "total keys";
const QString JsonKeys::TOTAL_WEIGHT_COINS                = "total weight coins";
const QString JsonKeys::TOTAL_WEIGHT_STR                  = "total weight str";
const QString JsonKeys::TOTAL_EFFECTIVE_WEIGHT_COINS      = "total effective weight coins";
const QString JsonKeys::TOTAL_EFFECTIVE_WEIGHT            = "total effective weight";
const QString JsonKeys::KEY_DELEGATING_MIN_VALUE          = "key delegating min value";
const QString JsonKeys::KEY_DELEGATING_MIN_VALUE_TICKER   = "key delegating min value ticker";
const QString JsonKeys::EACH_VALIDATOR_MAX_RELATED_WEIGHT = "each validator max related weight";

// Individual stake key information
const QString JsonKeys::PKEY_HASH                         = "pKey hash";
const QString JsonKeys::STAKE_VALUE                       = "stake value";
const QString JsonKeys::EFFECTIVE_VALUE                   = "effective value";
const QString JsonKeys::RELATED_WEIGHT                    = "related weight";
const QString JsonKeys::NODE_ADDR                         = "node addr";
const QString JsonKeys::NODE_IP                           = "nodeIp";
const QString JsonKeys::NODE_PORT                         = "nodePort";
const QString JsonKeys::SOVEREIGN_ADDR                    = "sovereign addr";
const QString JsonKeys::SOVEREIGN_TAX                     = "sovereign tax";
const QString JsonKeys::ACTIVE                            = "active";

// Transaction history keys
const QString JsonKeys::TX_CREATED                        = "tx_created";
const QString JsonKeys::TOKEN_TICKER                      = "token_ticker";
const QString JsonKeys::FIRST_TRANSACTION                 = "first_transaction";
const QString JsonKeys::RET_CODE_STR                      = "ret_code_str";
const QString JsonKeys::RET_CODE                          = "ret_code";
const QString JsonKeys::ACTION                            = "action";
const QString JsonKeys::COINS                             = "coins";
const QString JsonKeys::SIGNER_NODE_ADDR                  = "signer_node_addr";
const QString JsonKeys::SIGNING_ADDR                      = "signing_addr";
const QString JsonKeys::PUBLIC_KEY_HASH                   = "public_key_hash";
const QString JsonKeys::SENDER_ADDR                       = "sender_addr";
const QString JsonKeys::SIGN_TYPE                         = "sign_type";

// SrvStake check keys
const QString JsonKeys::SRV_STAKE_AUTO_ONLINE             = "auto_online";
const QString JsonKeys::SRV_STAKE_AUTO_PROC               = "auto_proc";
const QString JsonKeys::SRV_STAKE_AUTO_UPDATE             = "auto_update";
const QString JsonKeys::SRV_STAKE_DATA_SIGNED             = "data_signed";
const QString JsonKeys::SRV_STAKE_FOUND_CERT              = "found_cert";
const QString JsonKeys::SRV_STAKE_ORDER                   = "order";
const QString JsonKeys::SRV_STAKE_SIGN_CORRECT            = "sign_correct";
const QString JsonKeys::SRV_STAKE_SUMMARY                 = "summary";
const QString JsonKeys::SRV_STAKE_VERSION                 = "version";

// Block count keys
const QString JsonKeys::BLOCKS_COUNT                      = "blocksCount";

// Block list keys
const QString JsonKeys::BLOCK_LIST                        = "blockList";
const QString JsonKeys::BLOCK_NUMBER                      = "block_number";
const QString JsonKeys::TS_CREATE                         = "ts_create";
const QString JsonKeys::TOTAL_BLOCKS                      = "totalBlocks";

// Rewards keys
const QString JsonKeys::VALIDATOR_ADDR                    = "validator_addr";
const QString JsonKeys::REWARD_COINS_TX_OUT               = "reward_coins_tx_out";
const QString JsonKeys::REWARD_VALUE_TX_OUT               = "reward_value_tx_out";
const QString JsonKeys::REWARD_COINS_TOTAL                = "reward_coins_total";
const QString JsonKeys::REWARD_VALUE_TOTAL                = "reward_value_total";
const QString JsonKeys::REWARD_LIST                       = "reward_list";

// TxCond keys
const QString JsonKeys::SRV_UID                           = "srv_uid";
const QString JsonKeys::TX_FIRST                          = "tx_first";
const QString JsonKeys::TX_LAST                           = "tx_last";
const QString JsonKeys::TOTAL_COUNT                       = "total_count";
const QString JsonKeys::OWNER_ADDR                        = "owner_addr";
const QString JsonKeys::OWNER_PKEY_HASH                   = "owner_pkey_hash";
const QString JsonKeys::TOKEN                             = "token";

// TxCond list extended keys
const QString JsonKeys::COND_PKEY_HASH                    = "cond_pkey_hash";
const QString JsonKeys::TS_EXPIRES                        = "ts_expires";
const QString JsonKeys::TICKER                            = "ticker";
const QString JsonKeys::VALUE                             = "value";

// TxCond history keys
const QString JsonKeys::HISTORY                           = "history";
const QString JsonKeys::TOTAL_ENTRIES                     = "total_entries";
const QString JsonKeys::TOTAL_CHAIN_LENGTH                = "total_chain_length";
const QString JsonKeys::CHANGE_DATOSHI                    = "change_datoshi";
const QString JsonKeys::CHANGE_COINS                      = "change_coins";
const QString JsonKeys::BALANCE_DATOSHI                   = "balance_datoshi";
const QString JsonKeys::BALANCE_COINS                     = "balance_coins";
const QString JsonKeys::TS_CREATED                        = "ts_created";

const QString WalletStatus::NON_ACTIVE_KEY                = "non-Active";
const QString WalletStatus::ACTIVE_KEY                    = "Active";
const QString WalletStatus::INVALID_KEY                   = "Invalid";
const QString WalletStatus::NON_PROTECT_KEY               = "";

const QString CommonKeys::DEFAULT                         = "default";

// Network fee keys
const QString FeeKeys::NETWORK_FEE                        = "network_fee";
const QString FeeKeys::FEE_COINS                          = "fee_coins";
const QString FeeKeys::FEE_DATOSHI                        = "fee_datoshi";
const QString FeeKeys::FEE_TICKER                         = "fee_ticker";
const QString FeeKeys::FEE_ADDR                           = "fee_addr";

// Validator fee keys
const QString FeeKeys::VALIDATOR_FEE                      = "validator_fee";
const QString FeeKeys::MIN_FEE_COINS                      = "min_fee_coins";
const QString FeeKeys::MIN_FEE_DATOSHI                    = "min_fee_datoshi";
const QString FeeKeys::MAX_FEE_COINS                      = "max_fee_coins";
const QString FeeKeys::MAX_FEE_DATOSHI                    = "max_fee_datoshi";
const QString FeeKeys::AVERAGE_FEE_COINS                  = "average_fee_coins";
const QString FeeKeys::AVERAGE_FEE_DATOSHI                = "average_fee_datoshi";
const QString FeeKeys::MEDIAN_FEE_COINS                   = "median_fee_coins";
const QString FeeKeys::MEDIAN_FEE_DATOSHI                 = "median_fee_datoshi";

const QString HistoryKeys::POLL_VOTING                    = "Poll Create";
const QString HistoryKeys::POLL_VOTE                      = "Poll Vote";

// Shared Funds keys
const QString KeysParam::SIGNS_MINIMUM                    = "signs_minimum";
const QString KeysParam::PKEY_HASHES                      = "pkey_hashes";
const QString KeysParam::TAG                              = "tag";
const QString KeysParam::HASH_FORMAT                      = "H";
const QString KeysParam::LOCAL_ONLY                       = "local";

// SrvDex keys
const QString KeysParam::PAIR                             = "pair";
const QString KeysParam::SELLER                           = "seller";
const QString KeysParam::BUYER                            = "buyer";
const QString KeysParam::TOKEN                            = "token";
const QString KeysParam::DEPTH                            = "depth";
const QString KeysParam::BUCKET                           = "bucket";
const QString KeysParam::TO                               = "to";
const QString KeysParam::SIDE                             = "side";
const QString KeysParam::VERBOSE                          = "verbose";
const QString KeysParam::ORDERS                           = "orders";
const QString KeysParam::MIN_RATE                         = "min_rate";
const QString KeysParam::LIMIT                            = "limit";
const QString KeysParam::ORDER_HASH                       = "order";
const QString KeysParam::TIMEFRAME                        = "time_frame";
const QString KeysParam::MODE                             = "mode";
const QString KeysParam::VIEW                             = "view";

// Fill policy and advanced order settings
const QString KeysParam::FILL_POLICY                      = "fill_policy";
const QString KeysParam::MIN_FILL_VALUE                   = "min_fill_value";
const QString KeysParam::MIN_FILL_PCT                     = "min_fill_pct";
const QString KeysParam::LEFTOVER_ENABLED                 = "leftover_enabled";
const QString KeysParam::LEFTOVER_RATE                    = "leftover_rate";

// TxCond keys
const QString KeysParam::STATUS                           = "status";
const QString KeysParam::ACTION                           = "action";
const QString KeysParam::PKEY_CERT                        = "pkey_cert";
// Pagination keys
const QString KeysParam::OFFSET                           = "offset";

}

