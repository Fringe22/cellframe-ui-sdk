#include "DapWebControllerForService.h"
#include "DapAbstractCommand.h"
#include <QMetaEnum>
#include <QtConcurrent/QtConcurrent>
#include "DapTransactionRunner.h"
#include "DapWebSecurityManager.h"

#define DEBUG qDebug() << "[Web3] [" << __func__ << "] "
#define WARNING qWarning() << "[Web3] [" << __func__ << "] "

const QString DapWebControllerForService::TRANSACTION_KEY = "transaction";
const QString DapWebControllerForService::CERTIFICATE_KEY = "certificate";
const QString DapWebControllerForService::WALLET_CHECK_KEY = "walletCheck";
const QString DapWebControllerForService::DATA_MANAGERS = "dataManagers";

DapWebControllerForService::DapWebControllerForService(QObject *parent)
    : DapWebControll{parent}
{
    DapWebSecurityManager manager;
}

void DapWebControllerForService::userHandshake(bool isOk, const QString &id)
{
    if(m_securityManager)
    {
        m_securityManager->userHandshake(isOk, id);
    }
    else
    {
        WARNING << "The response from the user was not transmitted.";
    }
}

void DapWebControllerForService::respondFromService(const QVariant& result)
{
    QJsonDocument replyDoc = QJsonDocument::fromJson(result.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    if(!replyObj.contains(Dap::KeysParam::WEB3))
    {
        return;
    }
    QString strId = replyObj[Dap::KeysParam::WEB3].toString();
    int id = strId.toInt();
    auto trunsuctionSignal = [this, &replyObj]
    {
        if(replyObj.contains(RESULT_KEY))
        {
            QJsonObject result = replyObj.value(RESULT_KEY).toObject();
            if(result.contains(Dap::JsonKeys::SUCCESS))
            {
                bool success = result.value(Dap::JsonKeys::SUCCESS).toBool();
                emit transactionsSuccessSignal(success);
            }
        }
    };

    QJsonDocument doc;
    if(replyObj.contains(ERROR_KEY))
    {
        auto error = replyObj[ERROR_KEY];
        DEBUG << " The response came with an error id: " << strId;
        if(error.isString())
        {
            QString message = error.toString();
            DEBUG << " message: " << message;
            doc = _cmdController->processingResult("bad", message);
        }
        else
        {
            auto errorObject = error.toObject();
            DEBUG << " message: " << errorObject;
            doc = _cmdController->processingResult("bad", "", errorObject);
        }
    }
    else if(replyObj[RESULT_KEY].isArray())
    {
        DEBUG << " Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toArray());
    }
    else if(replyObj[RESULT_KEY].isObject())
    {
        DEBUG << " Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toObject());
    }
    else if(replyObj[RESULT_KEY].isString())
    {
        DEBUG << " Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toString());
    }
    trunsuctionSignal();
    _tcpServer->sendResponce(doc.toJson(), id);
}

void DapWebControllerForService::sendSignalToService(const QString& commandName, const QVariant& args)
{
    QVariantMap paramsMap = args.toMap();
    auto sendError = [this, &paramsMap](const QString& message)
    {
        QString id = paramsMap.value(Dap::KeysParam::WEB3).toString();
        int idUser = id.toInt();
        WARNING << message;
        QJsonDocument doc = _cmdController->processingResult("bad", message);
        _tcpServer->sendResponce(doc.toJson(), idUser);
    };

    if(!m_serviceSignals.contains(commandName))
    {
        sendError("The command was not found.");
        return;
    }
    QString serviceCommand;

    const auto& commandValue = m_serviceSignals.value(commandName);
    const QString& key = commandValue.first;


    bool isNode = false;
    if(paramsMap.contains(Dap::KeysParam::WALLET_NAME))
    {
        if(key == TRANSACTION_KEY || key == WALLET_CHECK_KEY)
        {
            QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
            if(walletName.isEmpty())
            {
                sendError("The wallet name is not specified");
                return;
            }

            const auto& walletsInfo = getWalletInfo();
            if(!walletsInfo.contains(walletName))
            {
                sendError(QString("Wallet %1 is not available").arg(walletName));
                return;
            }
            const auto& wallet = walletsInfo.value(walletName);

            if(wallet.status == Dap::WalletStatus::NON_ACTIVE_KEY ||
                wallet.status == Dap::WalletStatus::INVALID_KEY)
            {
                sendError("The wallet is not active.");
                return;
            }

            isNode = wallet.isNodeWallet;
            if(!isNode)
            {
                paramsMap.insert(Dap::KeysParam::WALLET_PATH, walletsInfo.value(walletName).path);
                if(m_dataPathForTransaction)
                {
                    paramsMap.insert(Dap::KeysParam::DATA_PATH, m_dataPathForTransaction());
                }
            }
        }
    }

    QObject* helper = nullptr;

    if(key == DATA_MANAGERS)
    {
        helper = getDataManager();
    }

    if(key == TRANSACTION_KEY)
    {
        if(m_addTransactionParamsCallback)
        {
            m_addTransactionParamsCallback(paramsMap);
        }

        QString walletError;

        QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();

        const auto& walletsInfo = getWalletInfo();
        if(!walletsInfo.contains(walletName))
        {
            sendError(QString("Wallet %1 is not available").arg(walletName));
            return;
        }


        const auto& list = commandValue.second;

        if(list.size() < 2)
        {
            sendError(QString("This type of transaction is not supported for wallets located outside the node directory."));
            return;
        }
        if(list.isEmpty())
        {
            sendError(QString("There are no instructions for this type of transaction."));
            return;
        }

        // const auto& wallet = walletsInfo.value(walletName);
        // /// If you need to use a transaction queue, then use DapQueueTransactionChooser if you need to send a transaction immediately, then DapTransactionChooser
        // DapQueueTransactionChooser::sendTx(isNode ? list.first() : list.last(), list[1], paramsMap, wallet, this, &DapWebControllerForService::respondFromService);

        DapTransactionRunner::run(
            {list.first(), list.last()},
            paramsMap,
            this,
            &DapWebControllerForService::respondFromService
            );
    }
    else if(key == CERTIFICATE_KEY)
    {
        QStringList list = commandValue.second;
        if(list.size() == 1)
        {
            QStringList directories = getCertificateDirectories();
            if(directories.isEmpty())
            {
                sendError(QString("There are no certificate directories."));
                return;
            }
            paramsMap.insert(Dap::KeysParam::CUSTOM_PATHS, directories);
        }
        else if(list.size() == 2)
        {
            QString storage = paramsMap.value(Dap::KeysParam::STORAGE_KEY).toString();
            createCertificate(storage, paramsMap, list);
        }
        if(list.isEmpty())
        {
            sendError(QString("There are no instructions for this command."));
            return;
        }
        DapTaskRunner::run(list.first(), paramsMap, this, &DapWebControllerForService::respondFromService, helper);
    }
    else
    {
        const auto& list = commandValue.second;
        if(list.isEmpty())
        {
            sendError(QString("There are no instructions for this command."));
            return;
        }
        DapTaskRunner::run(list.first(), paramsMap, this, &DapWebControllerForService::respondFromService, helper);
    }
}

void DapWebControllerForService::clientRequest(QString req, int idUser)
{
    QJsonDocument doc;

    QStringList questionList = req.split("/?");
    if(questionList.length() <= 1)
    {
        qWarning() << "[Web3] Can't parse request" << req;
        doc = _cmdController->processingResult("bad", "Invalid reqeust");
        _tcpServer->sendResponce(doc.toJson(), idUser);
        return;
    }
    QString url_string = questionList[1].split(" HTTP")[0];
    if(questionList[0].trimmed() != "GET")
    {
        return;
    }

    /// block fo log
    {
        QStringList listForLog = questionList[1].split("\n");
        QStringList listRequest = url_string.split("&");
        QString queryLog = "Query:";
        for(auto& str: listRequest)
        {
            if(!str.contains("id"))
            {
                queryLog += QString(" " + str);
            }
        }
        DEBUG << queryLog;

        for(auto& str: listForLog)
        {
            if(str.contains("Host") || str.contains("User-Agent"))
            {
                DEBUG << " Call Details " << str;
            }
        }
    }

    QUrlQuery query(url_string.replace("%", " "));

    QString method = query.queryItemValue("method");

    QStringList list = req.split("\n", Qt::SkipEmptyParts);

    if(query.isEmpty())
    {
        WARNING << " Empty request" << list.at(0);
        doc = _cmdController->processingResult("ok", "","Empty request. That is all right. I am here.");
        _tcpServer->sendResponce(doc.toJson(), idUser);
    }
    else if (method.isEmpty())
    {
        WARNING << " Method not specified" << list.at(0);
        doc = _cmdController->processingResult("bad", "","You must specify the method");
        _tcpServer->sendResponce(doc.toJson(), idUser);
    }
    else
    {
        // get site name
        QRegularExpression regex(R"(Origin: ([a-zA-Z\:\/\-\.]+))");
        QRegularExpressionMatch match = regex.match(req);
        QString site = match.captured(1);

        if(site.isEmpty()) {
            if(_tcpServer->isLoopback(idUser) == true)
                site = "localhost";
            else {
                site = "undefined";
                DEBUG << " Request with unknown site name: " << req;
            }
        }

        // check site in the blocklist
        bool blocked = isBlocked(site);
        if(blocked == true) {
            DEBUG << "request from " << site << " was blocked";
            _tcpServer->ignoreIt(idUser);
            return;
        }

        if(method == "Connect"){
            if(s_connectFrontendStatus)
            {
                DEBUG << " Sending a signal to gui.";
                emit signalConnectRequest(site, idUser);
                return;
            }
            else
            {
                doc = _cmdController->processingResult("bad", "The request cannot be processed. User is offline.");
                return;
            }
        }
        else
        {
            QString nodeMode = getNodeMode();

            int methodInt = MetaEnum.keyToValue(method.toUtf8());

            if(methodInt == Handshake)
            {
                if(!m_securityManager)
                {
                    createSecurityManager();
                }
                QString errorMessage;
                if(m_securityManager->processHandshakeRequest(query, idUser, errorMessage))
                {
                    return;
                }
                else
                {
                    doc = _cmdController->processingResult("bad", errorMessage);
                    _tcpServer->sendResponce(doc.toJson(), idUser);
                    return;
                }
            }
            else if(methodInt == ConfirmHandshake)
            {
                bool a =0;
            }

            {
                if(methodInt == GetNodeStatus)
                {
                    if(nodeMode != Dap::NodeMode::LOCAL_MODE)
                    {
                        doc = _cmdController->processingResult("ok", "Online");
                    }
                    else
                    {
                        doc = _cmdController->processingResult(s_nodeStatus != "Offline" ? "ok" : "bad", s_nodeStatus);
                    }

                    _tcpServer->sendResponce(doc.toJson(), idUser);
                    return;
                }
                QSet<Commands> commandsFilter = getCommandFilter();
                if(commandsFilter.contains(static_cast<Commands>(methodInt)))
                {
                    QString message = QString("Command: '" + method + "' is not supported. ");
                    doc = _cmdController->processingResult("bad", message);
                    _tcpServer->sendResponce(doc.toJson(), idUser);
                    return;
                }
            }
            QVariantMap paramsRequest;
            if(methodInt == TxCreateJson)
            {
                QString error;
                paramsRequest = dispatchFromJson(query, method, error);
                if(!error.isEmpty() && paramsRequest.isEmpty())
                {
                    QString message = QString(error);
                    doc = _cmdController->processingResult("bad", message);
                    _tcpServer->sendResponce(doc.toJson(), idUser);
                    return;
                }
            }
            else
            {
                paramsRequest = getParameterMap(query);
            }

            QString id = query.queryItemValue("id");

            if((!s_id.isEmpty() && (s_id.indexOf(id) != -1)) || m_commandListWithoutId.contains(method))
            {
                paramsRequest.insert(Dap::KeysParam::NODE_MODE_KEY, nodeMode);
                paramsRequest.insert(Dap::KeysParam::WEB3, QString::number(idUser));

                QString urlNode = getUrlNode();
                paramsRequest.insert(Dap::KeysParam::NODE_URL, urlNode);

                DEBUG << " Responce method: " + method + " id: " + QString::number(idUser);

                sendSignalToService(method, paramsRequest);
                return;
            }
            else
            {
                WARNING << " Incorrect id";
                doc = _cmdController->processingResult("bad", "Incorrect id");
                _tcpServer->sendResponce(doc.toJson(), idUser);
            }
        }
    }
    DEBUG << " There's been some kind of mistake.";
    {
        QJsonObject object = doc.object();
        if(object.contains("status"))
        {
            DEBUG << " Responce method: " + method + " status: " + object["status"].toString();
        }

        if(object.contains("errorMsg"))
        {
            DEBUG << " Responce method: " + method + " errorMsg: " + object["errorMsg"].toString();
        }
    }
}

QVariantMap DapWebControllerForService::getParameterMap(const QUrlQuery& query)
{
    QVariantMap result;
    auto addQueryValue = [&query, &result] (const QString& queryId, const QString& globalId)
    {
        QString value = query.queryItemValue(queryId);
        if(!value.isEmpty())
        {
            result.insert(globalId, value);
        }
    };
    addQueryValue("nodeMode", Dap::KeysParam::NODE_MODE_KEY);
    addQueryValue("method", Dap::KeysParam::WEB3_METHOD);
    addQueryValue("walletName", Dap::KeysParam::WALLET_NAME);
    addQueryValue("nameWallet", Dap::KeysParam::WALLET_NAME);
    addQueryValue("walletAddr", Dap::KeysParam::WALLET_ADDRESS);
    addQueryValue("toAddr", Dap::KeysParam::ADDR);
    addQueryValue("addr", Dap::KeysParam::ADDR);
    addQueryValue("net", Dap::KeysParam::NETWORK_NAME);
    addQueryValue("value", Dap::KeysParam::AMOUNT);
    addQueryValue("fee", Dap::KeysParam::FEE);
    addQueryValue("tokenName", Dap::KeysParam::TOKEN_NAME);
    addQueryValue("hashTx", Dap::KeysParam::TX_HASH);
    addQueryValue("hash", Dap::KeysParam::HASH);
    addQueryValue("certType", Dap::KeysParam::SIGN_CERT);
    addQueryValue("certName", Dap::KeysParam::CERT_NAME);
    addQueryValue("timeStaking", Dap::KeysParam::TIME_STAKING);
    addQueryValue("reinvest", Dap::KeysParam::REINVEST);
    addQueryValue("-no_base_tx", Dap::KeysParam::STAKE_NO_BASE_FLAG);
    addQueryValue("srv_uid", Dap::KeysParam::SRV_UID);
    addQueryValue("unit", Dap::KeysParam::UNIT);
    addQueryValue("units", Dap::KeysParam::UNITS);
    addQueryValue("categoryCert", Dap::KeysParam::CATEGORY_CERT);
    addQueryValue("direction", Dap::KeysParam::DIRECTION);
    addQueryValue("price_max", Dap::KeysParam::PRICE_MAX);
    addQueryValue("price_min", Dap::KeysParam::PRICE_MIN);
    addQueryValue("expire", Dap::KeysParam::EXPIRE);
    addQueryValue("expires", Dap::KeysParam::EXPIRES);
    addQueryValue("ext", Dap::KeysParam::EXT);
    addQueryValue("region", Dap::KeysParam::REGION);
    addQueryValue("continent", Dap::KeysParam::CONTINENT);
    addQueryValue("chain", Dap::KeysParam::CHAIN);
    addQueryValue("ip", Dap::KeysParam::IP);
    addQueryValue("jsonArray", Dap::KeysParam::JSON_ARRAY);
    addQueryValue("json", Dap::KeysParam::JSON);
    addQueryValue("port", Dap::KeysParam::PORT);
    addQueryValue("pr_hash", Dap::KeysParam::PR_HASH);
    addQueryValue("cl_hash", Dap::KeysParam::CL_HASH);
    addQueryValue("question", Dap::KeysParam::QUESTION);
    addQueryValue("voteOptions", Dap::KeysParam::VOTE_OPTIONS);
    addQueryValue("maxVotesCount", Dap::KeysParam::MAX_VOTES_COUNT);
    addQueryValue("delegatedKeyRequired", Dap::KeysParam::DELEGATED_KEY_REQUIRED);
    addQueryValue("voteChangingAllowed", Dap::KeysParam::VOTE_CHANGING_ALLOWED);
    addQueryValue("optionIdx", Dap::KeysParam::OPTION_IDX);
    addQueryValue("idQueue", Dap::KeysParam::ID_QUEUE);
    addQueryValue("addParam", Dap::KeysParam::ADD_PARAM);
    addQueryValue("type", Dap::KeysParam::TYPE);
    addQueryValue("pathWallet", Dap::KeysParam::TYPE);
    addQueryValue("storage", Dap::KeysParam::STORAGE_KEY);
    addQueryValue("nodeAddr", Dap::KeysParam::NODE_ADDR);

    addQueryValue("valueMin", Dap::KeysParam::VALUE_MIN);
    addQueryValue("valueMax", Dap::KeysParam::VALUE_MAX);
    addQueryValue("tax", Dap::KeysParam::TAX);

    return result;
}

QString DapWebControllerForService::getUrlNode()
{
    Q_ASSERT_X(m_urlCallback, "DapWebControllerForService", "no urlCallback added");
    return m_urlCallback();
}

QString DapWebControllerForService::getNodeMode()
{
    Q_ASSERT_X(m_nodeModeCallback, "DapWebControllerForService", "no nodeModeCallback added");
    return m_nodeModeCallback();
}

QMap<QString, CommonWallet::WalletInfo> DapWebControllerForService::getWalletInfo() const
{
    return getDataManager()->getWalletManager()->getWalletsInfo();
}

const CommonWallet::FeeInfo DapWebControllerForService::getFeeInfo(const QString &network)
{
    return getDataManager()->getFee(network);
}

DapDataManager *DapWebControllerForService::getDataManager() const
{
    Q_ASSERT_X(m_datamanagerCallback, "DapWebControllerForService", "no data manager added");
    return m_datamanagerCallback();
}

QVariantMap DapWebControllerForService::dispatchFromJson(const QUrlQuery &query, QString& method, QString& error)
{
    QVariantMap result;

    QString value = query.queryItemValue("json");
    QByteArray valArray = value.toUtf8();
    auto json = QJsonDocument::fromJson(valArray);
    QJsonObject jsonObj = json.object();

    QString networkName = jsonObj.value("net").toString();
    QString composeType = jsonObj.value("compose_type").toString("tx_create");

    QJsonArray items = jsonObj.value("items").toArray();
    if(items.isEmpty())
    {
        error = "No items list found";
        DEBUG << error;
        return {};
    }

    auto fee = getFeeInfo(networkName);

    QJsonArray tsdArray;
    QString walletName;
    QString addressFrom;
    QString feeNetAddress = fee.netFee.value("fee_addr");
    QString feeValue;

    for(const auto& itemValue: items)
    {
        QJsonObject item = itemValue.toObject();
        if(item.contains("type_tsd"))
        {
            tsdArray.append(item);
            continue;
        }
        QString type = item.value("type").toString();
        if(type.isEmpty())
        {
            error = "Type not found.";
            DEBUG << error << jsonObj;
            continue;
        }
        if(type == "in")
        {
            addressFrom = item.value("addr_from").toString();
            QString inToken = item.value("token").toString();
            result.insert(Dap::KeysParam::WALLET_ADDRESS, addressFrom);
            result.insert(Dap::KeysParam::TOKEN_IN, inToken);
        }
        else if(type == "sign")
        {
            walletName = item.value("wallet").toString();
            result.insert(Dap::KeysParam::WALLET_NAME, walletName);
        }
        else if(type == "out")
        {
            if(!item.contains("addr") || !item.contains("value") || !item.contains("token"))
            {
                error = "one of the parameters for \"out\" is missing.";
                DEBUG << error << jsonObj;
                continue;
            }
            QString value = item.value("value").toString();
            QString addr = item.value("addr").toString();
            QString token = item.value("token").toString();
            if(addr == feeNetAddress)
            {
                result.insert(Dap::KeysParam::FEE_NET_DATOSHI, value);
                result.insert(Dap::KeysParam::FEE_NET_ADDR, addr);
                result.insert(Dap::KeysParam::FEE_NET_TIKER, token);
            }
            else
            {
                auto listValueUpdate = [&result](const QString& key, const QString& value)
                {
                    if(result.contains(key))
                    {
                        QStringList oldValue = result.value(key).toStringList();
                        oldValue.append(value);
                        result[key] = oldValue;
                    }
                    else
                    {
                        result.insert(key, QStringList() << value);
                    }
                };
                listValueUpdate(Dap::KeysParam::ADDRESSES_TO, addr);
                listValueUpdate(Dap::KeysParam::AMOUNT_LIST, value);
                if(result.contains(Dap::KeysParam::TOKEN_TICKER))
                {
                    QString oldTiker = result.value(Dap::KeysParam::TOKEN_TICKER).toString();
                    if(oldTiker != token)
                    {
                        error = "Probably it is necessary to add multi tokens";
                        WARNING << error << jsonObj;
                    }
                }
                else
                {
                    result.insert(Dap::KeysParam::TOKEN_TICKER, token);
                }
            }
        }
        else if(type == "out_cond")
        {
            if(!item.contains("subtype"))
            {
                continue;
            }
            QString subtype = item.value("subtype").toString();
            if(subtype == "fee")
            {
                QString value = item.value("value").toString();
                if(value.isEmpty())
                {
                    error = "The commission value is not specified";
                    DEBUG << error << jsonObj;
                }
                result.insert(Dap::KeysParam::FEE, value);
            }
        }
    }
    result.insert(Dap::KeysParam::NETWORK_NAME, networkName);
    if(!walletName.isEmpty())
    {
        QString walletError;
        bool isNode;// = isNodeWallet(result, walletError);

        const auto& walletsInfo = getWalletInfo();
        if(!walletsInfo.contains(walletName))
        {
            error = (QString("Wallet %1 is not available").arg(walletName));
            WARNING << error;
            return {};
        }
        const auto& wallet = walletsInfo.value(walletName);
        if(wallet.status == Dap::WalletStatus::NON_ACTIVE_KEY ||
            wallet.status == Dap::WalletStatus::INVALID_KEY)
        {
            error = ("The wallet is not active.");
            WARNING << error;
            return {};
        }

        isNode = wallet.isNodeWallet;
        if(!isNode)
        {
            result.insert(Dap::KeysParam::WALLET_PATH, walletsInfo.value(walletName).path);
            if(m_dataPathForTransaction)
            {
                result.insert(Dap::KeysParam::DATA_PATH, m_dataPathForTransaction());
            }
            if(COMPOSE_TX_TYPE.contains(composeType))
            {
                if(composeType == "direct")
                {
                    result.insert(Dap::KeysParam::JSON, value);
                    return result;
                }
                method = COMPOSE_TX_TYPE.value(composeType);
            }
        }

        if(isNode)
        {
            result.insert(Dap::KeysParam::JSON, value);
            // return result;
        }

        if(wallet.walletInfo.isEmpty())
        {
            error = "No wallet data was found. There may be problems with the node or with the Internet connection.";
            WARNING << error;
            return{};
        }
        if(!wallet.walletInfo.contains(networkName))
        {
            error = "The specified network was not found on the current node, or the data was not fully uploaded.";
            WARNING << error;
            return {};
        }
        if(!addressFrom.isEmpty())
        {
            if(addressFrom != wallet.walletInfo.value(networkName).address)
            {
                error = "The specified wallet address and the one obtained from the wallet information do not match.";
                WARNING << error;
                return {};
            }
        }
        if(!tsdArray.isEmpty())
        {
            result.insert(Dap::KeysParam::TSD_ARRAY, tsdArray);
        }
        return result;
    }
    result.insert(Dap::KeysParam::JSON, value);
    return result;
}

QSet<DapWebControll::Commands> DapWebControllerForService::getCommandFilter()
{
    if(m_commandsFilterCallback)
    {
        return m_commandsFilterCallback();
    }
    return {};
}

void DapWebControllerForService::createCertificate(const QString& storage, QVariantMap& params, QStringList& commands) const
{
    Q_ASSERT_X(m_createCertificateCallback, "DapWebControllerForService", "no create certificate callback added");
    m_createCertificateCallback(storage, params, commands);
}

QStringList DapWebControllerForService::getCertificateDirectories() const
{
    Q_ASSERT_X(m_certificateDirectoriesCallback, "DapWebControllerForService", "no certificate directories callback added");
    return m_certificateDirectoriesCallback();
}

void DapWebControllerForService::createSecurityManager()
{
    if(!m_securityManager)
    {
        m_securityManager = new DapWebSecurityManager();
        m_securityManager->setClientRequestCallback([this] (const QJsonObject& response, int idUser)
                                                    {

                                                    });

        m_securityManager->setHandshakeUserRequestCallback([this] (const QJsonObject& response, int idUser)
        {
            emit handshakeUserRequest(response);
        });

        m_securityManager->setHandshakeUserRespondCallback([this] (const QJsonObject& response, int idUser)
        {
            QJsonDocument doc = _cmdController->processingResult(response.value("success").isBool() ? "ok" : "bad", "", response);
            _tcpServer->sendResponce(doc.toJson(), idUser);
        });
    }
}

bool DapWebControllerForService::isValidValue(const QString& value, const int idUser)
{
    QString tmpVal = value.trimmed();
    QRegularExpression regularValue = QRegularExpression(R"(^(.\d+)$)");
    auto matchVal = regularValue.match(tmpVal);
    if(matchVal.hasMatch())
    {
        return true;
    }
    QRegularExpression regularExpValue = QRegularExpression(R"([0-9\.]{2,74}e\+[0-9]{1,5})");
    auto matchExp = regularExpValue.match(tmpVal);
    if(matchExp.hasMatch())
    {
        return true;
    }
    QJsonDocument doc;
    doc = _cmdController->processingResult("bad", "","Invalid value was entered.");
    _tcpServer->sendResponce(doc.toJson(), idUser);
    return false;
}
