#include "DapAddWalletCommand.h"
#include "SDKInterface/DapWalletInterface.h"
#include "node_globals/NodeGlobals.h"

const QString DapAddWalletCommand::SUCCESS = "success";
const QString DapAddWalletCommand::MESSAGE = "message";
const QString DapAddWalletCommand::WALLET_NAME = "walletName";

const QString DapAddWalletCommand::SIGNATURE_TYPE = "signatureType";
const QString DapAddWalletCommand::USE_EXISTING = "useExisting";


DapAddWalletCommand::DapAddWalletCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapAddWalletCommand::respondToClient(const QVariant &args)
{
    {
        QVariantMap logMap = args.toMap();
        if(logMap.contains(Dap::KeysParam::WALLET_PASSWORD))
        {
            logMap[Dap::KeysParam::WALLET_PASSWORD] = "****";
        }

        qDebug() << "[" << this->getName() << "] [respondToClient] " << logMap;
    }
    auto paramsMap = args.toMap();
    QString nodeMode = paramsMap[Dap::KeysParam::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString sign = paramsMap[Dap::KeysParam::SIGN].toString();
    QString hash = paramsMap[Dap::KeysParam::HASH].toString();
    QString password = paramsMap[Dap::KeysParam::WALLET_PASSWORD].toString();

    bool isSuccess = false;
    QString message;
    if(nodeMode == Dap::NodeMode::LOCAL_MODE)
    {
        QString resultStr = cmdList->addWallet(paramsMap).toString();
        if(resultStr.contains("successfully created"))
        {
            isSuccess = true;
        }
        else
        {
            message = resultStr;
        }
    }
    else
    {
        QString path = QString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->getWalletPath().c_str());
        auto result = DapWalletInterface::createWallet(walletName, path, sign, hash, password);
        isSuccess = result.first;
        message = result.second;
    }
    QJsonObject resultObj;

    if(isSuccess)
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Wallet successfully created"));
        resultObj.insert(WALLET_NAME,QJsonValue(walletName));
        qDebug() << "[DapAddWalletCommand] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        ///TODO It is necessary to correct the error output.
        // QString failureMessage;
        // if(resultStr.contains("message:"))
        //     failureMessage = resultStr.split("message:").at(1).split("\n").at(0);
        // else
        //     failureMessage = resultStr;

        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(message));
        qDebug() << QString("[DapAddWalletCommand] The wallet was not created. wallet: %1, messgae %2").arg(walletName,message);

    }

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}
