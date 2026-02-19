#include "DapGetListWalletsAppCommand.h"
#include "DapWalletInterface.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <vector>

DapGetListWalletsAppCommand::DapGetListWalletsAppCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetListWalletsAppCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonArray walletsArray;
    DapJsonObject resultObject;

    std::vector<std::string> pathVec;
    if(params.contains(Dap::KeysParam::PATH_LIST))
    {
        DapJsonArray pathArr = params.value(Dap::KeysParam::PATH_LIST).toArray();
        for(int i = 0; i < pathArr.size(); ++i)
        {
            pathVec.push_back(pathArr.at(i).toString());
        }
    }
    else if(params.contains(Dap::KeysParam::PATH_WALLET))
    {
        pathVec.push_back(params.value(Dap::KeysParam::PATH_WALLET).toString());
    }
    else
    {
        DapJsonObject errorObject;
        errorObject.insert("message", DapJsonValue(std::string("there are no ways to find wallets.")));
        resultObject.insert(Dap::JsonKeys::ERROR_KEY, DapJsonValue(errorObject));
    }

    if(!pathVec.empty())
    {
        std::string jsonStr = DapWalletInterface::getWalletList(pathVec);
        DapJsonDocument walletsDoc = DapJsonDocument::fromJson(jsonStr);
        walletsArray = walletsDoc.array();
    }

    resultObject.insert(RESULT_KEY, DapJsonValue(walletsArray));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetListWalletsAppCommand, "wallet")
