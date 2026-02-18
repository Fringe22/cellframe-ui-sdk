#pragma once

namespace Dap
{

    struct NodeMode
    {
        static constexpr const char* LOCAL_MODE  = "local";
        static constexpr const char* REMOTE_MODE = "remote";
        static constexpr const char* LIGHT_MODE  = "superLight";
    };

    struct CommandParamKeys
    {
        static constexpr const char* RESULT_KEY       = "result";
        static constexpr const char* COMMAND_KEY      = "command";
        static constexpr const char* DATA_KEY         = "data";
        static constexpr const char* WALLET_ADDRESS_KEY = "wallet_address";
        static constexpr const char* NETWORK_KEY      = "network";
        static constexpr const char* WALLET_NAME_KEY  = "wallet";
        static constexpr const char* LIMIT_KEY        = "limit";
        static constexpr const char* OFFSET_KEY       = "offset";
        static constexpr const char* NET_FEE_INFO_KEY = "net_fee_info";
    };

    struct KeysParam
    {
        static constexpr const char* NODE_MODE_KEY       = "nodeMode";

        // Network
        static constexpr const char* NETWORK_NAME        = "network";
        static constexpr const char* NET                 = "net";
        static constexpr const char* NETWORK_ADDRESS     = "network_address";
        static constexpr const char* CHAIN               = "chain";
        static constexpr const char* NETWORK_LIST        = "network_list";
        static constexpr const char* NETWORK_ACTIVE_TYPE = "network_active_type";

        static constexpr const char* NODE_URL            = "nodeUrl";
        static constexpr const char* IS_NODE_WALLET      = "isNodeWallet";
        static constexpr const char* NODE_ADDR           = "nodeAddr";
        // Wallet
        static constexpr const char* WALLET_NAME         = "wallet";
        static constexpr const char* WALLET_ADDRESS      = "wallet_address";
        static constexpr const char* WALLET_PATH         = "wallet_path";
        static constexpr const char* WALLET_PASSWORD     = "wallet_password";

        static constexpr const char* NEED_SIGN_KEY       = "isNeedSign";

        // TX
        static constexpr const char* SUBTYPE             = "subtype";
        static constexpr const char* TYPE_TX             = "type";
        static constexpr const char* TYPE                = "type";
        static constexpr const char* PREV_HASH           = "prev_hash";
        static constexpr const char* OUT_PREV_IDX        = "out_prev_idx";
        static constexpr const char* ADDR_FROM           = "addr_from";
        static constexpr const char* ADDR_TO             = "addr_to";
        static constexpr const char* ADDRESSES_TO        = "addresses_to";
        static constexpr const char* ADDR                = "addr";
        static constexpr const char* VALUE               = "value";
        static constexpr const char* AMOUNT              = "amount";
        static constexpr const char* AMOUNT_LIST         = "amountList";
        static constexpr const char* AMOUNT_DATOSHI      = "amount_datoshi";
        static constexpr const char* FEE                 = "fee";
        static constexpr const char* FEE_DATOSHI         = "fee_datoshi";
        static constexpr const char* FEE_NET             = "fee_net";
        static constexpr const char* FEE_NET_DATOSHI     = "fee_net_datoshi";
        static constexpr const char* FEE_NET_ADDR        = "fee_net_addr";
        static constexpr const char* FEE_NET_TIKER       = "fee_net_tiker";
        static constexpr const char* TOKEN_TICKER        = "token";
        static constexpr const char* TOKEN_NAME          = "token_name";
        static constexpr const char* TOKEN_NATIVE        = "token_native";
        static constexpr const char* TOKEN_SELL          = "token_sell";
        static constexpr const char* TOKEN_BUY           = "token_buy";
        static constexpr const char* TOKEN_IN            = "tokenIn";

        static constexpr const char* TX_HASH             = "tx_hash";
        static constexpr const char* PR_HASH             = "pr_hash";
        static constexpr const char* CL_HASH             = "cl_hash";
        static constexpr const char* HASH                = "hash";
        static constexpr const char* PKEY_HASH           = "pkey_hash";
        static constexpr const char* SIGN                = "sign";
        static constexpr const char* SIGNATURES          = "signatures";
        static constexpr const char* SIGN_TOTAL          = "signTotal";
        static constexpr const char* SIGN_EMISSION       = "signEmission";
        static constexpr const char* DECIMAL             = "decimal";
        static constexpr const char* WEB3               = "web3";
        static constexpr const char* RESULT_ARRAY        = "result_array";
        static constexpr const char* WALLET_ADDRESSES    = "walletAddreses";
        static constexpr const char* TOKEN_FROM          = "tokenFrom";
        static constexpr const char* TOKEN_TO            = "tokenTo";

