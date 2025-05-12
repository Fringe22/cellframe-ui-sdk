#include "DapTxCreate.h"
#include "dap_common.h"
#include <string>
#include "dap_chain_tx_compose.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxCreate] "
#define WARNING qWarning() << "[DapTxCreate] "

DapTxCreate::DapTxCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{}

QByteArray DapTxCreate::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *addr_base58_to = NULL;
    const char *l_val = NULL;
    const char * l_from_wallet_name = NULL;
    const char * l_token_ticker = NULL;
    const char * l_net_name = NULL;
    const char * l_chain_name = NULL;
    const char * l_url_str = NULL;
    const char * l_wallet_path = NULL;
    const char * l_fee_str = NULL;
    uint16_t l_port = 0;


    QVariantMap paramsMap = data.toMap();
    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();

    QString addrTo          = paramsMap.value(Dap::KeysParam::ADDR_TO).toString();
    QStringList addressesTo = paramsMap.value(Dap::KeysParam::ADDRESSES_TO).toStringList();

    QString amount          = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QStringList amountList  = paramsMap.value(Dap::KeysParam::AMOUNT_LIST).toStringList();

    QString ticker          = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();

    QString sourceUrl             = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty()) return getError("DapTxCreate requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("DapTxCreate requires parameter -network");
    if(walletName.isEmpty()) return getError("DapTxCreate requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("DapTxCreate requires parameter -walletPath");
    if(ticker.isEmpty()) return getError("DapTxCreate requires parameter -ticker");
    if(fee.isEmpty()) return getError("DapTxCreate requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    auto getStringTo = [](const QString& str, const QStringList& list) -> QString
    {
        QString result;
        if(!str.isEmpty())
        {
            result = str;
        }
        else if(!list.isEmpty())
        {
            int count = 0;
            for(const auto& item: list)
            {
                if(!item.isEmpty())
                {
                    if(count != 0)
                    {
                        result.append(',');
                    }
                    result.append(item);
                }
            }
        }
        return result;
    };
    QString addrListTo = getStringTo(addrTo, addressesTo);
    QString valTo = getStringTo(amount, amountList);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string addrListToStd = addrListTo.toUtf8().constData();
    std::string valToStd = valTo.toUtf8().constData();

    addr_base58_to = addrListToStd.c_str();
    l_val = valToStd.c_str();
    l_from_wallet_name = walletNameStd.c_str();
    l_token_ticker = tickerStd.c_str();
    l_net_name = networkStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_path = walletPathStd.c_str();
    l_fee_str = feeStd.c_str();

    json_object* l_json_obj = dap_tx_create_compose(l_net_name, l_token_ticker, l_val, l_fee_str, addr_base58_to, l_from_wallet_name, l_wallet_path, NULL, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxCreate> reg("DapTxCreate");
