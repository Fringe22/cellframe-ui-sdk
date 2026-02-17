#include "DapVersionResponse.h"

DapVersionResponse::DapVersionResponse(QObject *parent)
    : DapVersionRequest(parent)
{}

DapVersionResponse::DapVersionResponse(const OperationContext& context, QObject *parent)
    : DapVersionRequest(context, parent)
{}

QString DapVersionResponse::getVersion(const QVariantMap &a_params)
{
    auto resultJson = requestToNode(a_params);
    auto resultStruct = getJsonResult(resultJson, "getVersion");

    auto result = resultStruct.result;
    if(result.isNull())
    {
        qWarning() << "[getVersion] The result block is empty, possibly an error.";
        return "";
    }
    if(!result.isArray())
    {
        qWarning() << "[getVersion] the output is not a list.";
        return "";
    }
    auto arrayRespond = result.toArray();
    if(arrayRespond.isEmpty())
    {
        qWarning() << "[getVersion] array is empty.";
        return "";
    }
    auto object = arrayRespond[0].toObject();
    if(object.contains("status"))
    {
        QString status = object.value("status").toString().trimmed();
        QStringList list = status.split(" ");
        if(!list.isEmpty())
        {
            return list.back();
        }
    }
    return "";
}
