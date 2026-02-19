/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapCommandRegistrar.h"
#include "CommandRegistration.h"

// Root level commands
#include "DapActivateClientCommand.h"
#include "DapBlockCountCommand.h"
#include "DapBlockListSignedCommand.h"
#include "DapCheckUrlWithHttpClient.h"
#include "DapCreateOrderValidatorCommand.h"
#include "DapCreateVPNOrder.h"
#include "DapExportLogCommand.h"
#include "DapGetHistoryExecutedCmdCommand.h"
#include "DapHelpDictionaryCommand.h"
#include "DapGetListTokensCommand.h"
#include "DapLedgerTxHashCommand.h"
#include "DapRunCmdCommand.h"
#include "DapSaveHistoryExecutedCmdCommand.h"
#include "DapUpdateLogsCommand.h"

// Certificate Commands
#include "Certificate/AddSignatureToCertificateCommand.h"
#include "Certificate/CopyCertificateCommand.h"
#include "Certificate/CreateCertificateCommand.h"
#include "Certificate/CreateCertificateDirectCommand.h"
#include "Certificate/DapPkeyShowDirectCommand.h"
#include "Certificate/DeleteCertificateCommand.h"
#include "Certificate/DumpCertificateCommand.h"
#include "Certificate/ExportPublicCertificateToFileCommand.h"
#include "Certificate/ExportPublicCertificateToFileDirectCommand.h"
#include "Certificate/ExportPublicCertificateToMempoolCommand.h"
#include "Certificate/GetCertificateListCommand.h"
#include "Certificate/PkeyShowCommand.h"

// History Commands
#include "History/DapGetTxHistoryByTx.h"
#include "History/DapGetWalletHistoryCommand.h"
#include "History/DapTransactionListCommand.h"

// Mempool Commands
#include "Mempool/DapMempoolListCommand.h"
#include "Mempool/MempoolCheckCommand.h"

// Net Commands
#include "Net/DapGetFeeCommand.h"
#include "Net/DapGetListNetworksCommand.h"
#include "Net/DapGetNetworkStatusCommand.h"
#include "Net/DapGetNetworksStateCommand.h"
#include "Net/DapNetIdCommand.h"
#include "Net/DapNetworkGoToCommand.h"

// NetSrv Commands
#include "NetSrv/DapGetListOrdersCommand.h"
#include "NetSrv/DapGetServiceLimitsCommand.h"

// Node Commands
#include "Node/DapAddNodeCommand.h"
#include "Node/DapGetNodeIPCommand.h"
#include "Node/DapGetNodeVersionCommand.h"
#include "Node/DapNodeDel.h"
#include "Node/DapNodeDumpCommand.h"
#include "Node/DapNodeListCommand.h"
#include "Node/DapNodeRestart.h"

// Poll Commands
#include "Poll/DapVoitingDumpCommand.h"
#include "Poll/DapVoitingListCommand.h"

// Queue Commands
#include "Queue/DapCheckQueueTransactionCommand.h"
#include "Queue/DapTransactionsInfoQueueCommand.h"

// Remove Commands
#include "Remove/DapRemoveChainsOrGdbCommand.h"
#include "Remove/DapRemoveTransactionsQueueCommand.h"

// SrvStake Commands
#include "SrvStake/DapCreateStakeOrder.h"
#include "SrvStake/DapGetListKeysCommand.h"
#include "SrvStake/DapGetRewardCommand.h"
#include "SrvStake/DapGetSrvStakeCheck.h"
#include "SrvStake/DapSrvStakeRemove.h"

// TxCond Commands
#include "TxCond/DapTxCondHistoryCommand.h"
#include "TxCond/DapTxCondInfoCommand.h"
#include "TxCond/DapTxCondListCommand.h"

