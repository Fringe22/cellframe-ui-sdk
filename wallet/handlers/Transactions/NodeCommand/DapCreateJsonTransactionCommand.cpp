#include "DapCreateJsonTransactionCommand.h"
#include <QFile>
#include "DapPathDefines.h"
#include "handlers/Requests/RequestValidator/DapTxCreateJsonRequest.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

DapCreateJsonTransactionCommand::DapCreateJsonTransactionCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapTransactionBaseCommand(asServicename, parent, asCliPath)
{

}

QVariant DapCreateJsonTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString result, error;

    if (!paramsMap.contains(Dap::KeysParam::JSON))
    {
        error = "Incorrect json data";
        qWarning() << "[DapCreateJsonTransactionCommand] Incorrect json data";
    }
    else
    {
        QJsonDocument jsonCommand = QJsonDocument::fromJson(paramsMap.value(Dap::KeysParam::JSON).toString().toUtf8());
        paramsMap[Dap::KeysParam::JSON] = jsonCommand.toJson();
        // QString path = Dap::UiSdkDefines::DEFAULT_DATA_PATH + "/tx_json.json";
        // QFile file(path);

        // if(file.open(QIODevice::WriteOnly))
        // {
        //     file.write(jsonCommand.toJson());
        //     file.close();
        // }
        // paramsMap.insert(Dap::KeysParam::PATH, path);
        QByteArray resultArray( DapTxCreateJsonRequest().requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultArray);
    }

    QJsonObject resultObject;

    QJsonObject mainResult;

    if(result.contains("successfully") || result.contains("tx_create: true") || result.contains("hash"))
    {
        mainResult.insert(SUCCESS,QJsonValue(true));
        mainResult.insert(MESSAGE,QJsonValue(result));

        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            mainResult.insert(HASH, QJsonValue(match.captured(1)));
        }
    }
    else
    {
        mainResult.insert(SUCCESS,QJsonValue(false));
        mainResult.insert(MESSAGE,QJsonValue(result));
        resultObject.insert(ERROR_KEY, error.isEmpty() ? result : error);
    }
    resultObject.insert(RESULT_KEY, mainResult);
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc;

    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
