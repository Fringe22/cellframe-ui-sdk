#include "DapTransactionListCommand.h"
#include "DapRequestBoundary.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"

DapTransactionListCommand::DapTransactionListCommand(const QString &asServicename, QObject *parent)
    : DapGetWalletHistoryCommandBase(asServicename, parent)
{
}

QVariant DapTransactionListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();

    qInfo() << "Get transaction list" << params;

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    QJsonArray txHistory;

    QString net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString addr = params.value(Dap::KeysParam::ADDR).toString();

    QSet<QString> hashSet;
    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(Dap::toParamMap(params)));

    QString transactionsResult = getHistory(net, "", addr, netInfo, hashSet, txHistory, params);

    if(!transactionsResult.isEmpty())
    {
        qWarning() << "Error. " << transactionsResult;
        resultObject.insert(ERROR_KEY, transactionsResult);
    }

    resultObject.insert(RESULT_KEY, txHistory);
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapTransactionListCommand, "history")
