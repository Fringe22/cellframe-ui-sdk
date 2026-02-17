#pragma once
#include <QString>

namespace Dap
{

    struct NodeMode
    {
        static const QString LOCAL_MODE;
        static const QString REMOTE_MODE;
        static const QString LIGHT_MODE;
    };

    struct CommandParamKeys
    {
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
        static const QString NODE_MODE_KEY;

        // Network
        static const QString NETWORK_NAME;
        static const QString NET;
        static const QString NETWORK_ADDRESS;
        static const QString CHAIN;
        static const QString NETWORK_LIST;
        static const QString NETWORK_ACTIVE_TYPE;

        static const QString NODE_URL;
        static const QString IS_NODE_WALLET;
        static const QString NODE_ADDR;
        // Wallet
        static const QString WALLET_NAME;
        static const QString WALLET_ADDRESS;
        static const QString WALLET_PATH;
        static const QString WALLET_PASSWORD;

        static const QString NEED_SIGN_KEY;

        // TX
        static const QString SUBTYPE;
        static const QString TYPE_TX;
        static const QString TYPE;
        static const QString PREV_HASH;
        static const QString OUT_PREV_IDX;
        static const QString ADDR_FROM;
        static const QString ADDR_TO;
        static const QString ADDRESSES_TO;
        static const QString ADDR;
        static const QString VALUE;
        static const QString AMOUNT;
        static const QString AMOUNT_LIST;
        static const QString AMOUNT_DATOSHI;
        static const QString FEE;
        static const QString FEE_DATOSHI;
        static const QString FEE_NET;
        static const QString FEE_NET_DATOSHI;
        static const QString FEE_NET_ADDR;
        static const QString FEE_NET_TIKER;
        static const QString TOKEN_TICKER;
        static const QString TOKEN_NAME;
        static const QString TOKEN_NATIVE;
        static const QString TOKEN_SELL;
        static const QString TOKEN_BUY;
        static const QString TOKEN_IN;

        static const QString TX_HASH;
        static const QString PR_HASH;
        static const QString CL_HASH;
        static const QString HASH;
        static const QString PKEY_HASH;
        static const QString SIGN;
        static const QString SIGNATURES;
        static const QString SIGN_TOTAL;
        static const QString SIGN_EMISSION;
        static const QString DECIMAL;
        static const QString WEB3;
        static const QString RESULT_ARRAY;
        static const QString WALLET_ADDRESSES;
        static const QString TOKEN_FROM;
        static const QString TOKEN_TO;

        static const QString PATH_WALLETS_FROM;
        static const QString PATH_WALLETS_TO;
        static const QString PATH_WALLET;
        static const QString PATH_LIST;
        static const QString CUSTOM_PATHS;

    static const QString CERT_TYPE;
    static const QString CERT_NAME;
    static const QString CERT_NAME_NEW;
    static const QString CERT_COMAND_NAMBER;
    static const QString PATH_CERT;
    static const QString PATH_CERT_DIST;
    static const QString SIGN_CERT;
    static const QString SEED;

        static const QString TIME_STAKING;
        static const QString REINVEST;
        static const QString STAKE_NO_BASE_FLAG;
        static const QString SRV_UID;
        static const QString UNIT;
        static const QString UNITS;
        static const QString CATEGORY_CERT;
        static const QString DIRECTION;
        static const QString PRICE_MAX;
        static const QString PRICE_MIN;
        static const QString EXPIRE;
        static const QString EXPIRES;
        static const QString EXT;
        static const QString REGION;
        static const QString CONTINENT;
        static const QString IP;
        static const QString JSON_ARRAY;
        static const QString JSON;
        static const QString PORT;
        static const QString DATE_SEC;
        static const QString DATA_PATH;
        static const QString TSD_ARRAY;
        static const QString PATH;
        static const QString STORAGE_KEY;

