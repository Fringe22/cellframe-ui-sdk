#include "MempoolCheckCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Mempool/DapMempoolCheckRequest.h"

MempoolCheckCommand::MempoolCheckCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{}

QVariant MempoolCheckCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QJsonObject resultObj;
    QJsonObject mempoolAnswer;
    QString errorMsg;

    // Pass operation context - Request has access to nodeUrl, nodeMode, etc.
    auto requestDoc = DapMempoolCheckRequest(operationContext()).requestToNode(args.toMap());
    auto request = requestDoc.toJsonObject();
    if(!request["errors"].isNull())
    {
        auto errorValue = request.value("errors");
        if(errorValue.isString())
        {
            errorMsg = errorValue.toString();
        }
        else
        {
            QJsonArray errArr = errorValue.toArray();
            QJsonObject errObj = errArr.first().toObject().value("error").toObject();
            errorMsg = errObj.value("message").toString();
        }
    }
    else
    {
        auto resultValue = DapRequestBase::getJsonResult(requestDoc, "mempool check").result.toArray();
        if(resultValue.isEmpty())
        {
            errorMsg = QString("The %1 command's response is empty.").arg("mempool check");
        }
        else
        {
            mempoolAnswer = resultValue.first().toObject();

            if(!mempoolAnswer.value("errors").isNull())
            {
                QJsonArray errArr = mempoolAnswer.value("errors").toArray();
                if (!errArr.isEmpty())
                {
                    errorMsg = errArr.first().toObject().value("message").toString();
                }
            }
        }
    }

    if(!errorMsg.isEmpty())
        qWarning() << "Error." << errorMsg;

    resultObj.insert(RESULT_KEY, mempoolAnswer);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(MempoolCheckCommand, "mempool")
