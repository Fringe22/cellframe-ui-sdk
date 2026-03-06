#include "DapDictionaryCommand.h"
#include "RequestValidator/Net/DapNetListChainsRequest.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapListTokensResponse.h"
#include "Response/DapListWalletsResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include "Response/DapVersionResponse.h"
#include <QDataStream>
#include <QByteArray>
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapDictionaryCommand::DapDictionaryCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand{asServiceName, parent}
    , m_dictionary(new HelpDictionaryServiceController)
{
    qDebug()<<"";
}

void DapDictionaryCommand::updateVersionNode(bool isUpdate)
{
    // Get nodeUrl from operation context (filled during command execution)
    QString nodeUrl = QString::fromStdString(m_opContext.nodeUrl);
    if (nodeUrl.isEmpty()) {
        qWarning() << "[DapDictionaryCommand] nodeUrl not available in context, skipping version update";
        return;
    }
    
    Dap::ParamMap request = {{Dap::KeysParam::NODE_URL, m_opContext.nodeUrl}};
    QString version = QString::fromStdString(DapVersionResponse().getVersion(request));
    if(!version.isEmpty() && version != m_dictionary->getNodeVersion())
    {
        m_dictionary->setNodeVersion(std::move(version), isUpdate);
    }
}

void DapDictionaryCommand::updateData()
{
    updateVersionNode();

    updateCerts();
    updateTokens();
    updateMempoolTokens();
    updateChains();
}

DapDictionaryCommand::~DapDictionaryCommand()
{
    delete m_dictionary;
}

void DapDictionaryCommand::initRegularRequestController()
{
    // Note: Version update is now done in respondToClient() when context is available
    // The check for LOCAL mode is no longer needed here as nodeUrl is in context
}

void DapDictionaryCommand::slotUpdateVersionNode()
{
    updateVersionNode();
}

QVariant DapDictionaryCommand::respondToClient(const QVariant &args)
{
    if(!m_dictionary)
    {
        return {};
    }
    QJsonDocument result;
    
    // Extract action from QVariantMap (new format) or QStringList (legacy format)
    QString action;
    if (args.canConvert<QVariantMap>())
    {
        QVariantMap paramsMap = args.toMap();
        action = paramsMap.value("action").toString();
    }
    else if (args.canConvert<QStringList>())
    {
        QStringList params = args.toStringList();
        if (!params.isEmpty())
        {
            action = params[0];
        }
    }
    
    if (action.isEmpty())
    {
        qWarning() << "[DapDictionaryCommand] respondToClient called with empty or invalid params:" << args;
        return {};
    }

    auto getJsonWithHeader = [](const QString& head, const QJsonDocument& doc, const QString& versionNode = "") -> QJsonDocument
    {
        QJsonObject result;
        result["head"] = head;
        result["data"] = doc.object();
        if(!versionNode.isEmpty())
        {
            result["version"] = versionNode;
        }

        return QJsonDocument(result);
    };

    if(action == "getNewDictionary")
    {
        updateVersionNode(false);
        result = getJsonWithHeader("dictionary", m_dictionary->getNewJsonDictionary(), m_dictionary->getNodeVersion());
    }
    else if (action == "getDictionary")
    {
        updateVersionNode(false);
        result = getJsonWithHeader("dictionary", m_dictionary->getJsonDictionary(), m_dictionary->getNodeVersion());
    }
    else if(action == "getData")
    {
        result = getJsonWithHeader("data", getData());
    }
    else if(action == "updateData")
    {
        updateData();
        result = getJsonWithHeader("data", getData());
    }
    else
    {
        qWarning() << "[DapDictionaryCommand] Unknown action:" << action;
        return {};
    }

    QByteArray resByte;
    QDataStream streamer(&resByte, QIODevice::WriteOnly);
    streamer << result;

    return resByte.toHex();
}

QJsonDocument DapDictionaryCommand::getData()
{
    auto stringListToJson = [](const QStringList& list) -> QJsonArray
    {
       QJsonArray jsonArray;
       for(const QString& str: list)
       {
           jsonArray.append(str);
       }
       return jsonArray;
    };

    QJsonObject data;
    Dap::ParamMap request = {{Dap::KeysParam::NODE_URL, m_opContext.nodeUrl}};

    {
        auto walletMap = DapListWalletsResponse().getListWallets_depricated(request);
        QStringList walletKeys;
        for(const auto& [k, v] : walletMap)
            walletKeys.append(QString::fromStdString(k));
        data["wallets"] = stringListToJson(walletKeys);
    }
    /// TODO: to refactor
    /// LOCAL - default

    QStringList netlist;
    {
        auto networks = DapListNetworksResponse().getListNetworks(request);
        for(const auto& n : networks)
            netlist.append(QString::fromStdString(n));
    }

    data["networks"] = stringListToJson(netlist);
    data["pubCertName"] = stringListToJson(m_pubCertName);
    data["privCertName"] = stringListToJson(m_privCertName);

    auto mapStrLToJson = [&stringListToJson](const QMap<QString, QStringList>& chains) -> QJsonArray
    {
        QJsonArray jsonArray;
        QMapIterator<QString, QStringList> it(chains);
        while(it.hasNext())
        {
            it.next();
            QString key = it.key();
            QStringList list = it.value();
            QJsonArray jsonList = stringListToJson(list);
            QJsonObject tmpObject;
            tmpObject["key"] = key;
            tmpObject["data"] = jsonList;
            jsonArray.append(std::move(tmpObject));
        }
        return jsonArray;
    };

    data["chains"] = mapStrLToJson(m_chains);
    data["mempoolTokensTicker"] = mapStrLToJson(m_mempoolTokensTicker);

    auto mapTokenToJson = [&stringListToJson](const QMap<QPair<QString, QString>, QStringList>& tokensTicker) -> QJsonArray
    {
        QJsonArray jsonArray;
        QMapIterator<QPair<QString, QString>, QStringList> it(tokensTicker);
        while(it.hasNext())
        {
            it.next();
            QPair<QString, QString> key = it.key();
            QStringList list = it.value();
            QJsonArray jsonList = stringListToJson(list);
            QJsonObject tmpObject;
            tmpObject["wallet"] = key.first;
            tmpObject["network"] = key.second;
            tmpObject["data"] = jsonList;
            jsonArray.append(std::move(tmpObject));
        }
        return jsonArray;
    };

    data["tokensTicker"] = mapTokenToJson(m_tokensTicker);
    return QJsonDocument(data);
}