        static const QString QUESTION;
        static const QString VOTE_OPTIONS;
        static const QString MAX_VOTES_COUNT;
        static const QString DELEGATED_KEY_REQUIRED;
        static const QString VOTE_CHANGING_ALLOWED;
        static const QString OPTION_IDX;
        static const QString ID_QUEUE;
        static const QString ADD_PARAM;
        static const QString WEB3_METHOD;
        static const QString RATE;
        static const QString FROM;
        static const QString VALUE_MIN;
        static const QString VALUE_MAX;
        static const QString TAX;

        static const QString HASH_QUEUE_KEY;
        static const QString SELF_KEY;

        static const QString COMMAND_KEY;
        static const QString IS_CONSOLE_KEY;
        static const QString CONSOLE_MODE_KEY;
        static const QString TEST_EXPENSES;

        static const QString FLAG;
        static const QString TOTAL_SUPPLY;
        static const QString DOMAIN_NAME;
        static const QString DIRECTORY;

        // Shared Funds keys
        static const QString SIGNS_MINIMUM;
        static const QString PKEY_HASHES;
        static const QString TAG;
        static const QString HASH_FORMAT;
        static const QString LOCAL_ONLY;

        // SrvDex keys
        static const QString PAIR;
        static const QString SELLER;
        static const QString BUYER;
        static const QString TOKEN;
        static const QString DEPTH;
        static const QString BUCKET;
        static const QString TO;
        static const QString SIDE;
        static const QString VERBOSE;
        static const QString ORDERS;
        static const QString MIN_RATE;
        static const QString LIMIT;
        static const QString ORDER_HASH;
        static const QString TIMEFRAME;
        static const QString MODE;
        static const QString VIEW;
        
        // Fill policy and advanced order settings
        static const QString FILL_POLICY;
        static const QString MIN_FILL_VALUE;
        static const QString MIN_FILL_PCT;
        static const QString LEFTOVER_ENABLED;
        static const QString LEFTOVER_RATE;

        // TxCond keys
        static const QString STATUS;
        static const QString ACTION;
        static const QString PKEY_CERT;
        // Pagination keys
        static const QString OFFSET;
    };

    struct CategoryCert
    {
        static const QString PRIVATE;
        static const QString PUBLIC;
        static const QString USER_CERT;
    };

    struct TypeVersionKeys
    {
        static const QString GUI_VERSION;
        static const QString NODE_VERSION;
    };

    struct CertKeys
    {
        // Keys from GetCertificateListCommand
        static const QString FILE_NAME;
        static const QString COMPLETE_BASE_NAME;
        static const QString FILE_PATH;
        static const QString DIRECTORY;
        static const QString ACCESS_KEY_TYPE;

        // Keys from DumpCertificateCommand
        static const QString NAME;
        static const QString SIGNATURE;
        static const QString PRIVATE_KEY_SIZE;
        static const QString PUBLIC_KEY_SIZE;
        static const QString PUBLIC_KEY;
        static const QString META_SECTION_COUNT;
        static const QString SIGNATURE_CHAIN_SIZE;
        static const QString METADATA;

        // Metadata object keys
        static const QString METADATA_KEY;
        static const QString METADATA_TYPE;
        static const QString METADATA_LENGTH;
        static const QString METADATA_VALUE;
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
        static const QString NETWORKS;
        static const QString ADDRESS;
        static const QString TOKENS;
        static const QString TOKEN_NAME;
        static const QString BALANCE;
        static const QString DATOSHI;
        static const QString AVAILABLE_COINS;
        static const QString AVAILABLE_DATOSHI;
        static const QString PATH;
        static const QString STATUS;
        static const QString SIGNS;
        static const QString SIGN_DEPRICATED;

        static const QString RESULT_KEY;
        static const QString ERROR_KEY;
        static const QString ERRORS_AS_NODE_KEY;

        static const QString TX_HASH;
        static const QString SUCCESS;
        static const QString MESSAGE;
        static const QString LAST_VERSION;
        static const QString NUMBER_ERROR;

        // ========================================
        // Stake and Validator Keys
        // ========================================

