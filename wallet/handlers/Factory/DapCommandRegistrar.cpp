#include "DapCommandRegistrar.h"

#include "Factory/DapWorkerFactory.h"

#include "DapActivateClientCommand.h"

// New Certificate Commands
#include "Certificate/GetCertificateListCommand.h"
#include "Certificate/CreateCertificateCommand.h"
#include "Certificate/DumpCertificateCommand.h"
#include "Certificate/ExportPublicCertificateToFileCommand.h"
#include "Certificate/ExportPublicCertificateToMempoolCommand.h"
#include "Certificate/AddSignatureToCertificateCommand.h"
#include "Certificate/DeleteCertificateCommand.h"
#include "Certificate/PkeyShowCommand.h"
#include "Certificate/DapPkeyShowDirectCommand.h"
#include "Certificate/CreateCertificateDirectCommand.h"
#include "Certificate/ExportPublicCertificateToFileDirectCommand.h"
#include "Certificate/CopyCertificateCommand.h"

#include "DapUpdateLogsCommand.h"
#include "Wallet/DapCreateWalletCommand.h"
#include "Wallet/DapCreateWalletNodeCommand.h"
#include "Wallet/DapRemoveWalletCommand.h"
#include "Wallet/DapGetWalletInfoCommand.h"
#include "Net/DapGetNetworkStatusCommand.h"
#include "Net/DapNetworkGoToCommand.h"
#include "Net/DapGetListNetworksCommand.h"
#include "DapExportLogCommand.h"
#include "Wallet/DapGetWalletAddressCommand.h"
#include "History/DapGetWalletHistoryCommand.h"
#include "History/DapGetTxHistoryByTx.h"
#include "DapRunCmdCommand.h"
#include "DapGetHistoryExecutedCmdCommand.h"
#include "DapSaveHistoryExecutedCmdCommand.h"
#include "NetSrv/DapGetListOrdersCommand.h"
#include "Net/DapGetNetworksStateCommand.h"
#include "Wallet/DapGetListWalletsAppCommand.h"
#include "Wallet/DapGetListWalletsNodeCommand.h"
#include "DapGetListTokensCommand.h"
#include "Xchange/DapGetXchangeTxList.h"
#include "Xchange/DapGetXchangeOrdersList.h"
#include "Xchange/DapGetXchangeTokenPair.h"
#include "Xchange/DapGetXchangeTokenPriceAverage.h"
#include "Xchange/DapGetXchangeTokenPriceHistory.h"
#include "DapDictionaryCommand.h"
#include "Wallet/DapWalletActivateOrDeactivateCommand.h"
#include "Node/DapNodeRestart.h"
#include "Remove/DapRemoveChainsOrGdbCommand.h"
#include "Net/DapGetFeeCommand.h"
#include "Wallet/DapCreatePassForWallet.h"
#include "DapCreateVPNOrder.h"
#include "Remove/DapRemoveTransactionsQueueCommand.h"
#include "Node/DapAddNodeCommand.h"
#include "Queue/DapCheckQueueTransactionCommand.h"
#include "Node/DapNodeListCommand.h"
#include "Mempool/MempoolCheckCommand.h"
#include "SrvStake/DapCreateStakeOrder.h"
#include "SrvStake/DapGetListKeysCommand.h"
#include "SrvStake/DapGetRewardCommand.h"
#include "SrvStake/DapGetSrvStakeCheck.h"
#include "Wallet/DapMoveWalletCommand.h"
#include "Net/DapNetIdCommand.h"
#include "Mempool/DapMempoolListCommand.h"
#include "History/DapTransactionListCommand.h"
#include "DapLedgerTxHashCommand.h"
#include "DapBlockCountCommand.h"
#include "DapBlockListSignedCommand.h"
#include "Node/DapNodeDumpCommand.h"
#include "Node/DapGetNodeIPCommand.h"
#include "NetSrv/DapGetServiceLimitsCommand.h"
#include "Poll/DapVoitingListCommand.h"
#include "Poll/DapVoitingDumpCommand.h"

