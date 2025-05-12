#include "DapGetOnceWalletInfoCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapWalletInfoResponse.h"
#include "node_globals/NodeGlobals.h"

DapGetOnceWalletInfoCommand::DapGetOnceWalletInfoCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapGetOnceWalletInfoCommand::respondToClient(const QVariant &args)
{
    QVariantMap params = args.toMap();

    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    if(params.isEmpty() && params.size() < 2)
    {
        qWarning() << "incoming data does not match the required";
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, {}}}));
        return resultDoc.toJson();
    }

    QJsonObject resultObj;

    auto result = DapWalletInfoResponse().getWalletInfo(params);
    QJsonArray tokenArray;

    for(const auto& token: std::as_const(result.tokenList))
    {
        QJsonObject tokenObj;

        tokenObj.insert(Dap::JsonKeys::NAME, token.token );
        tokenObj.insert("coins", token.coins);

        tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, "");
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, "");
        QString availableDatoshi, availableCoins;

        tokenArray.append(tokenObj);
    }
    resultObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
    resultObj.insert(Dap::JsonKeys::ADDRESS, result.address);
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);


    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetOnceWalletInfoCommand> reg("DapGetOnceWalletInfoCommand");
