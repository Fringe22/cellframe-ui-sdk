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

    QByteArray result;

    return result;
}
