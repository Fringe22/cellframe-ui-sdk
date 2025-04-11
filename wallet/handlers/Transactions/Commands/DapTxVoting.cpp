#include "DapTxVoting.h"
#include "dap_chain_net_srv_voting.h"
#include "dap_chain_tx_compose.h"

#define DEBUG qDebug() << "[DapTxVoting] "
#define WARNING qWarning() << "[DapTxVoting] "

DapTxVoting::DapTxVoting(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

// VotingCreate: (net, walletName, question, voteOptions, expire, maxVotesCount, delegatedKeyRequired, voteChangingAllowed)
QByteArray DapTxVoting::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network                 = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString ticker                  = paramsMap.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    QString walletName              = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath              = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString question                = paramsMap.value(Dap::KeysParam::QUESTION).toString();
    QString voteOptions             = paramsMap.value(Dap::KeysParam::VOTE_OPTIONS).toString();
    QString expire                  = paramsMap.value(Dap::KeysParam::EXPIRE).toString();
    QString maxVotesCount           = paramsMap.value(Dap::KeysParam::MAX_VOTES_COUNT).toString();
    QString delegatedKeyRequired    = paramsMap.value(Dap::KeysParam::DELEGATED_KEY_REQUIRED).toString();
    QString voteChangingAllowed     = paramsMap.value(Dap::KeysParam::VOTE_CHANGING_ALLOWED).toString();
    QString fee                     = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl               = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty())     return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty())       return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty())    return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty())    return getError("xchange_create requires parameter -walletPath");
    if(fee.isEmpty())           return getError("xchange_create requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    int port = urlList[1].toInt();
    QString url = urlList[0];
    std::string urlString = url.toUtf8().constData();
    const char* lUrl = urlString.c_str();

    std::string networkString = network.toUtf8().constData();
    const char *lNetwork = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *lWalletName = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *lWalletPath = wPathString.c_str();

    std::string questionString = question.toUtf8().constData();
    const char *lQuestion = questionString.c_str();

    if(strlen(lQuestion) > DAP_CHAIN_DATUM_TX_VOTING_QUESTION_MAX_LENGTH)
    {
        return getError(QString("The question must contain no more than %1 characters").arg(question));
    }

    std::string voteOptionsString = voteOptions.toUtf8().constData();
    const char *voteOptionsStr = voteOptionsString.c_str();

    dap_list_t *lOptionsList = dap_get_options_list_from_str(voteOptionsStr);
    if(!lOptionsList || dap_list_length(lOptionsList) < 2) return getError("Number of options must be 2 or greater.");

    if(dap_list_length(lOptionsList)>DAP_CHAIN_DATUM_TX_VOTING_OPTION_MAX_COUNT)
    {
        return getError(QString("The voting can contain no more than %1 options").arg(DAP_CHAIN_DATUM_TX_VOTING_OPTION_MAX_COUNT));
    }

    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    const char* lVotingExpireStr = NULL;
    if(!expire.isEmpty())
    {
        std::string expireStr = expire.toUtf8().constData();
        lVotingExpireStr = expireStr.c_str();
    }

    dap_time_t lTimeExpire = 0;
    if(lVotingExpireStr)
        lTimeExpire = dap_time_from_str_rfc822(lVotingExpireStr);
    if(lVotingExpireStr && !lTimeExpire) return getError("Wrong time format. -expire parameter must be in format \"Day Month Year HH:MM:SS Timezone\" e.g. \"19 August 2024 22:00:00 +00\"");

    uint64_t lMaxCount = 0;
    if(!maxVotesCount.isEmpty())
    {
        std::string maxVotesCountString = maxVotesCount.toUtf8().constData();
        const char *lMaxVotesCount= maxVotesCountString.c_str();
        lMaxCount = strtoul(lMaxVotesCount, NULL, 10);
    }
    bool lIsDelegatedKey = !delegatedKeyRequired.isEmpty();
    bool lIsVoteChangingAllowed = !voteChangingAllowed.isEmpty();

    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));

    std::string tickerString = ticker.toUtf8().constData();
    const char *lTicker = tickerString.c_str();
    {
        char requestData[512];
        snprintf(requestData, sizeof(requestData),
                 "{\"method\": \"ledger\",\"params\": [\"ledger;list;coins;-net;%s\"],\"id\": \"2\"}", lNetwork);
        json_object *lJsonCoins = dap_request_command_to_rpc(requestData, lNetwork, lUrl, port);

        if(!lJsonCoins) return getError("Couldn't get information about tokens.");

        if (!check_token_in_ledger(lJsonCoins, lTicker)) return getError(QString("Error: Invalid token %1").arg(ticker));

        json_object_put(lJsonCoins);
    }

    dap_chain_datum_tx_t* l_tx = dap_chain_net_vote_create_compose(lQuestion, lOptionsList, lTimeExpire, lMaxCount,
                                                                   lFee, lIsDelegatedKey, lIsVoteChangingAllowed,
                                                                   lWallet, lNetwork, lTicker, lUrl, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    dap_list_free(lOptionsList);
    dap_chain_datum_tx_delete(l_tx);
    dap_chain_wallet_close(lWallet);

    return result;
}
