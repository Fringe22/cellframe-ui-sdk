#include "DapCreatePassForWallet.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";
    auto paramsMap = args.toMap();

    QString nodeMode = paramsMap[Dap::KeysParam::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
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
        QVariant v_res = cmdList->createPassForWallet(walletName, password);

        QString result = v_res.toString();
        if(result.contains(SUCCESSFULL_MESSAGE))
        {
            isCreated = true;
        }
    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, isCreated ? QString("Success") :  QString("Error, password is not created")}}));
    return resultDoc.toJson();
}
