#include "DapTxVoting.h"
#include "dap_chain_net_srv_voting.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxVoting] "
#define WARNING qWarning() << "[DapTxVoting] "

DapTxVoting::DapTxVoting(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

// VotingCreate: (net, walletName, question, voteOptions, expire, maxVotesCount, delegatedKeyRequired, voteChangingAllowed)
QByteArray DapTxVoting::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *l_question_str = NULL;        //-question
    const char *l_options_list_str = NULL;    //-options
    const char *l_voting_expire_str = NULL;   //-expire
    const char *l_max_votes_count_str = NULL; //-max_votes_count
    const char *l_fee_str = NULL;             //-fee
    const char *l_wallet_addr_str = NULL;     //-addr
    const char *l_net_str = NULL;             //-net
    const char *l_token_str = NULL;           //-token
    const char *l_url_str = NULL;             //-url
    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString ticker = paramsMap.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString question = paramsMap.value(Dap::KeysParam::QUESTION).toString();
    QString voteOptions = paramsMap.value(Dap::KeysParam::VOTE_OPTIONS).toString();
    QString expire = paramsMap.value(Dap::KeysParam::EXPIRE).toString();
    QString maxVotesCount = paramsMap.value(Dap::KeysParam::MAX_VOTES_COUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxVoting requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxVoting requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxVote requires parameter -wallet address");
    if (fee.isEmpty())
        return getError("DapTxVoting requires parameter -fee");
    if (question.isEmpty())
        return getError("DapTxVoting requires parameter -question");
    if (voteOptions.isEmpty())
        return getError("DapTxVoting requires parameter -voteOptions");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string questionStd = question.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string voteOptionsStd = voteOptions.toUtf8().constData();
    std::string expireStd = expire.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string maxVotesCountStd = maxVotesCount.toUtf8().constData();

    l_question_str = questionStd.c_str();
    l_options_list_str = voteOptionsStd.c_str();
    l_fee_str = feeStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_net_str = networkStd.c_str();
    l_token_str = tickerStd.c_str();
    l_url_str = urlStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    if (!expireStd.empty())
        l_voting_expire_str = expireStd.c_str();
    if (!maxVotesCountStd.empty())
        l_max_votes_count_str = maxVotesCountStd.c_str();

    bool l_is_delegated_key = paramsMap.contains(Dap::KeysParam::DELEGATED_KEY_REQUIRED);
    bool l_is_vote_changing_allowed = paramsMap.contains(Dap::KeysParam::VOTE_CHANGING_ALLOWED);

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_poll_create(l_net_id,
                                                               l_net_str,
                                                               l_native_ticker,
                                                               l_url_str,
                                                               l_port,
                                                               NULL,
                                                               l_question_str,
                                                               l_options_list_str,
                                                               l_voting_expire_str,
                                                               l_max_votes_count_str,
                                                               l_fee_str,
                                                               l_is_delegated_key,
                                                               l_is_vote_changing_allowed,
                                                               l_wallet_addr,
                                                               l_token_str);

    if (!l_json_obj)
    {
        return getError("Failed to create voting transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxVoting, "transaction")
