#include "DapAbstractTransactionCommand.h"
#include "dap_chain_tx_compose.h"
#include "CellframeNode.h"

#include <QFile>
#include <QHostInfo>
#include "dap_chain_datum_tx_items.h"

#define DEBUG qDebug() << "[DapAbstractTransactionCommand] "
#define WARNING qWarning() << "[DapAbstractTransactionCommand] "

void saveJsonToFile(const QJsonDocument &doc, const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        WARNING << "Error file:" << file.errorString();
        return;
    }

    QTextStream out(&file);
    out << doc.toJson(QJsonDocument::Indented);
    file.close();
}

DapAbstractTransactionCommand::DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent)
    : DapTransactionBaseCommand(asServiceName, parent)
{}

DapAbstractTransactionCommand::~DapAbstractTransactionCommand()
{}

QVariant DapAbstractTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();
    QString message = checkParams(paramsMap);

    auto getErrorResult = [this, &args](const QJsonObject& errorObject, const QJsonObject& result = QJsonObject()) -> QVariant
    {
        QJsonObject resultObject;
        addWeb3Result(resultObject, args);
        resultObject.insert(ERROR_KEY, errorObject);
        QJsonObject infoObject;
        infoObject.insert(Dap::JsonKeys::SUCCESS, false);

        infoObject.insert("message", errorObject.value("message"));
        resultObjectUpdate(infoObject, args.toMap());
        resultObject.insert(RESULT_KEY, infoObject);
        DEBUG << "The transaction has not been sent!";
        DEBUG << "message: " << errorObject.value("message").toString();
        DEBUG << "Params: " << args.toMap();
        if(!result.isEmpty())
        {
            WARNING << "Result: " << QString(QByteArray(QJsonDocument(result).toJson()));
        }

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    };

    if(!message.isEmpty() && message != "OK")
    {
        return getErrorResult(QJsonObject({{"message", message}}));
    }

    QJsonObject txObject = QJsonDocument::fromJson(createTx(paramsMap)).object();

    if(txObject.isEmpty())
    {
        return getErrorResult(QJsonObject({{"message", "No response has been received from the node"}}), txObject);
    }
    if(txObject.contains("error"))
    {
        QString errorMessage = txObject.value("error").toString();
        return getErrorResult(QJsonObject({{"message",errorMessage}}), txObject);
    }
    if(!txObject.contains("result"))
    {
        return getErrorResult(QJsonObject({{"message","There is no result block in the response."}}), txObject);
    }
    auto resultBlock = txObject.value("result");
    if(!resultBlock.isArray() || resultBlock.toArray().isEmpty())
    {
        return getErrorResult(QJsonObject({{"message","There have been changes in the output of the node."}}), txObject);
    }

    // Collect errors from all result items
    QJsonArray resultArray = resultBlock.toArray();
    QJsonArray allErrors;
    QJsonObject detailsObj;

    // Recursive lambda to collect errors
    std::function<void(const QJsonValue&)> collectErrors = [&allErrors, &collectErrors](const QJsonValue& errorsValue)
    {
        if(errorsValue.isString())
        {
            QJsonObject errObj;
            errObj.insert("message", errorsValue.toString());
            allErrors.append(errObj);
        }
        else if(errorsValue.isArray())
        {
            for(const QJsonValue& errItem : errorsValue.toArray())
            {
                if(errItem.isObject())
                {
                    QJsonObject errObj = errItem.toObject();
                    // Check for nested errors
                    if(errObj.contains("errors"))
                    {
                        collectErrors(errObj.value("errors"));
                    }
                    else if(errObj.contains("message"))
                    {
                        allErrors.append(errObj);
                    }
                }
                else if(errItem.isString())
                {
                    QJsonObject errObj;
                    errObj.insert("message", errItem.toString());
                    allErrors.append(errObj);
                }
            }
        }
    };

    for(const QJsonValue& item : resultArray)
    {
        if(!item.isObject()) continue;
        QJsonObject itemObj = item.toObject();

        if(itemObj.contains("errors"))
        {
            collectErrors(itemObj.value("errors"));
        }

        // Collect additional details (total_items, tx_create, valid_items)
        if(itemObj.contains("total_items"))
        {
            detailsObj.insert("total_items", itemObj.value("total_items"));
        }
        if(itemObj.contains("valid_items"))
        {
            detailsObj.insert("valid_items", itemObj.value("valid_items"));
        }
        if(itemObj.contains("tx_create"))
        {
            detailsObj.insert("tx_create", itemObj.value("tx_create"));
        }
    }

    if(!allErrors.isEmpty())
    {
        // Build error message from all collected errors
        QString message;
        int count = 1;
        for(const QJsonValue& errValue : allErrors)
        {
            QJsonObject errObj = errValue.toObject();
            QString errMsg = errObj.value("message").toString();
            int errCode = errObj.value("code").toInt(-1);

            if(errCode >= 0)
            {
                message += QString(" %1) [%2] %3.").arg(QString::number(count), QString::number(errCode), errMsg);
            }
            else
            {
                message += QString(" %1) %2.").arg(QString::number(count), errMsg);
            }
            count++;
        }

        detailsObj.insert("errors", allErrors);
        return getErrorResult(QJsonObject({{"message", message.trimmed()}, {"details", detailsObj}}), txObject);
    }

    QJsonObject resultTxObject = resultArray.first().toObject();

    QJsonObject infoObject;
    if(resultTxObject.contains("hash"))
    {
        infoObject.insert(Dap::JsonKeys::TX_HASH, resultTxObject.value("hash"));
        infoObject.insert(Dap::JsonKeys::SUCCESS, true);
    }
    else
    {
        infoObject.insert(Dap::JsonKeys::SUCCESS, false);
    }
    resultObjectUpdate(infoObject, paramsMap);
    QJsonObject resultObject;
    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, infoObject);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

