#include "DapTxCreateProcessor.h"
#include "../DapTransactionProcessorFactory.h"

REGISTER_PROCESSOR(DapTxCreateProcessor, "DapCreateTransactionCommand", "DapTxCreate")

DapTxCreateProcessor::DapTxCreateProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxCreateProcessor::~DapTxCreateProcessor()
{
}

QVariantMap DapTxCreateProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    // // Format transaction creation info based on commands
    // if (nodeTx == "DapGetWallets" || appTx == "DapGetWallets")
    // {
    //     formattedInfo["type"] = "wallet_list";
    //     formattedInfo["title"] = "Get Wallet List";
    //     formattedInfo["description"] = "Retrieving list of available wallets";
    // }
    // else if (nodeTx == "DapGetTransactions" || appTx == "DapGetTransactions")
    // {
    //     formattedInfo["type"] = "transaction_list";
    //     formattedInfo["title"] = "Get Transaction History";
    //     formattedInfo["description"] = QString("Retrieving transactions for address %1 on network %2")
    //         .arg(params.value("addr").toString())
    //         .arg(params.value("net").toString());
    //     formattedInfo["network"] = params.value("net").toString();
    //     formattedInfo["address"] = params.value("addr").toString();
    // }
    // else if (nodeTx == "DapSendTransaction" || appTx == "DapTxCreate")
    // {
    //     QString amount = formatAmount(params.value("value").toString(),
    //                                params.value("tokenName").toString());

    //     formattedInfo["type"] = "send_transaction";
    //     formattedInfo["title"] = "Confirm Transaction";
    //     formattedInfo["description"] = QString("Send %1 from wallet '%2' to address %3 on network %4")
    //         .arg(amount)
    //         .arg(params.value("walletName").toString())
    //         .arg(params.value("addr").toString())
    //         .arg(params.value("net").toString());
    //     formattedInfo["network"] = params.value("net").toString();
    //     formattedInfo["wallet"] = params.value("walletName").toString();
    //     formattedInfo["address"] = params.value("addr").toString();
    //     formattedInfo["token"] = params.value("tokenName").toString();
    //     formattedInfo["value"] = params.value("value").toString();
    //     formattedInfo["amount"] = amount;
    // }

    return formattedInfo;
}
