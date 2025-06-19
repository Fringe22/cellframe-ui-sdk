#include "DapCreateJsonTransactionCommand.h"
#include <QFile>
#include "DapPathDefines.h"
#include "Factory/DapWorkerFactory.h"
#include "RequestValidator/DapTxCreateJsonRequest.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

#define DEBUG qDebug() << "[DapCreateJsonTransactionCommand] "
#define WARNING qWarning() << "[DapCreateJsonTransactionCommand] "

DapCreateJsonTransactionCommand::DapCreateJsonTransactionCommand(const QString &asServicename, QObject *parent)
    : DapTransactionBaseCommand(asServicename, parent)
{

}

QVariant DapCreateJsonTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString result, error;

    auto getErrorResult = [this, &args](const QJsonObject& errorObject, const QJsonObject& result = QJsonObject()) -> QVariant
    {
        QJsonObject resultObject;
        addWeb3Result(resultObject, args);
        resultObject.insert(ERROR_KEY, errorObject);
        QJsonObject infoObject;
        infoObject.insert(Dap::JsonKeys::SUCCESS, false);

        QVariantMap paramsMap = args.toMap();
        infoObject.insert("message", errorObject.value("message"));
        infoObject.insert(Dap::KeysParam::WALLET_ADDRESS, paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString());

        resultObject.insert(RESULT_KEY, infoObject);
        DEBUG << "The transaction has not been sent!";
        DEBUG << "message: " << errorObject.value("message").toString();
        DEBUG << "Params: " << args.toMap();
        if(!result.isEmpty())
        {
            WARNING << "Result: " << QString(QByteArray(QJsonDocument(result).toJson()));
        }
        resultObjectUpdate(resultObject, args.toMap());
        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    };


    if (!paramsMap.contains(Dap::KeysParam::JSON))
    {
        return getErrorResult(QJsonObject({{"message", "Incorrect json data"}}));
    }

    QVariant resultVariant = DapTxCreateJsonRequest().requestToNode(paramsMap);
    QByteArray resultArray(resultVariant.toByteArray());

    QJsonObject txObject = QJsonDocument::fromJson(resultArray).object();

    if(txObject.isEmpty())
    {
        return getErrorResult(QJsonObject({{"message", "No response has been received from the node"}}), txObject);
    }
    if(txObject.contains("error"))
    {
        QString errorMessage = txObject.value("error").toString();
        return getErrorResult(QJsonObject({{"message",errorMessage}}), txObject);
    }
    if(!txObject.contains("result"))
    {
        return getErrorResult(QJsonObject({{"message","There is no result block in the response."}}), txObject);
    }
    auto resultBlock = txObject.value("result");
    if(!resultBlock.isArray() || !resultBlock.toArray().first().isObject())
    {
        return getErrorResult(QJsonObject({{"message","There have been changes in the output of the node."}}), txObject);
    }
    QJsonObject resultTxObject = resultBlock.toArray().first().toObject();

    if(resultTxObject.contains("errors"))
    {
        auto value = resultTxObject.value("errors");
        QString message;
        if(value.isString())
        {
            message = value.toString();
        }
        else if(value.isArray())
        {
            QJsonArray arrayValue = value.toArray();
            if(!arrayValue.isEmpty())
            {
                int count = 1;
                for(const auto& itemValue: arrayValue)
                {
                    message += QString(" %1) %2. ").arg(QString::number(count), itemValue.toString());
                }
            }
        }
        return getErrorResult(QJsonObject({{"message",message}, {"details", resultTxObject}}), resultTxObject);
    }

    QJsonObject infoObject;
    if(resultTxObject.contains("hash"))
    {
        infoObject.insert(Dap::JsonKeys::TX_HASH, resultTxObject.value("hash"));
        infoObject.insert(Dap::JsonKeys::SUCCESS, true);
    }
    else
    {
        infoObject.insert(Dap::JsonKeys::SUCCESS, false);
    }
    resultObjectUpdate(infoObject, args.toMap());
    QJsonObject resultObject;
    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, infoObject);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}
