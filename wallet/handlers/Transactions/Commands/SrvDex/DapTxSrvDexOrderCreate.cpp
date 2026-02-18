#include "DapTxSrvDexOrderCreate.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxSrvDexOrderCreate] "
#define WARNING qWarning() << "[DapTxSrvDexOrderCreate] "

DapTxSrvDexOrderCreate::DapTxSrvDexOrderCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexOrderCreate::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString rate       = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString fee        = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString currentNodeUrl = QString::fromStdString(m_opContext.nodeUrl);

    if (currentNodeUrl.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -nodeUrl (from OperationContext)");
    if (network.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -wallet address");
    if (tokenSell.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_sell");
    if (tokenBuy.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_buy");
    if (value.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -fee");
    if (rate.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -rate");

    // Build CLI command: srv_dex order create -net <net> -token_sell <ticker> -token_buy <ticker>
    //   -unsigned -addr <addr> -value <value> -rate <rate> -fee <fee>
    //   [-fill_policy AON|min|min_from_origin] [-min_fill_pct <0-100>] [-min_fill_value <amount>]
    QString command = QString("srv_dex order create -net %1 -token_sell %2 -token_buy %3"
                              " -unsigned -addr %4 -value %5 -rate %6 -fee %7")
        .arg(network, tokenSell, tokenBuy, walletAddr, value, rate, fee);

    // Optional fill policy parameters
    QString fillPolicy   = paramsMap.value(Dap::KeysParam::FILL_POLICY).toString();
    QString minFillValue = paramsMap.value(Dap::KeysParam::MIN_FILL_VALUE).toString();

    if (!fillPolicy.isEmpty() && fillPolicy != "any")
    {
        if (fillPolicy == "aon")
        {
            command += " -fill_policy AON";
        }
        else if (fillPolicy == "min")
        {
            command += " -fill_policy min";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_value %1").arg(minFillValue);
            }
        }
        else if (fillPolicy == "min_percent")
        {
            command += " -fill_policy min";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_pct %1").arg(minFillValue);
            }
        }
        else if (fillPolicy == "min_from_origin")
        {
            command += " -fill_policy min_from_origin";
            if (!minFillValue.isEmpty())
            {
                command += QString(" -min_fill_pct %1").arg(minFillValue);
            }
        }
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

    // Check for errors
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

REGISTER_COMMAND_WRITE(DapTxSrvDexOrderCreate, "exchange")
