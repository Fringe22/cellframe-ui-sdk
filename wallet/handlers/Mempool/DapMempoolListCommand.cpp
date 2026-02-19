#include "DapMempoolListCommand.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapMempoolListCommand"

DapMempoolListCommand::DapMempoolListCommand(const std::string& name)
    : DapGetWalletHistoryCommandBase(name)
{
}

DapJsonValue DapMempoolListCommand::executeCommand(const DapJsonObject& params)
{
    QVariantMap qParams = Dap::toQVariantMap(params);

    dapInfo() << "[" LOG_TAG "] Get mempool list" << params.keys().size() << "params";

    DapJsonObject resultObject;
    DapJsonArray txHistory;

    QString net = QString::fromStdString(params.value(Dap::KeysParam::NETWORK_NAME).toString());
    QString addr = QString::fromStdString(params.value(Dap::KeysParam::ADDR).toString());
    QString chain = QString::fromStdString(params.value(Dap::KeysParam::CHAIN).toString());

    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(Dap::jsonObjectToParamMap(params)));
    QSet<QString> hashSet;
    QJsonArray qTxHistory;

    QString mempoolResult = getMempool(net, "", addr, chain, netInfo, hashSet, qTxHistory, qParams);

    if(!mempoolResult.isEmpty())
    {
        dapWarning() << "[" LOG_TAG "] Error." << mempoolResult.toStdString();
        resultObject.insert(ERROR_KEY, mempoolResult.toStdString());
    }

    for(int i = 0; i < qTxHistory.size(); ++i)
    {
        QJsonObject qObj = qTxHistory.at(i).toObject();
        DapJsonObject dapObj;
        for(const QString& key : qObj.keys())
        {
            QJsonValue val = qObj.value(key);
            if(val.isString())
            {
                dapObj.insert(key.toStdString(), val.toString().toStdString());
            }
            else if(val.isDouble())
            {
                dapObj.insert(key.toStdString(), static_cast<int64_t>(val.toDouble()));
            }
            else if(val.isBool())
            {
                dapObj.insert(key.toStdString(), val.toBool());
            }
        }
        txHistory.append(DapJsonValue(dapObj));
    }

    resultObject.insert(RESULT_KEY, txHistory);
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapMempoolListCommand, "mempool")