QByteArray DapAbstractTransactionCommand::createTx(const QVariant &data)
{
    QVariantMap paramsMap = data.toMap();
    QString dataPath = paramsMap.value(Dap::KeysParam::DATA_PATH).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();;

    QString walletName     = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath     = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();

    QString networkName = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto getError = [](const QString& error) -> QByteArray
    {
        QJsonObject txStruct;
        txStruct.insert(Dap::JsonKeys::ERROR_KEY, error);
        QJsonDocument doc(txStruct);
        return doc.toJson();
    };
    QString errorMessage;
    QByteArray jsonTx = preparationJson(data, errorMessage);

    if(jsonTx.isEmpty()) return getError(errorMessage);
    saveJsonToFile(QJsonDocument::fromJson(jsonTx), dataPath + "/" + getName() + "_TxJson.json");

    if(paramsMap.contains(Dap::KeysParam::TSD_ARRAY))
    {
        QJsonArray tsdArray;
        tsdArray = paramsMap.value(Dap::KeysParam::TSD_ARRAY).toJsonArray();
        if(tsdArray.isEmpty())
        {
            auto doc = QJsonDocument::fromJson(paramsMap.value(Dap::KeysParam::TSD_ARRAY).toString().toUtf8());
            if(doc.isNull())
            {
                return getError(QString("TSD section creation failed, doc is null"));
            }
            tsdArray = doc.array();

            if(tsdArray.isEmpty())
            {
                return getError(QString("TSD section creation failed"));
            }
        }

        auto countDataItems = [](const QByteArray& json)->int
        {
            QJsonObject obj = QJsonDocument::fromJson(json).object();
            if(!obj.contains("items")) return -1;
            QJsonArray items = obj.value("items").toArray();
            int count = 0;
            for(const auto& it: items)
            {
                QJsonObject itemObj = it.toObject();
                if(itemObj.value("type").toString() == "data")
                {
                    count++;
                }
            }
            return count;
        };

        int beforeDataCount = countDataItems(jsonTx);
        if(beforeDataCount < 0)
        {
            return getError("JSON structure validation failed: missing 'items' field");
        }

        jsonTx = addTsdSection(jsonTx, tsdArray, errorMessage);

        if(!errorMessage.isEmpty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.isEmpty()) return getError("Let Json after adding tsd.");
        saveJsonToFile(QJsonDocument::fromJson(jsonTx), dataPath + "/" + getName() + "_TSD_TxJson.json");

        int afterDataCount = countDataItems(jsonTx);
        if(afterDataCount < 0)
        {
            return getError("JSON structure validation failed: missing 'items' field");
        }

        int diffCount = afterDataCount - beforeDataCount;
        if(diffCount != tsdArray.size())
        {
            return getError(QString("TSD section creation failed: expected to add %1 data sections, but added %2 (before %3, after %4)")
                            .arg(QString::number(tsdArray.size()),
                                 QString::number(diffCount),
                                 QString::number(beforeDataCount),
                                 QString::number(afterDataCount)));
        }
    }

    // Check if transaction needs signing: both key exists AND value is true
    // Note: DapTransactionProcessor may add isNeedSign=false for node wallets
    bool isSignWallet = paramsMap.contains(Dap::KeysParam::NEED_SIGN_KEY) &&
                        paramsMap.value(Dap::KeysParam::NEED_SIGN_KEY).toBool();
    
    if(isSignWallet)
    {
        // Regular wallet: full client-side signing
        errorMessage.clear();
        jsonTx = signTx(jsonTx, walletName, walletPath, networkName, errorMessage);
        if(!errorMessage.isEmpty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.isEmpty())
        {
            QString detailedError = QString("Transaction signing failed: signTx() returned empty result. "
                                           "Wallet: '%1', Network: '%2', Path: '%3'. "
                                           "Check wallet permissions and signature configuration.")
                                   .arg(walletName, networkName, walletPath);
            return getError(detailedError);
        }
        saveJsonToFile(QJsonDocument::fromJson(jsonTx), dataPath + "/" + getName() + "_TxJsonSigned.json");
    }
    else
    {
        // Node wallet: add sign section for node-side signing
        errorMessage.clear();
        jsonTx = addSignSection(jsonTx, walletName, errorMessage);
        if(!errorMessage.isEmpty())
        {
            return getError(errorMessage);
        }
        if(jsonTx.isEmpty())
        {
            QString detailedError = QString("Adding sign section failed for node wallet. "
                                           "Wallet: '%1', Network: '%2'.")
                                   .arg(walletName, networkName);
            return getError(detailedError);
        }
        saveJsonToFile(QJsonDocument::fromJson(jsonTx), dataPath + "/" + getName() + "_TxJsonWithSign.json");
    }


    QJsonObject txStruct;
    QJsonObject resultObject = QJsonDocument::fromJson(jsonTx).object();
    txStruct.insert(Dap::KeysParam::CHAIN, "main");
    txStruct.insert(Dap::KeysParam::NET,    networkName);
    txStruct.insert("tx_obj", resultObject);

    QJsonDocument doc(txStruct);
    return sendTx(doc.toJson(), nodeUrl);
}

