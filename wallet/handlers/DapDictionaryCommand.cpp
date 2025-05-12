#include "DapDictionaryCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Net/DapNetListChainsRequest.h"
#include "handlers/Requests/Response/DapListNetworksResponse.h"
#include "handlers/Requests/Response/DapListTokensResponse.h"
#include "handlers/Requests/Response/DapListWalletsResponse.h"
#include "handlers/Requests/Response/DapWalletInfoResponse.h"
#include "handlers/Requests/Response/DapVersionResponse.h"
#include <QDataStream>
#include <QByteArray>

DapDictionaryCommand::DapDictionaryCommand(const QString &asServiceName, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand{asServiceName, parent, asCliPath}
    , m_dictionary(new HelpDictionaryServiceController)
{
    qDebug()<<"";
}

void DapDictionaryCommand::updateVersionNode(bool isUpdate)
{
    QVariantMap request = {{Dap::KeysParam::NODE_URL,DapNodeMode::getNodeUrl()}};
    QString version = DapVersionResponse().getVersion(request);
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

    if(DapNodeMode::getNodeMode() == DapNodeMode::LOCAL)
    {
        slotUpdateVersionNode();
    }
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
    QStringList params = args.toStringList();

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

    if(params[0] == "getNewDictionary")
    {
        updateVersionNode(false);
        result = getJsonWithHeader("dictionary", m_dictionary->getNewJsonDictionary(), m_dictionary->getNodeVersion());
    }
    else if (params[0] == "getDictionary")
    {
        updateVersionNode(false);
        result = getJsonWithHeader("dictionary", m_dictionary->getJsonDictionary(), m_dictionary->getNodeVersion());
    }
    else if(params[0] == "getData")
    {
        result = getJsonWithHeader("data", getData());
    }
    else if(params[0] == "updateData")
    {
        updateData();
        result = getJsonWithHeader("data", getData());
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
    QVariantMap request = {{Dap::KeysParam::NODE_URL,DapNodeMode::getNodeUrl()}};

    data["wallets"] = stringListToJson(DapListWalletsResponse().getListWallets(request).keys());
    /// TODO: to refactor
    /// LOCAL - default

    QStringList netlist = DapListNetworksResponse().getListNetworks(request);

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
    QDir pubDir(Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR);
    pubDir.setFilter(QDir::Files | QDir::Hidden);
    QStringList files = pubDir.entryList();
    for (int i = 0; i < files.length(); ++i)
    {
        QString s = files[i].remove(".dcert");
        if (s != "." && s != "..")
            m_pubCertName.append(s);
    }

    QDir privDir(Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR);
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
    /// TODO: to refactor
    /// LOCAL - default
    QVariantMap request = {{Dap::KeysParam::NODE_URL,DapNodeMode::getNodeUrl()}};
    walletList = DapListWalletsResponse().getListWallets(request).keys();

    QStringList netList = DapListNetworksResponse().getListNetworks(request);

    for(const QString& wallet: std::as_const(walletList))
    {
        for(const QString& net: std::as_const(netList))
        {
            QVariantMap walletRequest = request;
            walletRequest.insert(Dap::KeysParam::NETWORK_NAME, net);
            walletRequest.insert(Dap::KeysParam::WALLET_NAME, wallet);
            auto resultRequest = DapWalletInfoResponse().getWalletInfo(walletRequest);
            QStringList listTicker;
            for(const auto& token: std::as_const(resultRequest.tokenList))
            {
                listTicker.append(token.token);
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
        /// TODO: to refactor
    /// LOCAL - default
    QVariantMap request = {{Dap::KeysParam::NODE_URL,DapNodeMode::getNodeUrl()}};
    QStringList netList = DapListNetworksResponse().getListNetworks(request);

    for(const QString& net: std::as_const(netList))
    {
        QVariantMap netRequest = request;
        netRequest.insert(Dap::KeysParam::NETWORK_NAME, net);

        auto resultRequest = DapListTokensResponse().getListTokens(netRequest);

        QStringList listTicker = resultRequest.keys();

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
    QVariantMap request = {{Dap::KeysParam::NODE_URL,DapNodeMode::getNodeUrl()}};
    QByteArray resultArray(DapNetListChainsRequest().requestToNode(request).toJsonDocument().toJson());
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

    QStringList netlist = DapListNetworksResponse().getListNetworks(request);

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

static DapWorkerAutoRegistrar<DapDictionaryCommand> reg("DapDictionaryCommand");
