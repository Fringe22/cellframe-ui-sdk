#include "DapWebControllerForService.h"
#include "handlers/DapAbstractCommand.h"
#include <QMetaEnum>

DapWebControllerForService::DapWebControllerForService(QObject *parent)
    : DapWebControll{parent}
{

}

void DapWebControllerForService::respondFromServise(const QVariant& result)
{
    QJsonDocument replyDoc = QJsonDocument::fromJson(result.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    if(!replyObj.contains(WEB3_KEY))
    {
        return;
    }
    QString strId = replyObj[WEB3_KEY].toString();
    int id = strId.toInt();
    QJsonDocument doc;
    if(replyObj.contains(ERROR_KEY))
    {
        QString message = replyObj[ERROR_KEY].toString();
        qDebug() << "[Web3] The response came with an error id: " << strId << " message: " << message;
        doc = _cmdController->processingResult("bad", message);
    }
    else if(replyObj[RESULT_KEY].isArray())
    {
        qDebug() << "[Web3] Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toArray());
    }
    else if(replyObj[RESULT_KEY].isObject())
    {
        qDebug() << "[Web3] Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toObject());
    }
    else if(replyObj[RESULT_KEY].isString())
    {
        qDebug() << "[Web3] Status OK id: " << strId;
        doc = _cmdController->processingResult("ok", "", replyObj[RESULT_KEY].toString());
    }

    _tcpServer->sendResponce(doc.toJson(), id);
}

void DapWebControllerForService::sendSignalToService(const QString& commandName, const QVariant& args)
{
    if(!m_servicePool)
    {
        qWarning() << "[Web3] An error occurred while initializing the service";
        return;
    }
    if(!m_serviceSignals.contains(commandName))
    {
        return;
    }
    for(auto& service: *m_servicePool)
    {
        if(m_serviceSignals[commandName] != service->getName())
        {
            continue;
        }
        emit service->toDataSignal(args);
    }
}

void DapWebControllerForService::setCommandList(QMap<QString, DapAbstractCommand*>* commanList)
{
    m_servicePool = commanList;

    if(m_servicePool->isEmpty())
    {
        qWarning() << "[Web3] An error occurred while initializing the service";
    }

    for(auto& service: m_listCommand)
    {
        Q_ASSERT_X(m_servicePool->contains(service),QString("[Web3] Service %1 not found").arg(service).toStdString().c_str(),"");
        DapAbstractCommand* command = (*m_servicePool)[service];
        connect(command, &DapAbstractCommand::dataGetedSignal, this, &DapWebControllerForService::respondFromServise);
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
        qDebug() << queryLog;

        for(auto& str: listForLog)
        {
            if(str.contains("Host") || str.contains("User-Agent"))
            {
                qDebug() << "[Web3] Call Details " << str;
            }
        }
    }

    QUrlQuery query(url_string.replace("%", " "));

    QString method = query.queryItemValue("method");

    QStringList list = req.split("\n", QString::SkipEmptyParts);

    if(query.isEmpty())
    {
        qWarning() << "[Web3] Empty request" << list.at(0);
        doc = _cmdController->processingResult("ok", "","Empty request. That is all right. I am here.");
        _tcpServer->sendResponce(doc.toJson(), idUser);
    }
    else if (method.isEmpty())
    {
        qWarning() << "[Web3] Method not specified" << list.at(0);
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
                qDebug() << "[Web3] Request with unknown site name: " << req;
            }
        }

        // check site in the blocklist
        bool blocked = isBlocked(site);
        if(blocked == true) {
            qDebug() << "request from " << site << " was blocked";
            _tcpServer->ignoreIt(idUser);
            return;
        }

        if(method == "Connect"){
            if(s_connectFrontendStatus)
            {
                qDebug() << "[Web3] Sending a signal to gui.";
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
            auto paramsRequest = getParameterMap(query);
            QString id = query.queryItemValue("id");

            if((!s_id.isEmpty() && (s_id.indexOf(id) != -1)) || m_commandListWithoutId.contains(method))
            {
                paramsRequest.insert(Dap::KeysParam::WEB3, QString::number(idUser));

                qDebug() << "[Web3] Responce method: " + method + " id: " + QString::number(idUser);

                sendSignalToService(method, paramsRequest);
                return;
            }
            else
            {
                qWarning()<<"[Web3] Incorrect id";
                doc = _cmdController->processingResult("bad", "Incorrect id");
                _tcpServer->sendResponce(doc.toJson(), idUser);
            }
        }
    }
    qDebug() << "[Web3] There's been some kind of mistake.";
    {
        QJsonObject object = doc.object();
        if(object.contains("status"))
        {
            qDebug() << "[Web3] Responce method: " + method + " status: " + object["status"].toString();
        }

        if(object.contains("errorMsg"))
        {
            qDebug() << "[Web3] Responce method: " + method + " errorMsg: " + object["errorMsg"].toString();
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
    addQueryValue("method", Dap::KeysParam::METHOD);
    addQueryValue("walletName", Dap::KeysParam::WALLET_NAME);
    addQueryValue("nameWallet", Dap::KeysParam::WALLET_NAME);
    addQueryValue("toAddr", Dap::KeysParam::ADDR);
    addQueryValue("addr", Dap::KeysParam::ADDR);
    addQueryValue("net", Dap::KeysParam::NETWORK_NAME);
    addQueryValue("value", Dap::KeysParam::VALUE);
    addQueryValue("tokenName", Dap::KeysParam::TOKEN_NAME);
    addQueryValue("hashTx", Dap::KeysParam::TX_HASH);
    addQueryValue("certType", Dap::KeysParam::CERT_TYPE);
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
    return result;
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