        static constexpr const char* PATH_WALLETS_FROM   = "pathWalletsFrom";
        static constexpr const char* PATH_WALLETS_TO     = "pathWalletsTo";
        static constexpr const char* PATH_WALLET         = "pathWallet";
        static constexpr const char* PATH_LIST           = "pathList";
        static constexpr const char* CUSTOM_PATHS        = "customPaths";

        static constexpr const char* CERT_TYPE           = "certType";
        static constexpr const char* CERT_NAME           = "certName";
        static constexpr const char* CERT_NAME_NEW       = "newCertName";
        static constexpr const char* CERT_COMAND_NAMBER  = "certCommandNumber";
        static constexpr const char* PATH_CERT           = "pathCert";
        static constexpr const char* PATH_CERT_DIST      = "distPathCert";
        static constexpr const char* SIGN_CERT           = "signCert";
        static constexpr const char* SEED                = "seed";

        static constexpr const char* TIME_STAKING        = "timeStaking";
        static constexpr const char* REINVEST            = "reinvest";
        static constexpr const char* STAKE_NO_BASE_FLAG  = "stakeNoBaseFlag";
        static constexpr const char* SRV_UID             = "srv_uid";
        static constexpr const char* UNIT                = "unit";
        static constexpr const char* UNITS               = "units";
        static constexpr const char* CATEGORY_CERT       = "categoryCert";
        static constexpr const char* DIRECTION           = "direction";
        static constexpr const char* PRICE_MAX           = "price_max";
        static constexpr const char* PRICE_MIN           = "price_min";
        static constexpr const char* EXPIRE              = "expire";
        static constexpr const char* EXPIRES             = "expires";
        static constexpr const char* EXT                 = "ext";
        static constexpr const char* REGION              = "region";
        static constexpr const char* CONTINENT           = "continent";
        static constexpr const char* IP                  = "ip";
        static constexpr const char* JSON_ARRAY          = "jsonArray";
        static constexpr const char* JSON                = "json";
        static constexpr const char* PORT                = "port";
        static constexpr const char* DATE_SEC            = "date_to_secs";
        static constexpr const char* DATA_PATH           = "dataPath";
        static constexpr const char* TSD_ARRAY           = "tsdArray";
        static constexpr const char* PATH                = "filePath";
        static constexpr const char* STORAGE_KEY         = "storegeKey";

        static constexpr const char* QUESTION                = "question";
        static constexpr const char* VOTE_OPTIONS            = "voteOptions";
        static constexpr const char* MAX_VOTES_COUNT         = "maxVotesCount";
        static constexpr const char* DELEGATED_KEY_REQUIRED  = "delegatedKeyRequired";
        static constexpr const char* VOTE_CHANGING_ALLOWED   = "voteChangingAllowed";
        static constexpr const char* OPTION_IDX              = "optionIdx";
        static constexpr const char* ID_QUEUE                = "idQueue";
        static constexpr const char* ADD_PARAM               = "addParam";
        static constexpr const char* WEB3_METHOD             = "method";
        static constexpr const char* RATE                    = "rate";
        static constexpr const char* FROM                    = "from";
        static constexpr const char* VALUE_MIN               = "valueMin";
        static constexpr const char* VALUE_MAX               = "valueMax";
        static constexpr const char* TAX                     = "tax";

        static constexpr const char* HASH_QUEUE_KEY          = "queueHash";
        static constexpr const char* SELF_KEY                = "self";

        static constexpr const char* COMMAND_KEY             = "commandKey";
        static constexpr const char* IS_CONSOLE_KEY          = "isConsole";
        static constexpr const char* CONSOLE_MODE_KEY        = "consoleMode";
        static constexpr const char* TEST_EXPENSES           = "testExpenses";

