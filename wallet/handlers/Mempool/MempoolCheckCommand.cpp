#include "MempoolCheckCommand.h"
#include "Factory/DapWorkerFactory.h"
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

    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);

    auto requestDoc = DapMempoolCheckRequest().requestToNode(args.toMap());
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

    if(isWeb3)
    {
        if(!errorMsg.isEmpty())
        {
            resultObj.insert(ERROR_KEY, errorMsg);
        }
        else
        {
            QJsonObject data;

            data.insert("chain", mempoolAnswer["chain"].toString());
            data.insert("find", mempoolAnswer["find"].toBool());
            data.insert("hash", mempoolAnswer["datum_hash"].toString());
            data.insert("net", mempoolAnswer["net"].toString());
            data.insert("source", mempoolAnswer["source"].toString());

            // Add atom info if present
            if(mempoolAnswer.contains("atom"))
            {
                data.insert("atom", mempoolAnswer["atom"]);
            }

            // Add datum info if present
            if(mempoolAnswer.contains("datum"))
            {
                data.insert("datum", mempoolAnswer["datum"]);
            }

            resultObj.insert(RESULT_KEY, data);
        }
        addWeb3Result(resultObj, args);
    }
    else
    {
        if(!errorMsg.isEmpty())
            qWarning() << "Error." << errorMsg;

        resultObj.insert(RESULT_KEY, mempoolAnswer);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
