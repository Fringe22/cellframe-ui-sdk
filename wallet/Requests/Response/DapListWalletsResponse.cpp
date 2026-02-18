#include "DapListWalletsResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#include "DapWalletInterface.h"

#define LOG_TAG "DapListWalletsResponse"

static void parseWalletItem(const DapJsonObject& walletObject, std::map<std::string, std::string>& listWallets)
{
    std::string walletVal = walletObject.value("wallet").toString();
    if(walletVal.empty()) return;

    std::string tmpName = walletVal;
    std::string walletName;
    std::string suffix;
    size_t dotPos = tmpName.find('.');
    if(dotPos != std::string::npos)
    {
        walletName = tmpName.substr(0, dotPos);
        suffix = tmpName.substr(dotPos + 1);
    }
    if(suffix != "dwallet") return;

    std::string statusStr = walletObject.value("status").toString();
    if(statusStr.empty())
    {
        dapWarning() << "The result is not a list.";
        return;
    }
    std::string status = statusStr;
    if(status == "protected-inactive")
        status = Dap::WalletStatus::NON_ACTIVE_KEY;
    else if(status == "protected-active")
        status = Dap::WalletStatus::ACTIVE_KEY;
    else if(status == "unprotected")
        status = "";
    else
        return;

    listWallets[walletName] = status;
}

static bool parseWalletItemToEntry(const DapJsonObject& walletObject, WalletListEntry& entry)
{
    std::string walletVal = walletObject.value("wallet").toString();
    if(walletVal.empty()) return false;

    std::string tmpName = walletVal;
    std::string suffix;
    size_t dotPos = tmpName.find('.');
    if(dotPos != std::string::npos)
    {
        entry.name = tmpName.substr(0, dotPos);
        suffix = tmpName.substr(dotPos + 1);
    }
    if(suffix != "dwallet") return false;

    std::string statusStr = walletObject.value("status").toString();
    if(statusStr.empty())
    {
        dapWarning() << "The result is not a list.";
        return false;
    }
    std::string status = statusStr;
    if(status == "protected-inactive")
        status = Dap::WalletStatus::NON_ACTIVE_KEY;
    else if(status == "protected-active")
        status = Dap::WalletStatus::ACTIVE_KEY;
    else if(status == "unprotected")
        status = "";
    else
        return false;

    entry.status = status;
    entry.signs = walletObject.value("signs").toString();
    entry.signDeprecated = DapWalletInterface::isSignDeprecated(entry.signs);
    return true;
}

std::map<std::string, std::string> DapListWalletsResponse::getListWallets_depricated(const Dap::ParamMap& a_params)
{
    std::map<std::string, std::string> listWallets;

    auto respondVar = DapListWalletsRequest::requestToNode(a_params);
    auto respond = getJsonResultDoc(respondVar, "wallet list");

    if(!respond.error.empty())
    {
        dapWarning() << "Get wallet list. Error: " << respond.error;
        return listWallets;
    }

    if(!respond.result.isArray())
        return listWallets;

    DapJsonArray resultArr = respond.result.toArray();
    if(resultArr.isEmpty())
        return listWallets;

    DapJsonValue walletsVal = resultArr.at(0);
    if(!walletsVal.isArray())
        return listWallets;

    DapJsonArray wallets = walletsVal.toArray();
    for(int i = 0; i < wallets.size(); ++i)
    {
        DapJsonValue itemVal = wallets.at(i);
        if(itemVal.isObject())
            parseWalletItem(itemVal.toObject(), listWallets);
    }
    return listWallets;
}

std::vector<WalletListEntry> DapListWalletsResponse::getListWallets(const Dap::ParamMap& a_params)
{
    std::vector<WalletListEntry> walletsArray;

    auto respondVar = DapListWalletsRequest::requestToNode(a_params);
    auto respond = getJsonResultDoc(respondVar, "wallet list");

    if(!respond.error.empty())
    {
        dapWarning() << "Get wallet list. Error: " << respond.error;
        return walletsArray;
    }

    if(!respond.result.isArray())
        return walletsArray;

    DapJsonArray resultArr = respond.result.toArray();
    if(resultArr.isEmpty())
        return walletsArray;

    DapJsonValue walletsVal = resultArr.at(0);
    if(!walletsVal.isArray())
        return walletsArray;

    DapJsonArray wallets = walletsVal.toArray();
    for(int i = 0; i < wallets.size(); ++i)
    {
        DapJsonValue itemVal = wallets.at(i);
        if(!itemVal.isObject()) continue;

        WalletListEntry entry;
        if(parseWalletItemToEntry(itemVal.toObject(), entry))
            walletsArray.push_back(std::move(entry));
    }
    return walletsArray;
}
