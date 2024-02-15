#include "DapNetworkGoToCommand.h"

#include <QRegularExpression>

const QString DapNetworkGoToCommand::NETWORK_NAME = "name";
const QString DapNetworkGoToCommand::STATE = "state";
const QString DapNetworkGoToCommand::TARGET_STATE = "targetState";

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapNetworkGoToCommand::DapNetworkGoToCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapNetworkGoToCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariant v_result = cmdList->networkGoTo(args);

    if(v_result.type() == QMetaType::QJsonDocument) {
        // if json
        qWarning() << "NEED JSON PARSING";
        //TODO

        QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, {}}});
        return resultDoc.toJson();
    }
    else
    {
        // if string
        QString result = v_result.toString();

        QRegularExpression rx(R"***(Network "(\S+)" go from state (\S+) to (\S+))***");
        QRegularExpressionMatch match = rx.match(result);
        if (!match.hasMatch()) {
            QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, {}}});
            return resultDoc.toJson();
        }
        else
        {
            QJsonObject resultObj{
                {NETWORK_NAME, match.captured(1)},
                {STATE       , match.captured(2)},
                {TARGET_STATE, match.captured(3)}
            };
            QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
            return resultDoc.toJson();
        }
    }
}

void DapNetworkGoToCommand::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();

    if(replyObj[RESULT_KEY].isObject())
    {
        QJsonObject resultObj = replyObj[RESULT_KEY].toObject();
        emit serviceResponded(resultObj);
    }
    else
    {
        emit serviceResponded({});
    }
}