QByteArray DapAbstractTransactionCommand::addTsdSection(const QByteArray &txJson, const QJsonArray &tsdArray, QString& errorMessage)
{
    dap_chain_datum_tx_t *s_tx = NULL;
    struct json_object *s_json = json_tokener_parse(txJson.data());
    json_object *l_jobj_errors = json_object_new_array();
    if (dap_chain_tx_datum_from_json(s_json, NULL, l_jobj_errors, &s_tx, NULL, NULL) == 0){
        const char* l_errors = json_object_to_json_string(l_jobj_errors);
        if(l_errors)
        {
            errorMessage = QString::fromUtf8(l_errors);
            errorMessage.remove('[');
            errorMessage.remove(']');
            errorMessage.remove('"');
            errorMessage = errorMessage.trimmed();
            if(!errorMessage.isEmpty()) return QByteArray();
        }
        qInfo()<<"Successfully datum processing";
    }
    else
    {
        const char* l_errors = json_object_to_json_string(l_jobj_errors);
        qWarning()<<"Can't create datum";
        return QByteArray();
    }

    for(const auto& tsdValue: tsdArray)
    {
        QJsonObject tsdItem = tsdValue.toObject();
        QString data = tsdItem.value("data").toString();
        int typeTsd = tsdItem.value("type_tsd").toInt();

        std::string dataStd = data.toUtf8().constData();
        char* l_data = dataStd.data();
        dap_chain_tx_tsd_t *l_tsd = dap_chain_datum_tx_item_tsd_create(l_data, typeTsd, strlen(l_data));
        dap_chain_datum_tx_add_item(&s_tx, l_tsd);

    }
    json_object *s_out_json = json_object_new_object();
    char *s_out = NULL;
    if(!dap_chain_net_tx_to_json(s_tx, s_out_json))
    {
        const char *s_out_buf = json_object_to_json_string_ext(s_out_json, JSON_C_TO_STRING_PRETTY);
        s_out = dap_strdup(s_out_buf);
        json_object_put(s_out_json);
    }

    dap_chain_datum_tx_delete(s_tx);

    return s_out;
}

