#include "DapFeeResponse.h"
// #include "CommandType.h"

DapFeeResponse::DapFeeResponse(QObject *parent)
    : DapFeeRequest(parent)
{}

DapFeeResponse::DapFeeResponse(const OperationContext& context, QObject *parent)
    : DapFeeRequest(context, parent)
{}

NetworkSpace::FeeInfoStruct DapFeeResponse::getFee(const QVariantMap &a_params)
{
    auto response = DapFeeRequest::requestToNode(a_params);
    auto request = getJsonResult(response, "get fee");
    NetworkSpace::FeeInfoStruct result;

    auto testJsonBlock = [](bool expression, const QString& message) -> bool
    {
        if(expression)
        {
            qWarning() << QString("[getFee] The output of the node has changed or some kind of error has occurred.(%1)").arg(message);
            return false;
        }
        return true;
    };

    if(!testJsonBlock(request.result.isNull(), "the result block was not found"))
        return result;
    if(!testJsonBlock(!request.result.isArray(), "The block is no longer an array"))
        return result;

    auto mainArray = request.result.toArray();

    if(!testJsonBlock(mainArray.isEmpty(), "the array is empty"))
        return result;
    if(!testJsonBlock(!mainArray[0].toObject().contains("fees"), "the fees block is missing"))
        return result;

    auto fees = mainArray[0].toObject()["fees"].toObject();
    if(!testJsonBlock(!fees.contains("network"), "the network block is missing"))
        return result;

    {
        auto network = fees["network"].toObject();
        if(!testJsonBlock(!network.contains("addr"), "the network addr block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("balance"), "the network balance block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("coins"), "the network coins block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("ticker"), "the network ticker block is missing"))
            return result;

        result.netCoins = network["coins"].toString();
        result.netDatoshi = network["balance"].toString();
        result.netTicker = network["ticker"].toString();
        result.netAddr = network["addr"].toString();
    }

    if(!testJsonBlock(!fees.contains("validators"), "the network block is missing"))
        return result;

    {
        auto validators = fees["validators"].toObject();

        auto getData = [&result, &testJsonBlock, &validators](const QString& blockName)
        {
            auto object = validators[blockName].toObject();
            if(!testJsonBlock(!object.contains("balance"), "the validators balance block is missing"))
                return;
            if(!testJsonBlock(!object.contains("coin"), "the validators coin block is missing"))
                return;
            NetworkSpace::ValidatorItem item;
            item.coin = object["coin"].toString();
            item.datoshi = object["balance"].toString();
            result.validatorFeeList.insert(blockName,item);
        };

        if(!testJsonBlock(!validators.contains("average"), "the validators average block is missing"))
            return result;
        getData("average");

        if(!testJsonBlock(!validators.contains("max"), "the validators balance block is missing"))
            return result;
        getData("max");

        if(!testJsonBlock(!validators.contains("median"), "the validators coins block is missing"))
            return result;
        getData("median");

        if(!testJsonBlock(!validators.contains("min"), "the validators ticker block is missing"))
            return result;
        getData("min");

        if(!testJsonBlock(!validators.contains("token"), "the validators addr block is missing"))
            return result;
        result.valTicker = validators["token"].toString();
    }

    return result;
}