#include "Transactions/NodeCommand/DapCreateTransactionCommand.h"
#include "Transactions/NodeCommand/DapOrderCreateStakerCommand.h"
#include "Transactions/NodeCommand/DapTXCondCreateCommand.h"
#include "Transactions/NodeCommand/DapCreateJsonTransactionCommand.h"
#include "Transactions/NodeCommand/DapSrvStakeDelegateCommand.h"
#include "Transactions/NodeCommand/DapStakeLockHoldCommand.h"
#include "Transactions/NodeCommand/DapStakeLockTakeCommand.h"
#include "Transactions/NodeCommand/DapSrvStakeInvalidate.h"
#include "Transactions/NodeCommand/DapVoitingCreateCommand.h"
#include "Transactions/NodeCommand/DapVoitingVoteCommand.h"
#include "Transactions/NodeCommand/DapXchangeOrderCreate.h"
#include "Transactions/NodeCommand/DapXchangeOrderRemove.h"
#include "Transactions/NodeCommand/DapXchangeOrderPurchase.h"
#include "Queue/DapTransactionsInfoQueueCommand.h"
#include "Node/DapNodeDel.h"
#include "SrvStake/DapSrvStakeRemove.h"
#include "Wallet/DapMigrateWalletsCommand.h"
#include "Node/DapGetNodeVersionCommand.h"
#include "DapCheckUrlWithHttpClient.h"
#include "DapCreateOrderValidatorCommand.h"

#include "Transactions/Commands/DapTxCreate.h"
#include "Transactions/Commands/DapTxDexOrderCreate.h"
#include "Transactions/Commands/DapTxStakeLock.h"
#include "Transactions/Commands/DapTxStakeTake.h"
#include "Transactions/Commands/DapTxVoting.h"
#include "Transactions/Commands/DapTxCond.h"
#include "Transactions/Commands/DapTxVote.h"
#include "Transactions/Commands/DapTxStakeInvalidate.h"
#include "Transactions/Commands/DapTxStakeDelegate.h"
#include "Transactions/Commands/DapTxJson.h"
#include "Transactions/Commands/DapTxDexPurchase.h"
#include "Transactions/Commands/DapTxDexOrderRemove.h"
#include "Transactions/Commands/DapTxOrderStaker.h"

// Shared Funds Commands
#include "Transactions/Commands/DapTxSharedHold.h"
#include "Transactions/Commands/DapTxSharedRefill.h"
#include "Transactions/Commands/DapTxSharedTake.h"
#include "Transactions/Commands/DapTxSharedSign.h"
#include "Transactions/NodeCommand/DapSharedHoldCommand.h"
#include "Transactions/NodeCommand/DapSharedRefillCommand.h"
#include "Transactions/NodeCommand/DapSharedTakeCommand.h"
#include "Transactions/NodeCommand/DapSharedSignCommand.h"
#include "Wallet/DapWalletSharedInfoCommand.h"
#include "Wallet/DapWalletSharedListCommand.h"

#include "Web3Commands/DapGetListWalletManager.h"
#include "Web3Commands/DapGetListNetworkManager.h"
#include "Web3Commands/DapGetWalletOutputsCommand.h"