QByteArray DapAbstractTransactionCommand::addSignSection(const QByteArray &txJson, const QString &walletName, QString &errorMessage)
{
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(txJson, &parseError);
    if(parseError.error != QJsonParseError::NoError || !doc.isObject())
    {
        errorMessage = QString("Invalid JSON: %1").arg(parseError.errorString());
        return QByteArray();
    }

    QJsonObject obj = doc.object();
    if(!obj.contains("items") || !obj.value("items").isArray())
    {
        errorMessage = QString("JSON structure validation failed: missing 'items' field");
        return QByteArray();
    }

    QJsonArray items = obj.value("items").toArray();
    QJsonObject signItem;
    signItem.insert("type", "sign");
    signItem.insert("wallet", walletName);
    items.append(signItem);
    obj.insert("items", items);

    QJsonDocument outDoc(obj);
    return outDoc.toJson(QJsonDocument::Indented);
}

QByteArray DapAbstractTransactionCommand::signTx(const QByteArray &txJson, const QString &walletName, const QString &walletPath, const QString &network, QString& errorMessage)
{
    dap_chain_datum_tx_t *s_tx = NULL;
    dap_enc_key_t *s_key = NULL;

    s_key = DapWalletInterface::getWalletKey(walletName, walletPath);
    if(!s_key)
    {
        return QByteArray();
    }

    //Datum ptocessing
    struct json_object *s_json = json_tokener_parse(txJson.data());
    json_object *l_jobj_errors = json_object_new_array();
    if (dap_chain_tx_datum_from_json(s_json, NULL, l_jobj_errors, &s_tx, NULL, NULL) == 0){
        const char* l_errors = json_object_to_json_string(l_jobj_errors);
        if(l_errors)
        {
            errorMessage = QString::fromUtf8(l_errors);
            errorMessage.remove('[');
            errorMessage.remove(']');
            errorMessage.remove('"');
            errorMessage = errorMessage.trimmed();
            if(!errorMessage.isEmpty()) return QByteArray();
        }
        qInfo()<<"Successfully datum processing";
    }
    else
    {
        const char* l_errors = json_object_to_json_string(l_jobj_errors);
        qWarning()<<"Can't create datum";
        return QByteArray();
    }

    //Sign datum
    dap_chain_datum_tx_add_sign_item(&s_tx, s_key);
    dap_enc_key_delete(s_key);

    //Convert signed datum to char
    json_object *s_out_json = json_object_new_object();
    char *s_out = NULL;
    if(!dap_chain_net_tx_to_json(s_tx, s_out_json))
    {
        const char *s_out_buf = json_object_to_json_string_ext(s_out_json, JSON_C_TO_STRING_PRETTY);
        s_out = dap_strdup(s_out_buf);
        json_object_put(s_out_json);
    }

    dap_chain_datum_tx_delete(s_tx);

    return s_out;
}


