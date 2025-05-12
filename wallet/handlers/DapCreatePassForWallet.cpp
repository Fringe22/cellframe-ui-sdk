#include "DapCreatePassForWallet.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Wallet/DapConvertWalletRequest.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";
    auto paramsMap = args.toMap();

    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString path = paramsMap[Dap::KeysParam::WALLET_PATH].toString();
    QString password = paramsMap[Dap::KeysParam::WALLET_PASSWORD].toString();

    bool isNodeWallet = paramsMap[Dap::KeysParam::IS_NODE_WALLET].toBool();

    bool isCreated = false;
    if(!isNodeWallet)
    {
        isCreated = DapWalletInterface::addPasswordWallet(path, walletName, password);
    }
    else
    {
        QVariant v_res = DapConvertWalletRequest().requestToNode(paramsMap);
        QByteArray byteArray = v_res.toJsonDocument().toJson();

        QString result(byteArray);
        if(result.contains(SUCCESSFULL_MESSAGE))
        {
            isCreated = true;
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, isCreated ? QString("Success") :  QString("Error, password is not created")}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCreatePassForWallet> reg("DapCreatePassForWallet");