// SrvDex Commands (srv_dex API)
#include "SrvDex/DapGetSrvDexPairsCommand.h"
#include "SrvDex/DapGetSrvDexOrdersCommand.h"
#include "SrvDex/DapGetSrvDexOrderBookCommand.h"
#include "SrvDex/DapGetSrvDexStatusCommand.h"
#include "SrvDex/DapGetSrvDexMarketRateCommand.h"
#include "SrvDex/DapGetSrvDexTvlCommand.h"
#include "SrvDex/DapGetSrvDexSpreadCommand.h"
#include "SrvDex/DapGetSrvDexVolumeCommand.h"
#include "SrvDex/DapGetSrvDexSlippageCommand.h"
#include "SrvDex/DapGetSrvDexHistoryCommand.h"
#include "SrvDex/DapGetSrvDexFindMatchesCommand.h"

// SrvDex Transaction Commands
#include "Transactions/Commands/SrvDex/DapTxSrvDexOrderCreate.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexOrderRemove.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexOrderUpdate.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexPurchase.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexPurchaseMulti.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexPurchaseAuto.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexCancelAll.h"
#include "Transactions/Commands/SrvDex/DapTxSrvDexMigrate.h"

// VPN Commands
#include "VPN/DapGetVpnServerListCommand.h"

// Wallet Commands
#include "Wallet/DapCreatePassForWallet.h"
#include "Wallet/DapCreateWalletCommand.h"
#include "Wallet/DapCreateWalletNodeCommand.h"
#include "Wallet/DapGetListWalletsAppCommand.h"
#include "Wallet/DapGetListWalletsNodeCommand.h"
#include "Wallet/DapGetWalletAddressCommand.h"
#include "Wallet/DapGetWalletInfoCommand.h"
#include "Wallet/DapGetWalletInfoQueueCommand.h"
#include "Wallet/DapMigrateWalletsCommand.h"
#include "Wallet/DapMoveWalletCommand.h"
#include "Wallet/DapRemoveWalletCommand.h"
#include "Wallet/DapWalletActivateOrDeactivateCommand.h"
#include "Wallet/DapWalletSharedInfoCommand.h"
#include "Wallet/DapWalletSharedListCommand.h"

// Web3Commands
#include "Web3Commands/DapGetListNetworkManager.h"
#include "Web3Commands/DapGetListWalletManager.h"
#include "Web3Commands/DapGetWalletInfoManager.h"
#include "Web3Commands/DapGetWalletOutputsCommand.h"

// Transaction Commands
#include "Transactions/Commands/DapTxCond.h"
#include "Transactions/Commands/DapTxCondRefill.h"
#include "Transactions/Commands/DapTxCondRemove.h"
#include "Transactions/Commands/DapTxCreate.h"
#include "Transactions/Commands/DapTxDexOrderCreate.h"
#include "Transactions/Commands/DapTxDexOrderRemove.h"
#include "Transactions/Commands/DapTxDexPurchase.h"
#include "Transactions/Commands/DapTxJson.h"
#include "Transactions/Commands/DapTxOrderStaker.h"
#include "Transactions/Commands/DapTxSharedHold.h"
#include "Transactions/Commands/DapTxSharedRefill.h"
#include "Transactions/Commands/DapTxSharedSign.h"
#include "Transactions/Commands/DapTxSharedTake.h"
#include "Transactions/Commands/DapTxStakeDelegate.h"
#include "Transactions/Commands/DapTxStakeInvalidate.h"
#include "Transactions/Commands/DapTxStakeLock.h"
#include "Transactions/Commands/DapTxStakeTake.h"
#include "Transactions/Commands/DapTxVote.h"
#include "Transactions/Commands/DapTxVoting.h"

// Xchange Commands
#include "Xchange/DapGetXchangeOrdersList.h"
#include "Xchange/DapGetXchangeTokenPair.h"
#include "Xchange/DapGetXchangeTokenPriceAverage.h"
#include "Xchange/DapGetXchangeTokenPriceHistory.h"
#include "Xchange/DapGetXchangeTxList.h"

using namespace CommandExecution;

