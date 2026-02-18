#include "DapTxSrvDexCancelAll.h"
#include "CellframeNode.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxSrvDexCancelAll] "
#define WARNING qWarning() << "[DapTxSrvDexCancelAll] "

DapTxSrvDexCancelAll::DapTxSrvDexCancelAll(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexCancelAll::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString seller     = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString pair       = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString fee        = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString side       = paramsMap.value(Dap::KeysParam::SIDE).toString();
    QString currentNodeUrl = QString::fromStdString(m_opContext.nodeUrl);

    // Optional parameters
    QString limit = paramsMap.value(Dap::KeysParam::LIMIT).toString();

    if (currentNodeUrl.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -nodeUrl (from OperationContext)");
    if (network.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -wallet address");
    if (seller.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -seller");
    if (pair.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -pair");
    if (fee.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -fee");
    if (side.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -side");

    // Build CLI command: srv_dex cancel_all_by_seller -net <net> -pair <BASE/QUOTE>
    //   -seller <addr> -unsigned -addr <addr> -fee <fee> -side <ask|bid> [-limit <N>]
    QString command = QString("srv_dex cancel_all_by_seller -net %1 -pair %2 -seller %3"
                              " -unsigned -addr %4 -fee %5 -side %6")
        .arg(network, pair, seller, walletAddr, fee, side);

    if (!limit.isEmpty())
    {
        command += QString(" -limit %1").arg(limit);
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

REGISTER_COMMAND_WRITE(DapTxSrvDexCancelAll, "exchange")