QByteArray DapAbstractTransactionCommand::sendTx(const QByteArray &json, const QString &nodeUrl)
{
    QVariantMap mapReq;
    mapReq.insert("method", "mempool_add");
    mapReq.insert("arguments", json);

    auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand_MAP(mapReq));
    return result.toUtf8();
}

QStringList DapAbstractTransactionCommand::getUrl(const QString &sourceUrl)
{
    QStringList result;
    auto getResultList = [](const QString &str) -> QStringList
    {
        QString sourceUrl = str;
        sourceUrl.remove('[');
        sourceUrl.remove(']');
        QStringList urlList = sourceUrl.split(':');
        int size = urlList.size();
        QString url = (size == 1 || size == 2) ? urlList.first() : "";
        QString port = "80"; //8081 - old
        bool testNumber = false;
        if(size == 2)
        {
            urlList[1].toInt(&testNumber);
        }
        if(size == 2 && !url.isEmpty() && !urlList[1].isEmpty() && testNumber)
        {
            port = urlList[1];
        }
        else if(size < 1 || size > 2 || url.isEmpty() || (size == 2 && !testNumber))
        {
            return {"An unspecified url format"};
        }
        return QStringList() << url << port;
    };

    if(sourceUrl == Dap::NodeMode::LOCAL_MODE)
    {
        QString listenAddress = QString::fromStdString(cellframe_node::getCellframeNodeInterface(sourceUrl.toStdString())->configValue("cellframe-node", "cli-server", "listen-address"));
        if(listenAddress.isEmpty())
        {
            return {"Node is not configured for TCP data exchange."};
        }
        result = getResultList(listenAddress);
    }
    else if(sourceUrl.isEmpty())
    {
        return {"The node url is not specified."};
    }
    else
    {
        result = getResultList(sourceUrl);
    }
    return result;
}


QString DapAbstractTransactionCommand::getJsonErrors(const QByteArray &json)
{
    auto object = QJsonDocument::fromJson(json).object();
    if(object.contains("errors") && object.value("errors").isArray())
    {
        QJsonArray errorArray = object.value("errors").toArray();
        if(!errorArray.isEmpty())
        {
            QJsonObject firstError = errorArray[0].toObject();
            QString message = firstError.value("message").toString();
            QString code = QString::number(firstError.value("code").toInt());
            return QString("Error code: %1 message: %2").arg(code, message);
        }
    }
    return QString();
}

QString DapAbstractTransactionCommand::resolveIpFromName(const QString &domainName)
{
    QHostAddress potentialIp(domainName);
    if (!potentialIp.isNull())
    {
        qDebug()<<"[DapAbstractTransactionCommand::resolveIpFromName] Input data it is IP: " <<domainName;
        return domainName; // This is IP address
    }

    QHostInfo info = QHostInfo::fromName(domainName);
    for (const QHostAddress &addr : info.addresses())
    {
        if (addr.protocol() == QAbstractSocket::IPv4Protocol || addr.protocol() == QAbstractSocket::IPv6Protocol)
        {
            qDebug()<<"[DapAbstractTransactionCommand::resolveIpFromName] Success recieve IP: " << addr.toString();
            return addr.toString(); // Return first valid IP
        }
    }

    qWarning()<<"[DapAbstractTransactionCommand::resolveIpFromName] Error recieve IP. Input data: " << domainName << ". Error string: " << info.errorString();

    return domainName; //TODO: error or empty?
}