void DapCommandRegistrar::registerAllCommands()
{
    qDebug() << "[DapCommandRegistrar] Registering all commands...";

    // ======================== READ commands ========================

    // Root level - general
    UnifiedCommandRegistrar<DapActivateClientCommand>("DapActivateClientCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapBlockCountCommand>("DapBlockCountCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapBlockListSignedCommand>("DapBlockListSignedCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapCheckUrlWithHttpClient>("DapCheckUrlWithHttpClient", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapExportLogCommand>("DapExportLogCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetListTokensCommand>("DapGetListTokensCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapHelpDictionaryCommand>("DapHelpDictionaryCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapLedgerTxHashCommand>("DapLedgerTxHashCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapRunCmdCommand>("DapRunCmdCommand", CommandType::Read, "general", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapUpdateLogsCommand>("DapUpdateLogsCommand", CommandType::Read, "general", ApprovalRequirement::None);

    // Root level - history
    UnifiedCommandRegistrar<DapGetHistoryExecutedCmdCommand>("DapGetHistoryExecutedCmdCommand", CommandType::Read, "history", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapSaveHistoryExecutedCmdCommand>("DapSaveHistoryExecutedCmdCommand", CommandType::Read, "history", ApprovalRequirement::None);

    // Certificate - read
    UnifiedCommandRegistrar<DapPkeyShowDirectCommand>("DapPkeyShowDirectCommand", CommandType::Read, "certificate", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DumpCertificateCommand>("DumpCertificateCommand", CommandType::Read, "certificate", ApprovalRequirement::None);
    UnifiedCommandRegistrar<GetCertificateListCommand>("GetCertificateListCommand", CommandType::Read, "certificate", ApprovalRequirement::None);
    UnifiedCommandRegistrar<PkeyShowCommand>("PkeyShowCommand", CommandType::Read, "certificate", ApprovalRequirement::None);

    // History
    UnifiedCommandRegistrar<DapGetTxHistoryByTx>("DapGetTxHistoryByTx", CommandType::Read, "history", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletHistoryCommand>("DapGetWalletHistoryCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapTransactionListCommand>("DapTransactionListCommand", CommandType::Read, "history", ApprovalRequirement::None);

    // Mempool
    UnifiedCommandRegistrar<DapMempoolListCommand>("DapMempoolListCommand", CommandType::Read, "mempool", ApprovalRequirement::None);
    UnifiedCommandRegistrar<MempoolCheckCommand>("MempoolCheckCommand", CommandType::Read, "mempool", ApprovalRequirement::None);

    // Net
    UnifiedCommandRegistrar<DapGetFeeCommand>("DapGetFeeCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetListNetworksCommand>("DapGetListNetworksCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetNetworkStatusCommand>("DapGetNetworkStatusCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetNetworksStateCommand>("DapGetNetworksStateCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapNetIdCommand>("DapNetIdCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapNetworkGoToCommand>("DapNetworkGoToCommand", CommandType::Read, "network", ApprovalRequirement::None);

    // NetSrv
    UnifiedCommandRegistrar<DapGetListOrdersCommand>("DapGetListOrdersCommand", CommandType::Read, "network", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetServiceLimitsCommand>("DapGetServiceLimitsCommand", CommandType::Read, "network", ApprovalRequirement::None);

    // Node - read
    UnifiedCommandRegistrar<DapAddNodeCommand>("DapAddNodeCommand", CommandType::Read, "node", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetNodeIPCommand>("DapGetNodeIPCommand", CommandType::Read, "node", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetNodeVersionCommand>("DapGetNodeVersionCommand", CommandType::Read, "node", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapNodeDumpCommand>("DapNodeDumpCommand", CommandType::Read, "node", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapNodeListCommand>("DapNodeListCommand", CommandType::Read, "node", ApprovalRequirement::None);

    // Poll
    UnifiedCommandRegistrar<DapVoitingDumpCommand>("DapVoitingDumpCommand", CommandType::Read, "voting", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapVoitingListCommand>("DapVoitingListCommand", CommandType::Read, "voting", ApprovalRequirement::None);

    // Queue
    UnifiedCommandRegistrar<DapCheckQueueTransactionCommand>("DapCheckQueueTransactionCommand", CommandType::Read, "queue", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapTransactionsInfoQueueCommand>("DapTransactionsInfoQueueCommand", CommandType::Read, "transaction", ApprovalRequirement::None);

    // SrvStake - read
    UnifiedCommandRegistrar<DapGetListKeysCommand>("DapGetListKeysCommand", CommandType::Read, "staking", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetRewardCommand>("DapGetRewardCommand", CommandType::Read, "staking", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvStakeCheck>("DapGetSrvStakeCheck", CommandType::Read, "staking", ApprovalRequirement::None);

    // SrvDex - read (srv_dex API)
    UnifiedCommandRegistrar<DapGetSrvDexPairsCommand>("DapGetSrvDexPairsCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexOrdersCommand>("DapGetSrvDexOrdersCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexOrderBookCommand>("DapGetSrvDexOrderBookCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexStatusCommand>("DapGetSrvDexStatusCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexMarketRateCommand>("DapGetSrvDexMarketRateCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexTvlCommand>("DapGetSrvDexTvlCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexSpreadCommand>("DapGetSrvDexSpreadCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexVolumeCommand>("DapGetSrvDexVolumeCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexSlippageCommand>("DapGetSrvDexSlippageCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexHistoryCommand>("DapGetSrvDexHistoryCommand", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetSrvDexFindMatchesCommand>("DapGetSrvDexFindMatchesCommand", CommandType::Read, "exchange", ApprovalRequirement::None);

    // TxCond
    UnifiedCommandRegistrar<DapTxCondHistoryCommand>("DapTxCondHistoryCommand", CommandType::Read, "conditional", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapTxCondInfoCommand>("DapTxCondInfoCommand", CommandType::Read, "conditional", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapTxCondListCommand>("DapTxCondListCommand", CommandType::Read, "conditional", ApprovalRequirement::None);

    // VPN
    UnifiedCommandRegistrar<DapGetVpnServerListCommand>("DapGetVpnServerListCommand", CommandType::Read, "vpn", ApprovalRequirement::None);

    // Wallet - read
    UnifiedCommandRegistrar<DapGetListWalletsAppCommand>("DapGetListWalletsAppCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetListWalletsNodeCommand>("DapGetListWalletsNodeCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletAddressCommand>("DapGetWalletAddressCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletInfoCommand>("DapGetWalletInfoCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletInfoQueueCommand>("DapGetWalletInfoQueueCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapWalletSharedInfoCommand>("DapWalletSharedInfoCommand", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapWalletSharedListCommand>("DapWalletSharedListCommand", CommandType::Read, "wallet", ApprovalRequirement::None);

    // Web3Commands
    UnifiedCommandRegistrar<DapGetListNetworkManager>("DapGetListNetworkManager", CommandType::Read, "web3", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetListWalletManager>("DapGetListWalletManager", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletInfoManager>("DapGetWalletInfoManager", CommandType::Read, "wallet", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetWalletOutputsCommand>("DapGetWalletOutputsCommand", CommandType::Read, "wallet", ApprovalRequirement::None);

    // Xchange
    UnifiedCommandRegistrar<DapGetXchangeOrdersList>("DapGetXchangeOrdersList", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetXchangeTokenPair>("DapGetXchangeTokenPair", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetXchangeTokenPriceAverage>("DapGetXchangeTokenPriceAverage", CommandType::Read, "exchange", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetXchangeTokenPriceHistory>("DapGetXchangeTokenPriceHistory", CommandType::Read, "history", ApprovalRequirement::None);
    UnifiedCommandRegistrar<DapGetXchangeTxList>("DapGetXchangeTxList", CommandType::Read, "exchange", ApprovalRequirement::None);

    // ======================== WRITE commands (with queue) ========================

    // Transaction Commands
    UnifiedCommandRegistrar<DapTxCond>("DapTxCond", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxCondRefill>("DapTxCondRefill", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxCondRemove>("DapTxCondRemove", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxCreate>("DapTxCreate", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxDexOrderCreate>("DapTxDexOrderCreate", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxDexOrderRemove>("DapTxDexOrderRemove", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxDexPurchase>("DapTxDexPurchase", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxJson>("DapTxJson", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxOrderStaker>("DapTxOrderStaker", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxStakeDelegate>("DapTxStakeDelegate", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxStakeInvalidate>("DapTxStakeInvalidate", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxStakeLock>("DapTxStakeLock", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxStakeTake>("DapTxStakeTake", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxVote>("DapTxVote", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxVoting>("DapTxVoting", CommandType::Write, "transaction");

    // SrvDex Transaction Commands
    UnifiedCommandRegistrar<DapTxSrvDexOrderCreate>("DapTxSrvDexOrderCreate", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexOrderRemove>("DapTxSrvDexOrderRemove", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexOrderUpdate>("DapTxSrvDexOrderUpdate", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexPurchase>("DapTxSrvDexPurchase", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexPurchaseMulti>("DapTxSrvDexPurchaseMulti", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexPurchaseAuto>("DapTxSrvDexPurchaseAuto", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexCancelAll>("DapTxSrvDexCancelAll", CommandType::Write, "exchange");
    UnifiedCommandRegistrar<DapTxSrvDexMigrate>("DapTxSrvDexMigrate", CommandType::Write, "exchange");

    // Shared Funds Commands
    UnifiedCommandRegistrar<DapTxSharedHold>("DapTxSharedHold", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxSharedRefill>("DapTxSharedRefill", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxSharedSign>("DapTxSharedSign", CommandType::Write, "transaction");
    UnifiedCommandRegistrar<DapTxSharedTake>("DapTxSharedTake", CommandType::Write, "transaction");

    // ======================== WRITE commands (no queue) ========================

    // Certificate - write
    UnifiedCommandRegistrar<AddSignatureToCertificateCommand>("AddSignatureToCertificateCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<CopyCertificateCommand>("CopyCertificateCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<CreateCertificateCommand>("CreateCertificateCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<CreateCertificateDirectCommand>("CreateCertificateDirectCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DeleteCertificateCommand>("DeleteCertificateCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<ExportPublicCertificateToFileCommand>("ExportPublicCertificateToFileCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<ExportPublicCertificateToFileDirectCommand>("ExportPublicCertificateToFileDirectCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<ExportPublicCertificateToMempoolCommand>("ExportPublicCertificateToMempoolCommand", CommandType::Write, "certificate", ApprovalRequirement::Optional, QString(), false);

    // Root level - write no queue
    UnifiedCommandRegistrar<DapCreateOrderValidatorCommand>("DapCreateOrderValidatorCommand", CommandType::Write, "general", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapCreateVPNOrder>("DapCreateVPNOrder", CommandType::Write, "vpn", ApprovalRequirement::Optional, QString(), false);

    // Node - write
    UnifiedCommandRegistrar<DapNodeDel>("DapNodeDel", CommandType::Write, "node", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapNodeRestart>("DapNodeRestart", CommandType::Write, "node", ApprovalRequirement::Optional, QString(), false);

    // Remove
    UnifiedCommandRegistrar<DapRemoveChainsOrGdbCommand>("DapRemoveChainsOrGdbCommand", CommandType::Write, "general", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapRemoveTransactionsQueueCommand>("DapRemoveTransactionsQueueCommand", CommandType::Write, "transaction", ApprovalRequirement::Optional, QString(), false);

    // SrvStake - write
    UnifiedCommandRegistrar<DapCreateStakeOrder>("DapCreateStakeOrder", CommandType::Write, "staking", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapSrvStakeRemove>("DapSrvStakeRemove", CommandType::Write, "staking", ApprovalRequirement::Optional, QString(), false);

    // Wallet - write
    UnifiedCommandRegistrar<DapCreatePassForWallet>("DapCreatePassForWallet", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapCreateWalletCommand>("DapCreateWalletCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapCreateWalletNodeCommand>("DapCreateWalletNodeCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapMigrateWalletsCommand>("DapMigrateWalletsCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapMoveWalletCommand>("DapMoveWalletCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapRemoveWalletCommand>("DapRemoveWalletCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);
    UnifiedCommandRegistrar<DapWalletActivateOrDeactivateCommand>("DapWalletActivateOrDeactivateCommand", CommandType::Write, "wallet", ApprovalRequirement::Optional, QString(), false);

    qDebug() << "[DapCommandRegistrar] All commands registered successfully";
}