        static constexpr const char* FLAG                    = "flag";
        static constexpr const char* TOTAL_SUPPLY            = "totalSupply";
        static constexpr const char* DOMAIN_NAME             = "domain_name";
        static constexpr const char* DIRECTORY               = "directory";

        // Shared Funds keys
        static constexpr const char* SIGNS_MINIMUM           = "signs_minimum";
        static constexpr const char* PKEY_HASHES             = "pkey_hashes";
        static constexpr const char* TAG                     = "tag";
        static constexpr const char* HASH_FORMAT             = "H";
        static constexpr const char* LOCAL_ONLY              = "local";

        // SrvDex keys
        static constexpr const char* PAIR                    = "pair";
        static constexpr const char* SELLER                  = "seller";
        static constexpr const char* BUYER                   = "buyer";
        static constexpr const char* TOKEN                   = "token";
        static constexpr const char* DEPTH                   = "depth";
        static constexpr const char* BUCKET                  = "bucket";
        static constexpr const char* TO                      = "to";
        static constexpr const char* SIDE                    = "side";
        static constexpr const char* VERBOSE                 = "verbose";
        static constexpr const char* ORDERS                  = "orders";
        static constexpr const char* MIN_RATE                = "min_rate";
        static constexpr const char* LIMIT                   = "limit";
        static constexpr const char* ORDER_HASH              = "order";
        static constexpr const char* TIMEFRAME               = "time_frame";
        static constexpr const char* MODE                    = "mode";
        static constexpr const char* VIEW                    = "view";

        // Fill policy and advanced order settings
        static constexpr const char* FILL_POLICY             = "fill_policy";
        static constexpr const char* MIN_FILL_VALUE          = "min_fill_value";
        static constexpr const char* MIN_FILL_PCT            = "min_fill_pct";
        static constexpr const char* LEFTOVER_ENABLED        = "leftover_enabled";
        static constexpr const char* LEFTOVER_RATE           = "leftover_rate";

        // TxCond keys
        static constexpr const char* STATUS                  = "status";
        static constexpr const char* ACTION                  = "action";
        static constexpr const char* PKEY_CERT               = "pkey_cert";
        // Pagination keys
        static constexpr const char* OFFSET                  = "offset";
    };

    struct CategoryCert
    {
        static constexpr const char* PRIVATE   = "private";
        static constexpr const char* PUBLIC    = "public";
        static constexpr const char* USER_CERT = "user";
    };

    struct TypeVersionKeys
    {
        static constexpr const char* GUI_VERSION  = "version";
        static constexpr const char* NODE_VERSION = "version node";
    };

    struct CertKeys
    {
        // Keys from GetCertificateListCommand
        static constexpr const char* FILE_NAME            = "fileName";
        static constexpr const char* COMPLETE_BASE_NAME   = "completeBaseName";
        static constexpr const char* FILE_PATH            = "filePath";
        static constexpr const char* DIRECTORY            = "directory";
        static constexpr const char* ACCESS_KEY_TYPE      = "accessKeyType";

        // Keys from DumpCertificateCommand
        static constexpr const char* NAME                 = "name";
        static constexpr const char* SIGNATURE            = "signature";
        static constexpr const char* PRIVATE_KEY_SIZE     = "privateKeySize";
        static constexpr const char* PUBLIC_KEY_SIZE      = "publicKeySize";
        static constexpr const char* PUBLIC_KEY           = "publicKey";
        static constexpr const char* META_SECTION_COUNT   = "metaSectionCount";
        static constexpr const char* SIGNATURE_CHAIN_SIZE = "signatureChainSize";
        static constexpr const char* METADATA             = "metadata";

        // Metadata object keys
        static constexpr const char* METADATA_KEY         = "key";
        static constexpr const char* METADATA_TYPE        = "type";
        static constexpr const char* METADATA_LENGTH      = "length";
        static constexpr const char* METADATA_VALUE       = "value";
    };

