#include "DapListNetworksResponse.h"

DapListNetworksResponse::DapListNetworksResponse(QObject *parent)
    : DapListNetworksRequest(parent)
{}

DapListNetworksResponse::DapListNetworksResponse(const OperationContext& context, QObject *parent)
    : DapListNetworksRequest(context, parent)
{}

QStringList DapListNetworksResponse::getListNetworks(const QVariantMap &a_params)
{
    auto respondVar = DapListNetworksRequest::requestToNode(a_params);
    auto respond = getJsonResult(respondVar,"net list");
    QString errorMsg = getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "[DapListNetworksResponse] Get net list. Error:" << errorMsg;
        return QStringList();
    }

    if(respond.result.isArray() && respond.result.toArray().first().isObject())
    {
        auto networksObject = respond.result.toArray()[0].toObject();
        auto networksArray = networksObject["networks"].toArray();
        QStringList listNetworks;
        for(const auto& item: std::as_const(networksArray))
        {
            listNetworks.append(item.toString());
        }
        return listNetworks;
    }

    return QStringList();
}
