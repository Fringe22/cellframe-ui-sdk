#include "DapWalletAcitiveDeactiveRequest.h"

DapWalletAcitiveDeactiveRequest::DapWalletAcitiveDeactiveRequest(QObject *parent)
    : DapRequestBase(parent)
{}

DapWalletAcitiveDeactiveRequest::DapWalletAcitiveDeactiveRequest(const OperationContext& context, QObject *parent)
    : DapRequestBase(context, parent)
{}

QVariant DapWalletAcitiveDeactiveRequest::requestToNode(const QVariantMap& a_params)
{
    QString nodeUrl = getNodeUrl(a_params);
    QString target = a_params.value(Dap::CommandParamKeys::COMMAND_KEY).toString();
    QString name   = a_params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString pass   = a_params.value(Dap::JsonKeys::PASSWORD).toString();
    QString ttl    = a_params.value(Dap::JsonKeys::TTL).toString();
    if(nodeUrl.isEmpty()) return getError(QString("The nodeUrl name is not specified"));
    if(target.isEmpty()) return getError(QString("The target name is not specified"));
    if(name.isEmpty()) return getError(QString("The wallet name is not specified"));

    bool activate = target == "activate";
    QString password = activate == true ? QString(" -password %1").arg(pass) : "";

    auto command = QString("wallet %1 -w %2%3")
                       .arg(target, name, password); 

    if(activate) command += QString(" -ttl %1").arg(ttl);

    return requestToNodeJSON(command, nodeUrl);
}
