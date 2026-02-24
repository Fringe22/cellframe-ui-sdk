#include "DapAbstractCertificateCommand.h"
#include "CellframeNode.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapAbstractCertificateCommand"

DapAbstractCertificateCommand::DapAbstractCertificateCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonObject DapAbstractCertificateCommand::parseCommonParams(const DapJsonObject& args)
{
    DapJsonObject params;
    params.insert("certName", DapJsonValue(args.value(Dap::KeysParam::CERT_NAME).toString()));
    params.insert("newCertName", DapJsonValue(args.value(Dap::KeysParam::CERT_NAME_NEW).toString()));
    params.insert("certPath", DapJsonValue(args.value(Dap::KeysParam::PATH_CERT).toString()));
    params.insert("certSign", DapJsonValue(args.value(Dap::KeysParam::SIGN_CERT).toString()));
    params.insert("categoryCert", DapJsonValue(args.value(Dap::KeysParam::CATEGORY_CERT).toString()));
    params.insert("network", DapJsonValue(args.value(Dap::KeysParam::NETWORK_NAME).toString()));

    for(const auto& key : args.keys())
    {
        if(!params.contains(key))
        {
            params.insert(key, args.value(key));
        }
    }

    return params;
}

DapJsonObject DapAbstractCertificateCommand::createSuccessResult(const DapJsonValue& data)
{
    DapJsonObject result;
    result.insert("status", DapJsonValue(statusOK()));
    result.insert("errorMessage", DapJsonValue(std::string()));
    result.insert("data", data);
    return result;
}

DapJsonObject DapAbstractCertificateCommand::createErrorResult(const std::string& errorMessage)
{
    DapJsonObject result;
    result.insert("status", DapJsonValue(statusFAIL()));
    result.insert("errorMessage", DapJsonValue(errorMessage));
    result.insert("data", DapJsonObject());
    return result;
}

bool DapAbstractCertificateCommand::isValidCertName(const std::string& certName)
{
    return !certName.empty() && certName.find("..") == std::string::npos;
}

bool DapAbstractCertificateCommand::validateCreateParams(const DapJsonObject& params, std::string& errorMessage)
{
    std::string certName = params.value("certName").toString();
    if(certName.empty())
    {
        certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    }

    std::string certSign = params.value("signCert").toString();
    if(certSign.empty())
    {
        certSign = params.value(Dap::KeysParam::SIGN_CERT).toString();
    }

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name. Name cannot be empty or contain '..'";
        return false;
    }

    if(certSign.empty())
    {
        errorMessage = "Signature type is required for certificate creation";
        return false;
    }

    if(certSign != "sig_dil" && certSign != "sig_falcon" && certSign != "sig_sphincs")
    {
        errorMessage = "Unsupported signature type: " + certSign + ". Supported types: sig_dil, sig_falcon, sig_sphincs";
        return false;
    }

    dapDebug() << "[DapAbstractCertificateCommand] Parameters validated successfully";
    return true;
}

std::string DapAbstractCertificateCommand::requestToNode(const std::string& command)
{
    return cellframe_node::getCellframeNodeInterface("local")->toolCommand(command);
}
