#include "DapAbstractCertificateCommand.h"
#include "CellframeNode.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

DapAbstractCertificateCommand::DapAbstractCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand(asServiceName, parent)
{
}

QVariantMap DapAbstractCertificateCommand::parseCommonParams(const QVariantMap &args)
{
    QVariantMap params;
    
    // Extract common certificate parameters
    params.insert("certName", args.value(Dap::KeysParam::CERT_NAME).toString());
    params.insert("newCertName", args.value(Dap::KeysParam::CERT_NAME_NEW).toString());
    params.insert("certPath", args.value(Dap::KeysParam::PATH_CERT).toString());
    params.insert("certSign", args.value(Dap::KeysParam::SIGN_CERT).toString());
    params.insert("categoryCert", args.value(Dap::KeysParam::CATEGORY_CERT).toString());
    params.insert("network", args.value(Dap::KeysParam::NETWORK_NAME).toString());
    
    // Copy all other parameters for metadata and special cases
    for (auto it = args.constBegin(); it != args.constEnd(); ++it)
    {
        if (!params.contains(it.key()))
        {
            params.insert(it.key(), it.value());
        }
    }
    
    return params;
}

QJsonObject DapAbstractCertificateCommand::createSuccessResult(const QVariant &data)
{
    QJsonObject result;
    result.insert("status", statusOK());
    result.insert("errorMessage", QString());
    result.insert("data", QJsonValue::fromVariant(data));
    
    return result;
}

QJsonObject DapAbstractCertificateCommand::createErrorResult(const QString &errorMessage)
{
    QJsonObject result;
    result.insert("status", statusFAIL());
    result.insert("errorMessage", errorMessage);
    result.insert("data", QJsonObject());
    
    return result;
}

QJsonObject DapAbstractCertificateCommand::createWeb3Result(const QVariant &data, const QVariantMap &params)
{
    Q_UNUSED(params)
    
    QJsonObject result;
    result.insert(RESULT_KEY, QJsonValue::fromVariant(data));
    
    return result;
}

bool DapAbstractCertificateCommand::isValidCertName(const QString &certName)
{
    return !certName.isEmpty() && !certName.contains("..");
}

QString DapAbstractCertificateCommand::requestToNode(const QString& command)
{
    return QString::fromStdString(cellframe_node::getCellframeNodeInterface("local")->toolCommand(command.toStdString()));
}

bool DapAbstractCertificateCommand::isWeb3Request(const QVariantMap &params) const
{
    return params.contains(Dap::KeysParam::WEB3);
} 
