#include "DapAbstractCommand.h"
#include "DapCoin.h"
#include "DapExpConvert.h"
#include "Response/DapFeeResponse.h"
#include "Helpers/DapRequestTypes.h"
#include <functional>

DapAbstractCommand::DapAbstractCommand(const QString &asServiceName, QObject *parent)
    : QObject()
    , m_parent(parent)
    , m_sName(asServiceName)
{
    connect(this, &DapAbstractCommand::toDataSignal, this, &DapAbstractCommand::replyToClient);
}

Q_DECLARE_METATYPE(QVariantMap);

QVariant DapAbstractCommand::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient] " << args;
    return QVariant();
}

void DapAbstractCommand::replyToClient(const QVariant &args)
{
    QVariant result = respondToClient(args);

    emit dataGetedSignal(std::move(result));
}

QString DapAbstractCommand::getParamsByKey(const QString& key, const  QStringList& params)
{
    if(!params.contains(key))
    {
        return QString();
    }
    int index = params.indexOf(key);
    int size = params.size();
    if(index + 1 >=  size)
    {
        qWarning() << "[DapAbstractCommand] There are not enough parameters";
        return QString();
    }
    return params[index + 1];
}

QString DapAbstractCommand::checkFeeInfo(QVariantMap &data)
{
    if(!data.contains(Dap::KeysParam::FEE) || !data.contains(Dap::KeysParam::FEE_NET_ADDR))
    {
        if(!data.contains(Dap::KeysParam::NETWORK_NAME))
        {
            return "The network is not specified.";
        }
        QString network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
        QString nodeUrl = data.value(Dap::KeysParam::NODE_URL).toString();

        // Convert QVariantMap to Dap::ParamMap for C++ boundary
        Dap::ParamMap cppParams;
        for(auto it = data.constBegin(); it != data.constEnd(); ++it)
        {
            cppParams[it.key().toStdString()] = it.value().toString().toStdString();
        }
        auto fee = DapFeeResponse().getFee(cppParams);
        QString feeDatoshi;
        if(!fee.validatorFeeList["median"].datoshi.empty())
        {
            if(!data.contains(Dap::KeysParam::FEE))
            {
                feeDatoshi = QString::fromStdString(fee.validatorFeeList["median"].datoshi);
            }
            else
            {
                QString feeStr = data.value(Dap::KeysParam::FEE).toString();
                Dap::Coin coin(feeStr.toStdString());
                feeDatoshi = QString::fromStdString(coin.toDatoshiString());
            }
            if(!data.contains(Dap::KeysParam::FEE))
            {
                data.insert(Dap::KeysParam::FEE,             feeDatoshi);
            }
            data.insert(Dap::KeysParam::FEE_NET,         QString::fromStdString(fee.netDatoshi));
            data.insert(Dap::KeysParam::FEE_NET_ADDR,    QString::fromStdString(fee.netAddr));
            data.insert(Dap::KeysParam::TOKEN_NATIVE,    QString::fromStdString(fee.valTicker));
        }
        else if(!data.contains(Dap::KeysParam::FEE))
        {
            return "There is no information about the validator's commission";
        }
    }
    return QString();
}

DapAbstractCommand::NodeErrorResult DapAbstractCommand::collectNodeErrors(const QJsonObject& request)
{
    NodeErrorResult result;

    // Check top-level errors (from Request validation)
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

    // Check errors in result array
    QJsonArray resultArr = request.value("result").toArray();
    if(resultArr.isEmpty())
    {
        return result;
    }

    // Recursive function to collect errors
    std::function<void(const QJsonValue&, QJsonArray&)> collectErrors;
    collectErrors = [&collectErrors](const QJsonValue& errorsValue, QJsonArray& outErrors)
    {
        if(errorsValue.isString())
        {
            QJsonObject errObj;
            errObj.insert("message", errorsValue.toString());
            outErrors.append(errObj);
        }
        else if(errorsValue.isArray())
        {
            QJsonArray errArray = errorsValue.toArray();
            for(int i = 0; i < errArray.count(); ++i)
            {
                QJsonValue errItem = errArray.at(i);
                if(errItem.isObject())
                {
                    QJsonObject errObj = errItem.toObject();
                    // Check for nested errors
                    if(errObj.contains("errors"))
                    {
                        collectErrors(errObj.value("errors"), outErrors);
                    }
                    else if(errObj.contains("message"))
                    {
                        outErrors.append(errObj);
                    }
                }
                else if(errItem.isString())
                {
                    QJsonObject errObj;
                    errObj.insert("message", errItem.toString());
                    outErrors.append(errObj);
                }
            }
        }
    };

    // Iterate all result items and collect errors
    for(int i = 0; i < resultArr.count(); ++i)
    {
        QJsonValue item = resultArr.at(i);
        if(!item.isObject()) continue;
        QJsonObject itemObj = item.toObject();

        if(itemObj.contains("errors"))
        {
            collectErrors(itemObj.value("errors"), result.errors);
        }
    }

    // Build message from collected errors
    if(!result.errors.isEmpty())
    {
        result.hasErrors = true;
        QStringList messages;
        for(int i = 0; i < result.errors.count(); ++i)
        {
            QJsonObject errObj = result.errors.at(i).toObject();
            QString errMsg = errObj.value("message").toString();
            int errCode = errObj.value("code").toInt(-1);

            if(errCode >= 0)
            {
                messages << QString("[%1] %2").arg(QString::number(errCode), errMsg);
            }
            else
            {
                messages << errMsg;
            }
        }
        result.message = messages.join("; ");
    }

    return result;
}

// OperationContext serialization moved to Core/OperationContext.cpp
