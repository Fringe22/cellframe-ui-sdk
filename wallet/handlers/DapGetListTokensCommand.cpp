#include "DapGetListTokensCommand.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapListTokensResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"
 
DapGetListTokensCommand::DapGetListTokensCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListTokensCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonArray array;

    /// TODO: to refactor
    /// LOCAL - default
    Dap::ParamMap request = Dap::toParamMap(args.toMap());
    QStringList netlist;
    {
        auto networks = DapListNetworksResponse().getListNetworks(request);
        for(const auto& n : networks)
            netlist.append(QString::fromStdString(n));
    }

    for(const QString &net : std::as_const(netlist))
    {
        QJsonObject obj;
        obj.insert("network", net);
        QJsonArray arrTokens;

        Dap::ParamMap netRequest = request;
        netRequest[Dap::KeysParam::NETWORK_NAME] = net.toStdString();

        auto result = DapListTokensResponse(operationContext()).getListTokens(netRequest);

        /*
             * 1 - token name
             * 2 - type
             * 3 - flags
             * 4 - supply
             * 5 - decimals
             * 6 - auth signs
             */

        for(const auto& [key, item]: result)
        {
            QJsonObject tokenObject;
            tokenObject.insert("name", QString::fromStdString(item.tokenName));
            tokenObject.insert("type", QString::fromStdString(item.type));
            tokenObject.insert("flags", QString::fromStdString(item.flags));

            tokenObject.insert("current_supply", QString::fromStdString(item.supplyCurrent));
            tokenObject.insert("total_supply", QString::fromStdString(item.supplyTotal));
            tokenObject.insert("decimals", QString::fromStdString(item.decimals));
            tokenObject.insert("auth_signs", QString::fromStdString(item.authValid));

            tokenObject.insert("total_emissions", QString::fromStdString(item.totalEmission));
            QJsonObject tsdObj;

            tsdObj.insert("tsd_ticker_from", QString::fromStdString(item.tickerTokenFrom));
            tsdObj.insert("tsd_rate", QString::fromStdString(item.emissionRate));
            tokenObject.insert("tsd", tsdObj);
            QJsonArray signaturesArray;
            for(const auto& status: item.statusList)
            {
                QJsonObject signatureObj;

                signatureObj.insert("sign_key"  , QString::fromStdString(status.hash));
                signatureObj.insert("sign_type" , QString::fromStdString(status.signType));
                signatureObj.insert("sign_size" , QString::fromStdString(status.bytes));

                signaturesArray.append(signatureObj);
            }
            tokenObject.insert("signatures", signaturesArray);

            arrTokens.append(tokenObject);
        }

        obj.insert("tokens", arrTokens);
        array.append(obj);
    }

    QJsonDocument resultDoc;

    resultDoc.setObject(QJsonObject({{RESULT_KEY, array}}));
    return resultDoc.toJson();
}

QString DapGetListTokensCommand::deleteZeros(QString balance)
{
    if(balance == "0") return balance;
    if(balance.length() > 19)
        balance.insert(balance.length()-18,'.');
    else{
        int size = balance.length();
        for(int i = 0; i < 18-size; i++)
            balance.insert(0,'0');
        balance.insert(0,'.');
    }

    while (balance.back() == '0')
        balance.remove(balance.length()-1, 1);
    if (balance.back() == '.')
        balance.remove(balance.length()-1, 1);

    balance.remove( QRegularExpression("^[0]*") );
    if(balance.at(0) == '.')
        balance.insert(0,'0');

    return balance;
}

REGISTER_COMMAND_READ(DapGetListTokensCommand, "general")