        // Total stake information keys
        static const QString TOTAL_KEYS;
        static const QString TOTAL_WEIGHT_COINS;
        static const QString TOTAL_WEIGHT_STR;
        static const QString TOTAL_EFFECTIVE_WEIGHT_COINS;
        static const QString TOTAL_EFFECTIVE_WEIGHT;
        static const QString KEY_DELEGATING_MIN_VALUE;
        static const QString KEY_DELEGATING_MIN_VALUE_TICKER;
        static const QString EACH_VALIDATOR_MAX_RELATED_WEIGHT;

        // Individual stake key information
        static const QString PKEY_HASH;
        static const QString STAKE_VALUE;
        static const QString EFFECTIVE_VALUE;
        static const QString RELATED_WEIGHT;
        static const QString NODE_ADDR;
        static const QString NODE_IP;
        static const QString NODE_PORT;
        static const QString SOVEREIGN_ADDR;
        static const QString SOVEREIGN_TAX;
        static const QString ACTIVE;

        // Transaction history keys
        static const QString TX_CREATED;
        static const QString TOKEN_TICKER;
        static const QString FIRST_TRANSACTION;
        static const QString RET_CODE_STR;
        static const QString RET_CODE;
        static const QString ACTION;
        static const QString COINS;
        static const QString SIGNER_NODE_ADDR;
        static const QString SIGNING_ADDR;
        static const QString PUBLIC_KEY_HASH;
        static const QString SENDER_ADDR;
        static const QString SIGN_TYPE;

        // SrvStake check keys
        static const QString SRV_STAKE_AUTO_ONLINE;
        static const QString SRV_STAKE_AUTO_PROC;
        static const QString SRV_STAKE_AUTO_UPDATE;
        static const QString SRV_STAKE_DATA_SIGNED;
        static const QString SRV_STAKE_FOUND_CERT;
        static const QString SRV_STAKE_ORDER;
        static const QString SRV_STAKE_SIGN_CORRECT;
        static const QString SRV_STAKE_SUMMARY;
        static const QString SRV_STAKE_VERSION;

        // Block count keys
        static const QString BLOCKS_COUNT;

        // Block list keys
        static const QString BLOCK_LIST;
        static const QString BLOCK_NUMBER;
        static const QString TS_CREATE;
        static const QString TOTAL_BLOCKS;

        // Rewards keys
        static const QString VALIDATOR_ADDR;
        static const QString REWARD_COINS_TX_OUT;
        static const QString REWARD_VALUE_TX_OUT;
        static const QString REWARD_COINS_TOTAL;
        static const QString REWARD_VALUE_TOTAL;
        static const QString REWARD_LIST;

        // TxCond keys
        static const QString SRV_UID;
        static const QString TX_FIRST;
        static const QString TX_LAST;
        static const QString TOTAL_COUNT;
        static const QString OWNER_ADDR;
        static const QString OWNER_PKEY_HASH;
        static const QString TOKEN;

        // TxCond list extended keys
        static const QString COND_PKEY_HASH;
        static const QString TS_EXPIRES;
        static const QString TICKER;
        static const QString VALUE;

        // TxCond history keys
        static const QString HISTORY;
        static const QString TOTAL_ENTRIES;
        static const QString TOTAL_CHAIN_LENGTH;
        static const QString CHANGE_DATOSHI;
        static const QString CHANGE_COINS;
        static const QString BALANCE_DATOSHI;
        static const QString BALANCE_COINS;
        static const QString TS_CREATED;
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

    struct FeeKeys
    {
        // Network fee keys
        static const QString NETWORK_FEE;
        static const QString FEE_COINS;
        static const QString FEE_DATOSHI;
        static const QString FEE_TICKER;
        static const QString FEE_ADDR;

        // Validator fee keys
        static const QString VALIDATOR_FEE;
        static const QString MIN_FEE_COINS;
        static const QString MIN_FEE_DATOSHI;
        static const QString MAX_FEE_COINS;
        static const QString MAX_FEE_DATOSHI;
        static const QString AVERAGE_FEE_COINS;
        static const QString AVERAGE_FEE_DATOSHI;
        static const QString MEDIAN_FEE_COINS;
        static const QString MEDIAN_FEE_DATOSHI;
    };

    struct HistoryKeys
    {
        static const QString POLL_VOTING;
        static const QString POLL_VOTE;
    };

}