void DapCommandRegistrar::commandRegistrar()
{
    DapWorkerAutoRegistrar<DapActivateClientCommand>("DapActivateClientCommand");
    DapWorkerAutoRegistrar<DapAddNodeCommand>("DapAddNodeCommand");
    
    // New Certificate Commands - Individual Commands
    DapWorkerAutoRegistrar<AddSignatureToCertificateCommand>("AddSignatureToCertificateCommand");
    DapWorkerAutoRegistrar<CreateCertificateCommand>("CreateCertificateCommand");
    DapWorkerAutoRegistrar<CreateCertificateDirectCommand>("CreateCertificateDirectCommand");
    DapWorkerAutoRegistrar<DeleteCertificateCommand>("DeleteCertificateCommand");
    DapWorkerAutoRegistrar<DumpCertificateCommand>("DumpCertificateCommand");
    DapWorkerAutoRegistrar<ExportPublicCertificateToFileCommand>("ExportPublicCertificateToFileCommand");
    DapWorkerAutoRegistrar<ExportPublicCertificateToFileDirectCommand>("ExportPublicCertificateToFileDirectCommand");
    DapWorkerAutoRegistrar<ExportPublicCertificateToMempoolCommand>("ExportPublicCertificateToMempoolCommand");
    DapWorkerAutoRegistrar<GetCertificateListCommand>("GetCertificateListCommand");
    DapWorkerAutoRegistrar<CopyCertificateCommand>("CopyCertificateCommand");
    DapWorkerAutoRegistrar<PkeyShowCommand>("PkeyShowCommand");
    DapWorkerAutoRegistrar<DapPkeyShowDirectCommand>("DapPkeyShowDirectCommand");
    
    DapWorkerAutoRegistrar<DapCheckQueueTransactionCommand>("DapCheckQueueTransactionCommand");
    DapWorkerAutoRegistrar<DapCreateJsonTransactionCommand>("DapCreateJsonTransactionCommand");
    DapWorkerAutoRegistrar<DapCreatePassForWallet>("DapCreatePassForWallet");
    DapWorkerAutoRegistrar<DapCreateStakeOrder>("DapCreateStakeOrder");
    DapWorkerAutoRegistrar<DapCreateTransactionCommand>("DapCreateTransactionCommand");
    DapWorkerAutoRegistrar<DapCreateVPNOrder>("DapCreateVPNOrder");
    DapWorkerAutoRegistrar<DapCreateWalletCommand>("DapCreateWalletCommand");
    DapWorkerAutoRegistrar<DapCreateWalletNodeCommand>("DapCreateWalletNodeCommand");
    DapWorkerAutoRegistrar<DapDictionaryCommand>("DapDictionaryCommand");
    DapWorkerAutoRegistrar<DapExportLogCommand>("DapExportLogCommand");
    DapWorkerAutoRegistrar<DapGetFeeCommand>("DapGetFeeCommand");
    DapWorkerAutoRegistrar<DapGetHistoryExecutedCmdCommand>("DapGetHistoryExecutedCmdCommand");
    DapWorkerAutoRegistrar<DapGetListKeysCommand>("DapGetListKeysCommand");
    DapWorkerAutoRegistrar<DapGetRewardCommand>("DapGetRewardCommand");
    DapWorkerAutoRegistrar<DapGetSrvStakeCheck>("DapGetSrvStakeCheck");
    DapWorkerAutoRegistrar<DapGetListNetworksCommand>("DapGetListNetworksCommand");
    DapWorkerAutoRegistrar<DapGetListOrdersCommand>("DapGetListOrdersCommand");
    DapWorkerAutoRegistrar<DapGetListTokensCommand>("DapGetListTokensCommand");
    DapWorkerAutoRegistrar<DapGetListWalletManager>("DapGetListWalletManager");
    DapWorkerAutoRegistrar<DapGetListWalletsAppCommand>("DapGetListWalletsAppCommand");
    DapWorkerAutoRegistrar<DapGetListWalletsNodeCommand>("DapGetListWalletsNodeCommand");
    DapWorkerAutoRegistrar<DapGetListNetworkManager>("DapGetListNetworkManager");
    DapWorkerAutoRegistrar<DapGetNetworkStatusCommand>("DapGetNetworkStatusCommand");
    DapWorkerAutoRegistrar<DapGetNetworksStateCommand>("DapGetNetworksStateCommand");
    DapWorkerAutoRegistrar<DapGetNodeIPCommand>("DapGetNodeIPCommand");
    DapWorkerAutoRegistrar<DapGetServiceLimitsCommand>("DapGetServiceLimitsCommand");
    DapWorkerAutoRegistrar<DapGetWalletAddressCommand>("DapGetWalletAddressCommand");
    DapWorkerAutoRegistrar<DapGetWalletHistoryCommand>("DapGetWalletHistoryCommand");
    DapWorkerAutoRegistrar<DapGetTxHistoryByTx>("DapGetTxHistoryByTx");
    DapWorkerAutoRegistrar<DapGetWalletInfoCommand>("DapGetWalletInfoCommand");
    DapWorkerAutoRegistrar<DapGetWalletOutputsCommand>("DapGetWalletOutputsCommand");
    DapWorkerAutoRegistrar<DapLedgerTxHashCommand>("DapLedgerTxHashCommand");
    DapWorkerAutoRegistrar<DapBlockCountCommand>("DapBlockCountCommand");
    DapWorkerAutoRegistrar<DapBlockListSignedCommand>("DapBlockListSignedCommand");
    DapWorkerAutoRegistrar<DapMempoolListCommand>("DapMempoolListCommand");
    DapWorkerAutoRegistrar<DapMigrateWalletsCommand>("DapMigrateWalletsCommand");
    DapWorkerAutoRegistrar<DapMoveWalletCommand>("DapMoveWalletCommand");
    DapWorkerAutoRegistrar<DapNetIdCommand>("DapNetIdCommand");
    DapWorkerAutoRegistrar<DapNetworkGoToCommand>("DapNetworkGoToCommand");
    DapWorkerAutoRegistrar<DapNodeDel>("DapNodeDel");
    DapWorkerAutoRegistrar<DapNodeDumpCommand>("DapNodeDumpCommand");
    DapWorkerAutoRegistrar<DapNodeListCommand>("DapNodeListCommand");
    DapWorkerAutoRegistrar<DapNodeRestart>("DapNodeRestart");
    DapWorkerAutoRegistrar<DapOrderCreateStakerCommand>("DapOrderCreateStakerCommand");
    DapWorkerAutoRegistrar<DapRemoveChainsOrGdbCommand>("DapRemoveChainsOrGdbCommand");
    DapWorkerAutoRegistrar<DapRemoveTransactionsQueueCommand>("DapRemoveTransactionsQueueCommand");
    DapWorkerAutoRegistrar<DapRemoveWalletCommand>("DapRemoveWalletCommand");
    DapWorkerAutoRegistrar<DapRunCmdCommand>("DapRunCmdCommand");
    DapWorkerAutoRegistrar<DapSaveHistoryExecutedCmdCommand>("DapSaveHistoryExecutedCmdCommand");
    DapWorkerAutoRegistrar<DapSrvStakeDelegateCommand>("DapSrvStakeDelegateCommand");
    DapWorkerAutoRegistrar<DapSrvStakeInvalidate>("DapSrvStakeInvalidate");
    DapWorkerAutoRegistrar<DapSrvStakeRemove>("DapSrvStakeRemove");
    DapWorkerAutoRegistrar<DapStakeLockHoldCommand>("DapStakeLockHoldCommand");
    DapWorkerAutoRegistrar<DapStakeLockTakeCommand>("DapStakeLockTakeCommand");
    DapWorkerAutoRegistrar<DapTransactionListCommand>("DapTransactionListCommand");
    DapWorkerAutoRegistrar<DapTransactionsInfoQueueCommand>("DapTransactionsInfoQueueCommand");
    DapWorkerAutoRegistrar<DapTXCondCreateCommand>("DapTXCondCreateCommand");
    DapWorkerAutoRegistrar<DapTxCond>("DapTxCond");
    DapWorkerAutoRegistrar<DapTxCreate>("DapTxCreate");
    DapWorkerAutoRegistrar<DapTxDexOrderCreate>("DapTxDexOrderCreate");
    DapWorkerAutoRegistrar<DapTxDexOrderRemove>("DapTxDexOrderRemove");
    DapWorkerAutoRegistrar<DapTxDexPurchase>("DapTxDexPurchase");
    DapWorkerAutoRegistrar<DapTxJson>("DapTxJson");
    DapWorkerAutoRegistrar<DapTxOrderStaker>("DapTxOrderStaker");
    DapWorkerAutoRegistrar<DapTxStakeDelegate>("DapTxStakeDelegate");
    DapWorkerAutoRegistrar<DapTxStakeInvalidate>("DapTxStakeInvalidate");
    DapWorkerAutoRegistrar<DapTxStakeLock>("DapTxStakeLock");
    DapWorkerAutoRegistrar<DapTxStakeTake>("DapTxStakeTake");
    DapWorkerAutoRegistrar<DapTxVote>("DapTxVote");
    DapWorkerAutoRegistrar<DapTxVoting>("DapTxVoting");
    DapWorkerAutoRegistrar<DapVoitingCreateCommand>("DapVoitingCreateCommand");
    DapWorkerAutoRegistrar<DapVoitingDumpCommand>("DapVoitingDumpCommand");
    DapWorkerAutoRegistrar<DapVoitingListCommand>("DapVoitingListCommand");
    DapWorkerAutoRegistrar<DapVoitingVoteCommand>("DapVoitingVoteCommand");
    DapWorkerAutoRegistrar<DapWalletActivateOrDeactivateCommand>("DapWalletActivateOrDeactivateCommand");
    DapWorkerAutoRegistrar<DapXchangeOrderCreate>("DapXchangeOrderCreate");
    DapWorkerAutoRegistrar<DapXchangeOrderPurchase>("DapXchangeOrderPurchase");
    DapWorkerAutoRegistrar<DapXchangeOrderRemove>("DapXchangeOrderRemove");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPair>("DapGetXchangeTokenPair");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPriceAverage>("DapGetXchangeTokenPriceAverage");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPriceHistory>("DapGetXchangeTokenPriceHistory");
    DapWorkerAutoRegistrar<DapGetXchangeOrdersList>("DapGetXchangeOrdersList");
    DapWorkerAutoRegistrar<DapGetXchangeTxList>("DapGetXchangeTxList");
    DapWorkerAutoRegistrar<MempoolCheckCommand>("MempoolCheckCommand");
    DapWorkerAutoRegistrar<DapGetNodeVersionCommand>("DapGetNodeVersionCommand");
    DapWorkerAutoRegistrar<DapCheckUrlWithHttpClient>("DapCheckUrlWithHttpClient");
    DapWorkerAutoRegistrar<DapUpdateLogsCommand>("DapUpdateLogsCommand");
    DapWorkerAutoRegistrar<DapCreateOrderValidatorCommand>("DapCreateOrderValidatorCommand");

    // Shared Funds Commands Registration
    DapWorkerAutoRegistrar<DapTxSharedHold>("DapTxSharedHold");
    DapWorkerAutoRegistrar<DapTxSharedRefill>("DapTxSharedRefill");
    DapWorkerAutoRegistrar<DapTxSharedTake>("DapTxSharedTake");
    DapWorkerAutoRegistrar<DapTxSharedSign>("DapTxSharedSign");
    DapWorkerAutoRegistrar<DapSharedHoldCommand>("DapSharedHoldCommand");
    DapWorkerAutoRegistrar<DapSharedRefillCommand>("DapSharedRefillCommand");
    DapWorkerAutoRegistrar<DapSharedTakeCommand>("DapSharedTakeCommand");
    DapWorkerAutoRegistrar<DapSharedSignCommand>("DapSharedSignCommand");
    DapWorkerAutoRegistrar<DapWalletSharedInfoCommand>("DapWalletSharedInfoCommand");
    DapWorkerAutoRegistrar<DapWalletSharedListCommand>("DapWalletSharedListCommand");
}
