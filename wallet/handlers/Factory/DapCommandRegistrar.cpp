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
#include "Wallet/DapGetWalletInfoQueueCommand.h"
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
#include "Xchange/DapXchangeOrderRemoveTempCommand.h"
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
#include "Transactions/Commands/DapTxCondRefill.h"
#include "Transactions/Commands/DapTxCondRemove.h"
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

#include "Wallet/DapWalletSharedInfoCommand.h"
#include "Wallet/DapWalletSharedListCommand.h"

// TxCond Commands
#include "TxCond/DapTxCondInfoCommand.h"
#include "TxCond/DapTxCondListCommand.h"

#include "Web3Commands/DapGetListWalletManager.h"
#include "Web3Commands/DapGetListNetworkManager.h"
#include "Web3Commands/DapGetWalletOutputsCommand.h"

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

// SrvDex Transaction Commands (Temporary CLI-based)
#include "SrvDexTxTemporary/DapSrvDexOrderCreateTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexOrderRemoveTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexOrderUpdateTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexPurchaseTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexPurchaseMultiTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexPurchaseAutoTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexCancelAllBySellerTempCommand.h"
#include "SrvDexTxTemporary/DapSrvDexMigrateTempCommand.h"

// VPN Commands
#include "VPN/DapGetVpnServerListCommand.h"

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
    DapWorkerAutoRegistrar<DapCreatePassForWallet>("DapCreatePassForWallet");
    DapWorkerAutoRegistrar<DapCreateStakeOrder>("DapCreateStakeOrder");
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
    DapWorkerAutoRegistrar<DapGetWalletInfoQueueCommand>("DapGetWalletInfoQueueCommand");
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
    DapWorkerAutoRegistrar<DapRemoveChainsOrGdbCommand>("DapRemoveChainsOrGdbCommand");
    DapWorkerAutoRegistrar<DapRemoveTransactionsQueueCommand>("DapRemoveTransactionsQueueCommand");
    DapWorkerAutoRegistrar<DapRemoveWalletCommand>("DapRemoveWalletCommand");
    DapWorkerAutoRegistrar<DapRunCmdCommand>("DapRunCmdCommand");
    DapWorkerAutoRegistrar<DapSaveHistoryExecutedCmdCommand>("DapSaveHistoryExecutedCmdCommand");
    DapWorkerAutoRegistrar<DapSrvStakeRemove>("DapSrvStakeRemove");
    DapWorkerAutoRegistrar<DapTransactionListCommand>("DapTransactionListCommand");
    DapWorkerAutoRegistrar<DapTransactionsInfoQueueCommand>("DapTransactionsInfoQueueCommand");
    DapWorkerAutoRegistrar<DapTxCond>("DapTxCond");
    DapWorkerAutoRegistrar<DapTxCondRefill>("DapTxCondRefill");
    DapWorkerAutoRegistrar<DapTxCondRemove>("DapTxCondRemove");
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
    DapWorkerAutoRegistrar<DapVoitingDumpCommand>("DapVoitingDumpCommand");
    DapWorkerAutoRegistrar<DapVoitingListCommand>("DapVoitingListCommand");
    DapWorkerAutoRegistrar<DapWalletActivateOrDeactivateCommand>("DapWalletActivateOrDeactivateCommand");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPair>("DapGetXchangeTokenPair");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPriceAverage>("DapGetXchangeTokenPriceAverage");
    DapWorkerAutoRegistrar<DapGetXchangeTokenPriceHistory>("DapGetXchangeTokenPriceHistory");
    DapWorkerAutoRegistrar<DapGetXchangeOrdersList>("DapGetXchangeOrdersList");
    DapWorkerAutoRegistrar<DapXchangeOrderRemoveTempCommand>("DapXchangeOrderRemoveTempCommand");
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
    DapWorkerAutoRegistrar<DapWalletSharedInfoCommand>("DapWalletSharedInfoCommand");
    DapWorkerAutoRegistrar<DapWalletSharedListCommand>("DapWalletSharedListCommand");

    // SrvDex Commands Registration (srv_dex API)
    DapWorkerAutoRegistrar<DapGetSrvDexPairsCommand>("DapGetSrvDexPairsCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexOrdersCommand>("DapGetSrvDexOrdersCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexOrderBookCommand>("DapGetSrvDexOrderBookCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexStatusCommand>("DapGetSrvDexStatusCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexMarketRateCommand>("DapGetSrvDexMarketRateCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexTvlCommand>("DapGetSrvDexTvlCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexSpreadCommand>("DapGetSrvDexSpreadCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexVolumeCommand>("DapGetSrvDexVolumeCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexSlippageCommand>("DapGetSrvDexSlippageCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexHistoryCommand>("DapGetSrvDexHistoryCommand");
    DapWorkerAutoRegistrar<DapGetSrvDexFindMatchesCommand>("DapGetSrvDexFindMatchesCommand");

    // SrvDex Transaction Commands Registration
    DapWorkerAutoRegistrar<DapTxSrvDexOrderCreate>("DapTxSrvDexOrderCreate");
    DapWorkerAutoRegistrar<DapTxSrvDexOrderRemove>("DapTxSrvDexOrderRemove");
    DapWorkerAutoRegistrar<DapTxSrvDexOrderUpdate>("DapTxSrvDexOrderUpdate");
    DapWorkerAutoRegistrar<DapTxSrvDexPurchase>("DapTxSrvDexPurchase");
    DapWorkerAutoRegistrar<DapTxSrvDexPurchaseMulti>("DapTxSrvDexPurchaseMulti");
    DapWorkerAutoRegistrar<DapTxSrvDexPurchaseAuto>("DapTxSrvDexPurchaseAuto");
    DapWorkerAutoRegistrar<DapTxSrvDexCancelAll>("DapTxSrvDexCancelAll");
    DapWorkerAutoRegistrar<DapTxSrvDexMigrate>("DapTxSrvDexMigrate");

    // SrvDex Transaction Commands Registration (Temporary CLI-based)
    DapWorkerAutoRegistrar<DapSrvDexOrderCreateTempCommand>("DapSrvDexOrderCreateTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexOrderRemoveTempCommand>("DapSrvDexOrderRemoveTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexOrderUpdateTempCommand>("DapSrvDexOrderUpdateTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexPurchaseTempCommand>("DapSrvDexPurchaseTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexPurchaseMultiTempCommand>("DapSrvDexPurchaseMultiTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexPurchaseAutoTempCommand>("DapSrvDexPurchaseAutoTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexCancelAllBySellerTempCommand>("DapSrvDexCancelAllBySellerTempCommand");
    DapWorkerAutoRegistrar<DapSrvDexMigrateTempCommand>("DapSrvDexMigrateTempCommand");

    // TxCond Commands Registration
    DapWorkerAutoRegistrar<DapTxCondInfoCommand>("DapTxCondInfoCommand");
    DapWorkerAutoRegistrar<DapTxCondListCommand>("DapTxCondListCommand");
    // VPN Commands Registration
    DapWorkerAutoRegistrar<DapGetVpnServerListCommand>("DapGetVpnServerListCommand");
}
