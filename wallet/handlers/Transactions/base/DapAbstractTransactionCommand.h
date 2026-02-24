#ifndef DAPABSTRACTTRANSACTIONCOMMAND_H
#define DAPABSTRACTTRANSACTIONCOMMAND_H

#include <string>
#include <vector>
#include <map>

#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "dap_chain_net_tx.h"
#include "Transactions/DapTransactionBaseCommand.h"
#include <DapJsonCpp/DapJsonDocument.h>

class DapAbstractTransactionCommand : public DapTransactionBaseCommand
{
public:
    struct NetInfo
    {
        uint64_t netId;
        const char* nativeTicker;
    };

    struct ChainsInfo
    {
        dap_chain_id_t zeroChain;
        dap_chain_id_t mainChain;
    };

    explicit DapAbstractTransactionCommand(const std::string& name);
    virtual ~DapAbstractTransactionCommand();

    DapJsonValue executeCommand(const DapJsonObject& params) override;

    std::string addTsdSection(const std::string& txJson, const DapJsonArray& tsdArray, std::string& errorMessage);
    std::string addSignSection(const std::string& txJson, const std::string& walletName, std::string& errorMessage);
    std::string signTx(const std::string& txJson,
                       const std::string& walletName,
                       const std::string& walletPath,
                       const std::string& network,
                       std::string& errorMessage);
    std::string sendTx(const std::string& json, const std::string& nodeUrl);

    static std::vector<std::string> getUrl(const std::string& sourceUrl);
    static std::string resolveIpFromName(const std::string& domainName);
    static std::string getJsonErrors(const std::string& json);

protected:
    virtual std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) = 0;
    virtual std::string createTx(const DapJsonObject& data);

    static const std::map<std::string, NetInfo> s_netMap;
    static const std::map<std::string, ChainsInfo> s_chainsIdMap;
};

#endif // DAPABSTRACTTRANSACTIONCOMMAND_H