void DapDictionaryCommand::updateCerts()
{
    m_pubCertName.clear();
    m_privCertName.clear();
    QDir pubDir(QString::fromStdString(Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR));
    pubDir.setFilter(QDir::Files | QDir::Hidden);
    QStringList files = pubDir.entryList();
    for (int i = 0; i < files.length(); ++i)
    {
        QString s = files[i].remove(".dcert");
        if (s != "." && s != "..")
            m_pubCertName.append(s);
    }

    QDir privDir(QString::fromStdString(Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR));
    privDir.setFilter(QDir::Files | QDir::Hidden);
    files = privDir.entryList();
    for (int i = 0; i < files.length(); ++i)
    {
        QString s = files[i].remove(".dcert");
        if (s != "." && s != "..")
            m_privCertName.append(s);
    }
}

void DapDictionaryCommand::updateTokens()
{
    QMap<QPair<QString, QString>, QStringList> result;
    QStringList walletList;
    
    Dap::ParamMap request = {{Dap::KeysParam::NODE_URL, m_opContext.nodeUrl}};
    {
        auto walletMap = DapListWalletsResponse().getListWallets_depricated(request);
        for(const auto& [k, v] : walletMap)
            walletList.append(QString::fromStdString(k));
    }

    QStringList netList;
    {
        auto networks = DapListNetworksResponse().getListNetworks(request);
        for(const auto& n : networks)
            netList.append(QString::fromStdString(n));
    }

    for(const QString& wallet: std::as_const(walletList))
    {
        for(const QString& net: std::as_const(netList))
        {
            Dap::ParamMap walletRequest = request;
            walletRequest[Dap::KeysParam::NETWORK_NAME] = net.toStdString();
            walletRequest[Dap::KeysParam::WALLET_NAME] = wallet.toStdString();
            auto resultRequest = DapWalletInfoResponse().getWalletInfo(walletRequest);
            QStringList listTicker;
            for(const auto& token: resultRequest.tokenList)
            {
                listTicker.append(QString::fromStdString(token.token));
            }

            if(!listTicker.isEmpty())
            {
                result.insert({wallet, net}, listTicker);
            }
        }
    }
    if(!result.isEmpty())
    {
        m_tokensTicker = std::move(result);
    }
}

void DapDictionaryCommand::updateMempoolTokens()
{
    QMap<QString, QStringList> result;
    
    Dap::ParamMap request = {{Dap::KeysParam::NODE_URL, m_opContext.nodeUrl}};
    QStringList netList;
    {
        auto networks = DapListNetworksResponse().getListNetworks(request);
        for(const auto& n : networks)
            netList.append(QString::fromStdString(n));
    }

    for(const QString& net: std::as_const(netList))
    {
        Dap::ParamMap netRequest = request;
        netRequest[Dap::KeysParam::NETWORK_NAME] = net.toStdString();

        auto resultRequest = DapListTokensResponse().getListTokens(netRequest);

        QStringList listTicker;
        for(const auto& [k, v] : resultRequest)
            listTicker.append(QString::fromStdString(k));

        if(!listTicker.isEmpty())
        {
            result.insert(net, listTicker);
        }
    }
    if(!result.isEmpty())
    {
        m_mempoolTokensTicker = std::move(result);
    }
    else
    {
        qWarning() << "The search for Tickers in the mempool yielded no results";
    }
}

void DapDictionaryCommand::updateChains()
{
    QMap<QString, QStringList> result;
    Dap::ParamMap request = {{Dap::KeysParam::NODE_URL, m_opContext.nodeUrl}};
    QByteArray resultArray(Dap::toQJsonDocument(DapNetListChainsRequest(operationContext()).requestToNode(request)).toJson());
    QString resultRequest(resultArray);

    resultRequest = resultRequest.remove("Networks:\n\t");
    resultRequest = resultRequest.remove(":");
    resultRequest = resultRequest.remove("\n");
    resultRequest = resultRequest.remove("\r");
    QStringList list = resultRequest.split("\t");
    list.removeAll("");

    if (list.isEmpty())
        return;

    QString net;
    QStringList tmpList;
    auto addToResult = [&result, &net, &tmpList]()
    {
        if(!net.isEmpty() && !tmpList.isEmpty())
        {
            result.insert(net, tmpList);
            net.clear();
            tmpList.clear();
        }
    };

    QStringList netlist;
    {
        auto networks = DapListNetworksResponse().getListNetworks(request);
        for(const auto& n : networks)
            netlist.append(QString::fromStdString(n));
    }

    for (int i = 0; i < list.length(); ++i)
    {
        if(netlist.contains(list[i]))
        {
            addToResult();
            net = list[i];
        }
        else if(!list[i].contains('|'))
        {
            tmpList.append(list[i]);
        }
    }
    addToResult();

    if(!result.isEmpty())
    {
        m_chains = std::move(result);
    }
}

REGISTER_COMMAND_READ(DapDictionaryCommand, "general")