    struct JsonKeys
    {
        static constexpr const char* WALLET_NAME       = "walletName";
        static constexpr const char* WALLET_ADDRESS    = "walletAddress";
        static constexpr const char* NETWORK_NAME      = "networkName";
        static constexpr const char* PASSWORD          = "password";
        static constexpr const char* TTL               = "ttl";
        static constexpr const char* NAME              = "name";
        static constexpr const char* NETWORK           = "network";
        static constexpr const char* NETWORKS          = "networks";
        static constexpr const char* ADDRESS           = "address";
        static constexpr const char* TOKENS            = "tokens";
        static constexpr const char* TOKEN_NAME        = "tokenName";
        static constexpr const char* BALANCE           = "balance";
        static constexpr const char* DATOSHI           = "datoshi";
        static constexpr const char* AVAILABLE_COINS   = "availableCoins";
        static constexpr const char* AVAILABLE_DATOSHI = "availableDatoshi";
        static constexpr const char* PATH              = "path";
        static constexpr const char* STATUS            = "status";
        static constexpr const char* SIGNS             = "signs";
        static constexpr const char* SIGN_DEPRICATED   = "signDeprecated";

        static constexpr const char* RESULT_KEY        = "result";
        static constexpr const char* ERROR_KEY         = "error";
        static constexpr const char* ERRORS_AS_NODE_KEY = "errors";

        static constexpr const char* TX_HASH           = "tx_hash";
        static constexpr const char* SUCCESS           = "success";
        static constexpr const char* MESSAGE           = "message_key";
        static constexpr const char* LAST_VERSION      = "last_version";
        static constexpr const char* NUMBER_ERROR      = "number_error";

        // Stake and Validator Keys
        static constexpr const char* TOTAL_KEYS                        = "total keys";
        static constexpr const char* TOTAL_WEIGHT_COINS                = "total weight coins";
        static constexpr const char* TOTAL_WEIGHT_STR                  = "total weight str";
        static constexpr const char* TOTAL_EFFECTIVE_WEIGHT_COINS      = "total effective weight coins";
        static constexpr const char* TOTAL_EFFECTIVE_WEIGHT            = "total effective weight";
        static constexpr const char* KEY_DELEGATING_MIN_VALUE          = "key delegating min value";
        static constexpr const char* KEY_DELEGATING_MIN_VALUE_TICKER   = "key delegating min value ticker";
        static constexpr const char* EACH_VALIDATOR_MAX_RELATED_WEIGHT = "each validator max related weight";

        // Individual stake key information
        static constexpr const char* PKEY_HASH         = "pKey hash";
        static constexpr const char* STAKE_VALUE       = "stake value";
        static constexpr const char* EFFECTIVE_VALUE   = "effective value";
        static constexpr const char* RELATED_WEIGHT    = "related weight";
        static constexpr const char* NODE_ADDR         = "node addr";
        static constexpr const char* NODE_IP           = "nodeIp";
        static constexpr const char* NODE_PORT         = "nodePort";
        static constexpr const char* SOVEREIGN_ADDR    = "sovereign addr";
        static constexpr const char* SOVEREIGN_TAX     = "sovereign tax";
        static constexpr const char* ACTIVE            = "active";

        // Transaction history keys
        static constexpr const char* TX_CREATED        = "tx_created";
        static constexpr const char* TOKEN_TICKER      = "token_ticker";
        static constexpr const char* FIRST_TRANSACTION = "first_transaction";
        static constexpr const char* RET_CODE_STR      = "ret_code_str";
        static constexpr const char* RET_CODE          = "ret_code";
        static constexpr const char* ACTION            = "action";
        static constexpr const char* COINS             = "coins";
        static constexpr const char* SIGNER_NODE_ADDR  = "signer_node_addr";
        static constexpr const char* SIGNING_ADDR      = "signing_addr";
        static constexpr const char* PUBLIC_KEY_HASH   = "public_key_hash";
        static constexpr const char* SENDER_ADDR       = "sender_addr";
        static constexpr const char* SIGN_TYPE         = "sign_type";

        // SrvStake check keys
        static constexpr const char* SRV_STAKE_AUTO_ONLINE  = "auto_online";
        static constexpr const char* SRV_STAKE_AUTO_PROC    = "auto_proc";
        static constexpr const char* SRV_STAKE_AUTO_UPDATE  = "auto_update";
        static constexpr const char* SRV_STAKE_DATA_SIGNED  = "data_signed";
        static constexpr const char* SRV_STAKE_FOUND_CERT   = "found_cert";
        static constexpr const char* SRV_STAKE_ORDER        = "order";
        static constexpr const char* SRV_STAKE_SIGN_CORRECT = "sign_correct";
        static constexpr const char* SRV_STAKE_SUMMARY      = "summary";
        static constexpr const char* SRV_STAKE_VERSION      = "version";

