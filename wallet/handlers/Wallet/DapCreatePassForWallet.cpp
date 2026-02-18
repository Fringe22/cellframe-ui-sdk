#include "DapCreatePassForWallet.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Wallet/DapConvertWalletRequest.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    qDebug() << "[" << this->getName() << "] [respondToClient]";
    auto paramsMap = args.toMap();

    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString path = paramsMap[Dap::KeysParam::WALLET_PATH].toString();
    QString password = paramsMap[Dap::KeysParam::WALLET_PASSWORD].toString();

    bool isNodeWallet = paramsMap[Dap::KeysParam::IS_NODE_WALLET].toBool();

    bool isCreated = false;
    if(!isNodeWallet)
    {
        isCreated = DapWalletInterface::addPasswordWallet(path.toStdString(), walletName.toStdString(), password.toStdString());
    }
    else
    {
        auto v_res = DapConvertWalletRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
        QByteArray byteArray = Dap::toQJsonDocument(v_res).toJson();

        QString result(byteArray);
        if(result.contains(SUCCESSFULL_MESSAGE))
        {
            isCreated = true;
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, isCreated ? QString("Success") :  QString("Error, password is not created")}}));
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreatePassForWallet, "wallet")
