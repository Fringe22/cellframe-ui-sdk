#include "DapTransactionListCommand.h"
#include "DapRequestBoundary.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapRequestTypes.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTransactionListCommand"

DapTransactionListCommand::DapTransactionListCommand(const std::string& name)
    : DapGetWalletHistoryCommandBase(name)
{
}

DapJsonValue DapTransactionListCommand::executeCommand(const DapJsonObject& params)
{
    QVariantMap qParams = Dap::toQVariantMap(params);
    dapInfo() << "Get transaction list";

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    QJsonArray txHistory;

    QString net = qParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString addr = qParams.value(Dap::KeysParam::ADDR).toString();

    QSet<QString> hashSet;
    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(Dap::jsonObjectToParamMap(params)));

    QString transactionsResult = getHistory(net, "", addr, netInfo, hashSet, txHistory, qParams);

    if(!transactionsResult.isEmpty())
    {
        dapWarning() << "Error." << transactionsResult.toStdString().c_str();
        resultObject.insert(ERROR_KEY, transactionsResult);
    }

    resultObject.insert(RESULT_KEY, txHistory);

    QJsonDocument qtDoc;
    qtDoc.setObject(resultObject);
    DapJsonDocument dapDoc = DapJsonDocument::fromJson(qtDoc.toJson(QJsonDocument::Compact).toStdString());
    return DapJsonValue(dapDoc.object());
}

REGISTER_COMMAND_READ(DapTransactionListCommand, "history")