        // Block count keys
        static constexpr const char* BLOCKS_COUNT      = "blocksCount";

        // Block list keys
        static constexpr const char* BLOCK_LIST        = "blockList";
        static constexpr const char* BLOCK_NUMBER      = "block_number";
        static constexpr const char* TS_CREATE         = "ts_create";
        static constexpr const char* TOTAL_BLOCKS      = "totalBlocks";

        // Rewards keys
        static constexpr const char* VALIDATOR_ADDR        = "validator_addr";
        static constexpr const char* REWARD_COINS_TX_OUT   = "reward_coins_tx_out";
        static constexpr const char* REWARD_VALUE_TX_OUT   = "reward_value_tx_out";
        static constexpr const char* REWARD_COINS_TOTAL    = "reward_coins_total";
        static constexpr const char* REWARD_VALUE_TOTAL    = "reward_value_total";
        static constexpr const char* REWARD_LIST           = "reward_list";

        // TxCond keys
        static constexpr const char* SRV_UID           = "srv_uid";
        static constexpr const char* TX_FIRST          = "tx_first";
        static constexpr const char* TX_LAST           = "tx_last";
        static constexpr const char* TOTAL_COUNT       = "total_count";
        static constexpr const char* OWNER_ADDR        = "owner_addr";
        static constexpr const char* OWNER_PKEY_HASH   = "owner_pkey_hash";
        static constexpr const char* TOKEN             = "token";

        // TxCond list extended keys
        static constexpr const char* COND_PKEY_HASH    = "cond_pkey_hash";
        static constexpr const char* TS_EXPIRES        = "ts_expires";
        static constexpr const char* TICKER            = "ticker";
        static constexpr const char* VALUE             = "value";

        // TxCond history keys
        static constexpr const char* HISTORY           = "history";
        static constexpr const char* TOTAL_ENTRIES     = "total_entries";
        static constexpr const char* TOTAL_CHAIN_LENGTH = "total_chain_length";
        static constexpr const char* CHANGE_DATOSHI    = "change_datoshi";
        static constexpr const char* CHANGE_COINS      = "change_coins";
        static constexpr const char* BALANCE_DATOSHI   = "balance_datoshi";
        static constexpr const char* BALANCE_COINS     = "balance_coins";
        static constexpr const char* TS_CREATED        = "ts_created";
    };

    struct WalletStatus
    {
        static constexpr const char* NON_ACTIVE_KEY  = "non-Active";
        static constexpr const char* ACTIVE_KEY      = "Active";
        static constexpr const char* INVALID_KEY     = "Invalid";
        static constexpr const char* NON_PROTECT_KEY = "";
    };

    struct CommonKeys
    {
        static constexpr const char* DEFAULT = "default";
    };

    struct FeeKeys
    {
        // Network fee keys
        static constexpr const char* NETWORK_FEE        = "network_fee";
        static constexpr const char* FEE_COINS          = "fee_coins";
        static constexpr const char* FEE_DATOSHI        = "fee_datoshi";
        static constexpr const char* FEE_TICKER         = "fee_ticker";
        static constexpr const char* FEE_ADDR           = "fee_addr";

        // Validator fee keys
        static constexpr const char* VALIDATOR_FEE      = "validator_fee";
        static constexpr const char* MIN_FEE_COINS      = "min_fee_coins";
        static constexpr const char* MIN_FEE_DATOSHI    = "min_fee_datoshi";
        static constexpr const char* MAX_FEE_COINS      = "max_fee_coins";
        static constexpr const char* MAX_FEE_DATOSHI    = "max_fee_datoshi";
        static constexpr const char* AVERAGE_FEE_COINS  = "average_fee_coins";
        static constexpr const char* AVERAGE_FEE_DATOSHI = "average_fee_datoshi";
        static constexpr const char* MEDIAN_FEE_COINS   = "median_fee_coins";
        static constexpr const char* MEDIAN_FEE_DATOSHI = "median_fee_datoshi";
    };

    struct HistoryKeys
    {
        static constexpr const char* POLL_VOTING = "Poll Create";
        static constexpr const char* POLL_VOTE   = "Poll Vote";
    };

}
