#include "DapAbstractCommand.h"
#include "DapCoin.h"
#include "Response/DapFeeResponse.h"
#include "Helpers/DapRequestTypes.h"
#include <algorithm>
#include <functional>

#define LOG_TAG "DapAbstractCommand"

DapAbstractCommand::DapAbstractCommand(const std::string& name)
    : m_name(name)
{
}

DapJsonValue DapAbstractCommand::executeCommand(const DapJsonObject& params)
{
    dapDebug() << "[" << m_name << "] [executeCommand]";
    return DapJsonValue();
}

std::string DapAbstractCommand::getParamsByKey(const std::string& key, const std::vector<std::string>& params)
{
    auto it = std::find(params.begin(), params.end(), key);
    if(it == params.end())
    {
        return {};
    }
    auto idx = static_cast<size_t>(std::distance(params.begin(), it));
    if(idx + 1 >= params.size())
    {
        dapWarning() << "There are not enough parameters";
        return {};
    }
    return params[idx + 1];
}

std::string DapAbstractCommand::checkFeeInfo(DapJsonObject& data)
{
    if(!data.contains(Dap::KeysParam::FEE) || !data.contains(Dap::KeysParam::FEE_NET_ADDR))
    {
        if(!data.contains(Dap::KeysParam::NETWORK_NAME))
        {
            return "The network is not specified.";
        }

        Dap::ParamMap cppParams = Dap::jsonObjectToParamMap(data);
        auto fee = DapFeeResponse().getFee(cppParams);
        std::string feeDatoshi;
        if(!fee.validatorFeeList["median"].datoshi.empty())
        {
            if(!data.contains(Dap::KeysParam::FEE))
            {
                feeDatoshi = fee.validatorFeeList["median"].datoshi;
            }
            else
            {
                std::string feeStr = data.value(Dap::KeysParam::FEE).toString();
                Dap::Coin coin(feeStr);
                feeDatoshi = coin.toDatoshiString();
            }
            if(!data.contains(Dap::KeysParam::FEE))
            {
                data.insert(Dap::KeysParam::FEE, feeDatoshi);
            }
            data.insert(Dap::KeysParam::FEE_NET, fee.netDatoshi);
            data.insert(Dap::KeysParam::FEE_NET_ADDR, fee.netAddr);
            data.insert(Dap::KeysParam::TOKEN_NATIVE, fee.valTicker);
        }
        else if(!data.contains(Dap::KeysParam::FEE))
        {
            return "There is no information about the validator's commission";
        }
    }
    return {};
}

DapAbstractCommand::NodeErrorResult DapAbstractCommand::collectNodeErrors(const DapJsonObject& request)
{
    NodeErrorResult result;

    if(request.contains("errors"))
    {
        result.hasErrors = true;
        result.message = request.value("errors").toString();
        return result;
    }

    if(!request.contains("result"))
    {
        result.hasErrors = true;
        result.message = "The result block was not found.";
        return result;
    }

    DapJsonArray resultArr = request.value("result").toArray();
    if(resultArr.isEmpty())
    {
        return result;
    }

    std::function<void(const DapJsonValue&, DapJsonArray&)> collectErrors;
    collectErrors = [&collectErrors](const DapJsonValue& errorsValue, DapJsonArray& outErrors)
    {
        if(errorsValue.isString())
        {
            DapJsonObject errObj;
            errObj.insert("message", errorsValue.toString());
            outErrors.append(DapJsonValue(errObj));
        }
        else if(errorsValue.isArray())
        {
            DapJsonArray errArray = errorsValue.toArray();
            for(int i = 0; i < errArray.size(); ++i)
            {
                DapJsonValue errItem = errArray.at(i);
                if(errItem.isObject())
                {
                    DapJsonObject errObj = errItem.toObject();
                    if(errObj.contains("errors"))
                    {
                        collectErrors(errObj.value("errors"), outErrors);
                    }
                    else if(errObj.contains("message"))
                    {
                        outErrors.append(DapJsonValue(errObj));
                    }
                }
                else if(errItem.isString())
                {
                    DapJsonObject errObj;
                    errObj.insert("message", errItem.toString());
                    outErrors.append(DapJsonValue(errObj));
                }
            }
        }
    };

    for(int i = 0; i < resultArr.size(); ++i)
    {
        DapJsonValue item = resultArr.at(i);
        if(!item.isObject()) continue;
        DapJsonObject itemObj = item.toObject();

        if(itemObj.contains("errors"))
        {
            collectErrors(itemObj.value("errors"), result.errors);
        }
    }

    if(!result.errors.isEmpty())
    {
        result.hasErrors = true;
        std::string messages;
        for(int i = 0; i < result.errors.size(); ++i)
        {
            DapJsonObject errObj = result.errors.at(i).toObject();
            std::string errMsg = errObj.value("message").toString();
            int errCode = errObj.value("code").toInt(-1);

            if(!messages.empty())
            {
                messages += "; ";
            }
            if(errCode >= 0)
            {
                messages += "[" + std::to_string(errCode) + "] " + errMsg;
            }
            else
            {
                messages += errMsg;
            }
        }
        result.message = messages;
    }

    return result;
}
