#pragma once

#include "DapAbstractCommand.h"

class DapVoitingDumpCommand : public DapAbstractCommand
{
public:
    explicit DapVoitingDumpCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    static constexpr const char* HASH_NODE_KEY = "poll_tx";
    static constexpr const char* RESULTS_NODE_KEY = "results";
    static constexpr const char* QUESTION_NODE_KEY = "question";

    static constexpr const char* OPTION_ID_NODE_KEY = "option_id";
    static constexpr const char* VOTE_TX_NODE_KEY = "option_text";
    static constexpr const char* VOTING_POWER_NODE_KEY = "votes_count";
    static constexpr const char* VOTE_SHARE_NODE_KEY = "votes_percent";
    static constexpr const char* VOTE_SUM_NODE_KEY = "votes_sum";
    static constexpr const char* VOTE_SUM_DATOSHI_NODE_KEY = "votes_sum_datoshi";
    static constexpr const char* VOTE_SUM_WEIGHT_NODE_KEY = "votes_sum_weight";

    static constexpr const char* VOTES_COUNT_NODE_KEY = "votes_count";
    static constexpr const char* TOTAL_SUM_NODE_KEY = "total_sum";
    static constexpr const char* TOTAL_SUM_DATOSHI_NODE_KEY = "total_sum_datoshi";
    static constexpr const char* TOKEN_NODE_KEY = "token";

    static constexpr const char* HASH_KEY = "hash";
    static constexpr const char* QUESTION_KEY = "question";
    static constexpr const char* MESSAGE_KEY = "message";

    static constexpr const char* MUMBER_KEY = "number";
    static constexpr const char* OPTION_KEY = "option";
    static constexpr const char* COUNT_KEY = "count";
    static constexpr const char* PERCENT_KEY = "percent";
    static constexpr const char* VOTES_KEY = "votes";
    static constexpr const char* COIN_KEY = "coin";
    static constexpr const char* DATOSHI_KEY = "datoshi";
    static constexpr const char* WEIGHT_KEY = "weight";

    static constexpr const char* OPTIONS_KEY = "options";
    static constexpr const char* TOTAL_NAMBER_KEY = "totalNamber";
    static constexpr const char* TOTAL_COINS_KEY = "totalCoins";
    static constexpr const char* TOTAL_DATOSHI_KEY = "totalDatoshi";
    static constexpr const char* TOKEN_KEY = "token";
};
