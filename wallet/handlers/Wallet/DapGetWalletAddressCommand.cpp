#include "DapGetWalletAddressCommand.h"
#include "DapWalletInterface.h"
#include "Factory/CommandRegistration.h"

DapGetWalletAddressCommand::DapGetWalletAddressCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetWalletAddressCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();

    QStringList networkList = params.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    QString path = params.value(Dap::KeysParam::WALLET_PATH).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    unsigned int res = 0;

    QJsonArray resultArr;
    for(const auto &net: std::as_const(networkList))
    {
        QString address = QString::fromStdString(DapWalletInterface::getWalletAddress(walletName.toStdString(), path.toStdString(), net.toStdString(), res));
        if(address.isEmpty())
        {
            break;
        }
        QJsonObject netAddr;
        netAddr.insert(Dap::KeysParam::NETWORK_NAME, net);
        netAddr.insert(Dap::KeysParam::WALLET_ADDRESS, address);
        resultArr.append(netAddr);
    }
    QJsonObject resultObject;
    resultObject.insert(Dap::KeysParam::WALLET_NAME, walletName);
    resultObject.insert(Dap::KeysParam::RESULT_ARRAY, resultArr);
    QJsonObject mainObject;
    mainObject.insert(RESULT_KEY, resultObject);
    if(resultArr.isEmpty() && res == 2)
    {
        mainObject.insert(ERROR_KEY, QJsonObject{{Dap::JsonKeys::MESSAGE, "Wallet not found"},{Dap::JsonKeys::STATUS, static_cast<int>(res)}});
    }
    QJsonDocument resultDoc(mainObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetWalletAddressCommand, "wallet")
