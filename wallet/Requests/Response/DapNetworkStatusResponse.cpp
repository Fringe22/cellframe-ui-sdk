#include "DapNetworkStatusResponse.h"
// #include "CommandType.h"

DapNetworkStatusResponse::DapNetworkStatusResponse(QObject *parent)
    : DapNetworkStatusRequest(parent)
{}

DapNetworkStatusResponse::DapNetworkStatusResponse(const OperationContext& context, QObject *parent)
    : DapNetworkStatusRequest(context, parent)
{}

NetworkSpace::NetworkStatus DapNetworkStatusResponse::getNetworkStatus(const QVariantMap &a_params, QString* errorMessage)
{
    NetworkSpace::NetworkStatus result;

    auto respondCommand = DapNetworkStatusRequest::requestToNode(a_params);
    auto respond = getJsonResult(respondCommand, "net get status");

    auto setErrorMessage = [&](const QString& message)
    {
        if(errorMessage)
        {
            *errorMessage = message;
        }
    };

    if(respond.result.isNull())
    {
        setErrorMessage(QString("Error. %1").arg(getError(respond.error)));
        return result;
    }

    auto resultObj = respond.result.toArray()[0].toObject();

    if(!resultObj.contains("status"))
    {
        setErrorMessage(QString("Error. %1").arg(getError(respond.error)));
        return result;
    }

    auto checkContains = [](const QJsonObject& obj, const QString& key) -> bool
    {
        if(!obj.contains(key))
        {
            qWarning() << QString("There are problems in the output. The parameter with the key '%1' was not found in the response.").arg(key);
            return false;
        }
        else
        {
            return true;
        }
    };

    auto getChainPercent = [](const QJsonObject& obj, const QString& chain) -> double
    {
        double chainPercent = 0.0;
        QJsonObject chainObj = obj[chain].toObject();
        if(chainObj.contains("status"))
        {
            QString status = chainObj.value("status").toString();
            if(status == "synced")
            {
                chainPercent = 100.0;
            }
            else if(status == "not synced")
            {
                chainPercent = 0.0;
            }
            else
            {
                if(chainObj.contains("percent"))
                {
                    bool ok;
                    QString percntStr = chainObj.value("percent").toString();
                    percntStr = percntStr.remove("%").trimmed();
                    chainPercent = percntStr.toDouble(&ok);
                    if(!ok)
                    {
                        qDebug() << "Value of 'percent' is not a number:" << percntStr;
                    }
                }
                else
                {
                    qDebug() << "No have key 'percent' in the chain:" << chain;
                }
            }
        }
        else
        {
            qDebug() << "No have key of chain with name:" << chain;
        }
        return chainPercent;
    };

    auto statusObj = resultObj.value("status").toObject();

    if(checkContains(statusObj, "net"))
    {
        result.network = statusObj["net"].toString();
    }
    if(checkContains(statusObj, "current_addr"))
    {
        result.currentAddress = statusObj.value("current_addr").toString();
    }
    if(checkContains(statusObj, "links"))
    {
        auto linksObj = statusObj.value("links").toObject();
        if(checkContains(linksObj, "active")) result.activeLinks =  QString::number(linksObj.value("active").toInt());
        if(checkContains(linksObj, "required")) result.totalLinks = QString::number(linksObj.value("required").toInt());
    }
    if(checkContains(statusObj, "states"))
    {
        auto statesObj = statusObj.value("states").toObject();
        if(checkContains(statesObj, "current")) result.currantState = statesObj.value("current").toString();
        if(checkContains(statesObj, "target")) result.targetState = statesObj.value("target").toString();
    }
    if(checkContains(statusObj, "processed"))
    {
        double summPercent = 0.0;

        auto syncObj = statusObj.value("processed").toObject();
        if(checkContains(syncObj, "main") && checkContains(syncObj, "zerochain"))
        {
            double mainPercent = getChainPercent(syncObj, "main");
            double zeroPercent = getChainPercent(syncObj, "zerochain");
            summPercent = mainPercent * 0.5f + zeroPercent * 0.5f;
        }
        else
        {
            qDebug() << "No have keys with name of chains";
        }

        result.syncPercent = QString::number(static_cast<int>(std::round(summPercent)));
    }

    if(result.targetState.isEmpty() ||
        result.currantState.isEmpty() ||
        result.currentAddress.isEmpty() ||
        result.network.isEmpty())
    {
        setErrorMessage(QString("There are problems in the output"));
        qWarning() << *errorMessage;
    }

    return result;
}
