#include "DapCommandRegistrar.h"

#include "handlers/Factory/DapWorkerFactory.h"

#include "handlers/DapActivateClientCommand.h"
#include "handlers/DapCertificateManagerCommands.h"
#include "handlers/DapUpdateLogsCommand.h"
#include "handlers/DapCreateWalletCommand.h"
#include "handlers/DapCreateWalletNodeCommand.h"
#include "handlers/DapRemoveWalletCommand.h"
#include "handlers/DapGetWalletInfoCommand.h"
#include "handlers/DapGetNetworkStatusCommand.h"
#include "handlers/DapNetworkGoToCommand.h"
#include "handlers/DapGetListNetworksCommand.h"
#include "handlers/DapExportLogCommand.h"
#include "handlers/DapGetWalletAddressCommand.h"
#include "handlers/DapGetWalletHistoryCommand.h"
#include "handlers/DapRunCmdCommand.h"
#include "handlers/DapGetHistoryExecutedCmdCommand.h"
#include "handlers/DapSaveHistoryExecutedCmdCommand.h"
#include "handlers/DapGetListOrdersCommand.h"
#include "handlers/DapGetNetworksStateCommand.h"
#include "handlers/DapGetListWalletsAppCommand.h"
#include "handlers/DapGetListWalletsNodeCommand.h"
#include "handlers/DapGetListTokensCommand.h"
#include "handlers/DapGetXchangeTxList.h"
#include "handlers/DapGetXchangeOrdersList.h"
#include "handlers/DapGetXchangeTokenPair.h"
#include "handlers/DapGetXchangeTokenPriceAverage.h"
#include "handlers/DapGetXchangeTokenPriceHistory.h"
#include "handlers/DapDictionaryCommand.h"
#include "handlers/DapWalletActivateOrDeactivateCommand.h"
#include "handlers/DapNodeRestart.h"
#include "handlers/DapRemoveChainsOrGdbCommand.h"
#include "handlers/DapGetFeeCommand.h"
#include "handlers/DapCreatePassForWallet.h"
#include "handlers/DapCreateVPNOrder.h"
#include "handlers/DapRemoveTransactionsQueueCommand.h"
#include "handlers/DapAddNodeCommand.h"
#include "handlers/DapCheckQueueTransactionCommand.h"
#include "handlers/DapNodeListCommand.h"
#include "handlers/MempoolCheckCommand.h"
#include "handlers/DapCreateStakeOrder.h"
#include "handlers/DapGetListKeysCommand.h"
#include "handlers/DapMoveWalletCommand.h"
#include "handlers/DapNetIdCommand.h"
#include "handlers/DapMempoolListCommand.h"
#include "handlers/DapTransactionListCommand.h"
#include "handlers/DapLedgerTxHashCommand.h"
#include "handlers/DapNodeDumpCommand.h"
#include "handlers/DapGetNodeIPCommand.h"
#include "handlers/DapGetServiceLimitsCommand.h"
#include "handlers/DapVoitingListCommand.h"
#include "handlers/DapVoitingDumpCommand.h"

#include "handlers/Transactions/NodeCommand/DapCreateTransactionCommand.h"
#include "handlers/Transactions/NodeCommand/DapOrderCreateStakerCommand.h"
#include "handlers/Transactions/NodeCommand/DapTXCondCreateCommand.h"
#include "handlers/Transactions/NodeCommand/DapCreateJsonTransactionCommand.h"
#include "handlers/Transactions/NodeCommand/DapSrvStakeDelegateCommand.h"
#include "handlers/Transactions/NodeCommand/DapStakeLockHoldCommand.h"
#include "handlers/Transactions/NodeCommand/DapStakeLockTakeCommand.h"
#include "handlers/Transactions/NodeCommand/DapSrvStakeInvalidate.h"
#include "handlers/Transactions/NodeCommand/DapVoitingCreateCommand.h"
#include "handlers/Transactions/NodeCommand/DapVoitingVoteCommand.h"
#include "handlers/Transactions/NodeCommand/DapXchangeOrderCreate.h"
#include "handlers/Transactions/NodeCommand/DapXchangeOrderRemove.h"
#include "handlers/Transactions/NodeCommand/DapXchangeOrderPurchase.h"
#include "handlers/DapTransactionsInfoQueueCommand.h"
#include "handlers/DapNodeDel.h"
#include "handlers/DapSrvStakeRemove.h"
#include "handlers/DapMigrateWalletsCommand.h"
#include "handlers/DapGetNodeVersionCommand.h"
#include "handlers/DapCheckUrlByHttplib.h"

#include "handlers/Transactions/Commands/DapTxCreate.h"
#include "handlers/Transactions/Commands/DapTxDexOrderCreate.h"
#include "handlers/Transactions/Commands/DapTxStakeLock.h"
#include "handlers/Transactions/Commands/DapTxStakeTake.h"
#include "handlers/Transactions/Commands/DapTxVoting.h"
#include "handlers/Transactions/Commands/DapTxCond.h"
#include "handlers/Transactions/Commands/DapTxVote.h"
#include "handlers/Transactions/Commands/DapTxStakeInvalidate.h"
#include "handlers/Transactions/Commands/DapTxStakeDelegate.h"
#include "handlers/Transactions/Commands/DapTxJson.h"
#include "handlers/Transactions/Commands/DapTxDexPurchase.h"
#include "handlers/Transactions/Commands/DapTxDexOrderRemove.h"
#include "handlers/Transactions/Commands/DapTxOrderStaker.h"

#include "handlers/Web3Commands/DapGetListWalletManager.h"
#include "handlers/Web3Commands/DapGetListNetworkManager.h"
#include "handlers/Web3Commands/DapGetWalletOutputsCommand.h"
#include "handlers/stackCommand/DapCommandStackManager.h"

void DapCommandRegistrar::commandRegistrar()
{
    DapWorkerAutoRegistrar<DapActivateClientCommand>("DapActivateClientCommand");
    DapWorkerAutoRegistrar<DapAddNodeCommand>("DapAddNodeCommand");
    DapWorkerAutoRegistrar<DapCertificateManagerCommands>("DapCertificateManagerCommands");
    DapWorkerAutoRegistrar<DapCheckQueueTransactionCommand>("DapCheckQueueTransactionCommand");
    DapWorkerAutoRegistrar<DapCommandStackManager>("DapCommandStackManager");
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
    DapWorkerAutoRegistrar<DapGetWalletInfoCommand>("DapGetWalletInfoCommand");
    DapWorkerAutoRegistrar<DapGetWalletOutputsCommand>("DapGetWalletOutputsCommand");
    DapWorkerAutoRegistrar<DapLedgerTxHashCommand>("DapLedgerTxHashCommand");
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
    DapWorkerAutoRegistrar<DapCheckUrlByHttplib>("DapCheckUrlByHttplib");
    DapWorkerAutoRegistrar<DapUpdateLogsCommand>("DapUpdateLogsCommand");
}



