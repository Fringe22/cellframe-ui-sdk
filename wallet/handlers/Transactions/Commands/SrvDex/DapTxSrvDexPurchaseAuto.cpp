#include "DapTxSrvDexPurchaseAuto.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxSrvDexPurchaseAuto] "
#define WARNING qWarning() << "[DapTxSrvDexPurchaseAuto] "

DapTxSrvDexPurchaseAuto::DapTxSrvDexPurchaseAuto(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexPurchaseAuto::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    QString network    = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString tokenSell  = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy   = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString value      = paramsMap.value(Dap::KeysParam::VALUE).toString();
    QString currentNodeUrl = QString::fromStdString(m_opContext.nodeUrl);

    // Optional parameters
    QString unit           = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString minRate        = paramsMap.value(Dap::KeysParam::MIN_RATE).toString();
    QString fee            = paramsMap.value(Dap::KeysParam::FEE).toString();
    bool createLeftover    = paramsMap.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool();
    QString leftoverRate   = paramsMap.value(Dap::KeysParam::LEFTOVER_RATE).toString();

    if (currentNodeUrl.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -nodeUrl (from OperationContext)");
    if (network.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -wallet address");
    if (tokenSell.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_sell");
    if (tokenBuy.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_buy");
    if (value.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -value");

    // Build CLI command: srv_dex purchase_auto -net <net> -token_sell <ticker> -token_buy <ticker>
    //   -unsigned -addr <addr> -value <value>
    //   [-fee <fee>] [-unit sell|buy] [-min_rate <r>] [-create_leftover_order] [-leftover_rate <rate>]
    QString command = QString("srv_dex purchase_auto -net %1 -token_sell %2 -token_buy %3"
                              " -unsigned -addr %4 -value %5")
        .arg(network, tokenSell, tokenBuy, walletAddr, value);

    if (!fee.isEmpty())
    {
        command += QString(" -fee %1").arg(fee);
    }
    if (!unit.isEmpty())
    {
        command += QString(" -unit %1").arg(unit);
    }
    if (!minRate.isEmpty())
    {
        command += QString(" -min_rate %1").arg(minRate);
    }
    if (createLeftover)
    {
        command += " -create_leftover_order";
    }
    if (!leftoverRate.isEmpty())
    {
        command += QString(" -leftover_rate %1").arg(leftoverRate);
    }

    DEBUG << "Sending CLI command:" << command;

    // Execute CLI request to node
    std::string response = cellframe_node::getCellframeNodeInterface(
        currentNodeUrl.toStdString())->nodeCommand(command.toStdString(), true);
    QByteArray responseBytes = QByteArray::fromStdString(response);

    // Parse JSON response
    QJsonParseError parseError;
    QJsonDocument responseDoc = QJsonDocument::fromJson(responseBytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !responseDoc.isObject())
    {
        return getError(QString("Failed to parse node response: %1").arg(parseError.errorString()));
    }

    QJsonObject responseObj = responseDoc.object();

    // Check for errors at top level
    if (responseObj.contains("errors"))
    {
        QJsonArray errorsArray = responseObj.value("errors").toArray();
        if (!errorsArray.isEmpty())
        {
            QJsonObject errorObj = errorsArray.first().toObject();
            QString errorMsg = errorObj.value("message").toString();
            return getError(errorMsg.isEmpty() ? "Unknown node error" : errorMsg);
        }
    }

    QJsonArray resultArray = responseObj.value("result").toArray();
    if (resultArray.isEmpty())
    {
        return getError("Empty result from node");
    }

    QJsonObject resultObj = resultArray.first().toObject();

    // Check for errors inside result
    if (resultObj.contains("errors"))
    {
        QJsonArray errorsArray = resultObj.value("errors").toArray();
        if (!errorsArray.isEmpty())
        {
            QJsonObject errorObj = errorsArray.first().toObject();
            QString errorMsg = errorObj.value("message").toString();
            return getError(errorMsg.isEmpty() ? "Unknown node error" : errorMsg);
        }
    }

    // Extract tx field
    if (!resultObj.contains("tx"))
    {
        return getError("No 'tx' field in node response");
    }

    QJsonValue txValue = resultObj.value("tx");
    QJsonDocument txDoc;
    if (txValue.isObject())
    {
        txDoc = QJsonDocument(txValue.toObject());
    }
    else if (txValue.isString())
    {
        txDoc = QJsonDocument::fromJson(txValue.toString().toUtf8());
    }
    else
    {
        return getError("Unexpected 'tx' field format in node response");
    }

    if (txDoc.isNull())
    {
        return getError("Failed to parse 'tx' field from node response");
    }

    return txDoc.toJson(QJsonDocument::Compact);
}

REGISTER_COMMAND_WRITE(DapTxSrvDexPurchaseAuto, "exchange")
