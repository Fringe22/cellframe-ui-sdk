#include "DapGetWalletAddressCommand.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"
DapGetWalletAddressCommand::DapGetWalletAddressCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetWalletAddressCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();

    QStringList networkList = params.value(Dap::KeysParam::NETWORK_LIST).toStringList();
    QString path = params.value(Dap::KeysParam::WALLET_PATH).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    QJsonArray resultArr;
    for(const auto &net: std::as_const(networkList))
    {
        QString address = DapWalletInterface::getWalletAddress(walletName, path, net);
        if(address.isEmpty())
        {
            continue;
        }
        QJsonObject netAddr;
        netAddr.insert(Dap::KeysParam::NETWORK_NAME, net);
        netAddr.insert(Dap::KeysParam::WALLET_ADDRESS, address);
        resultArr.append(netAddr);
    }
    QJsonObject resultObject;
    resultObject.insert(Dap::KeysParam::WALLET_NAME, walletName);
    resultObject.insert(Dap::KeysParam::RESULT_ARRAY, resultArr);
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObject}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetWalletAddressCommand> reg("DapGetWalletAddressCommand");
