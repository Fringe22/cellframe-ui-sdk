#include "DapGetWalletAddressesCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapGetWalletAddressesCommand::DapGetWalletAddressesCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

/// Send request to service.
/// @details Performed on the client side.
/// @param arg1...arg10 Parameters.
void DapGetWalletAddressesCommand::requestToService(const QVariant &args)
{

    DapAbstractCommand::requestToService(args);
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWalletAddressesCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QStringList walletAddress;
    QStringList networkList = params[1].split("");
    if(!networkList.isEmpty())
    {
        for(const QString &net : networkList)
        {
            QVariant v_result = cmdList->getWalletInfo(net, params.first());

            // if json :
            if(v_result.type() == QMetaType::QJsonDocument) {
                qWarning() << "NEED JSON PARSING";
                break;
            }

            // if string :
            QString result = v_result.toString();
            QRegExp regex("wallet: (.+)\\s+addr:\\s+(.+)\\s+(balance)|(\\d+.\\d+)\\s\\((\\d+)\\)\\s(\\w+)");

            int pos = 0;
            while((pos = regex.indexIn(result, pos)) != -1)
            {
                if(!regex.cap(2).isEmpty())
                {
                    walletAddress.append(net);
                    walletAddress.append(regex.cap(2));
                }
                pos += regex.matchedLength();
            }
        }
    }

    QJsonArray resultArr;
    for(auto addr: walletAddress)
    {
        resultArr.append(QJsonValue({addr}));
    }
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultArr}}));
    return resultDoc.toJson();
}

void DapGetWalletAddressesCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonArray resultArr = replyObj[RESULT_KEY].toArray();

    QStringList resultList;
    for(int i = 0; i < resultArr.size(); i++)
    {
        resultList.append(resultArr.at(i).toString());
    }

    emit serviceResponded(resultList);
}

