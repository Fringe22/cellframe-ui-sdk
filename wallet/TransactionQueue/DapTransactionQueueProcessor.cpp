#include "DapTransactionQueueProcessor.h"
#include <QDebug>
#include "CommandKeys.h"

QMap<QString, void (*)(QJsonObject&, const QVariantMap&)>& DapTransactionQueueProcessor::processors()
{
    static QMap<QString, void (*)(QJsonObject&, const QVariantMap&)> map;
    return map;
}

static bool initializeProcessors()
{
    auto& map = DapTransactionQueueProcessor::processors();
    
    map["DapXchangeOrderRemove"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapTxDexOrderRemove"] = DapTransactionQueueProcessor::processOrderRemove;
    
    qDebug() << "[Queue] [DapTransactionQueueProcessor] Default processors initialized";
    return true;
}

static bool s_processorsInitialized = initializeProcessors();

void DapTransactionQueueProcessor::process(QJsonObject& obj, const QVariantMap& params, const QString& command)
{
    auto& map = processors();
    if(map.contains(command))
        map[command](obj, params);
}

void DapTransactionQueueProcessor::processOrderRemove(QJsonObject& obj, const QVariantMap& params)
{
    qDebug() << "[Queue] [DapTransactionQueueProcessor] Processing order remove transaction";
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    obj.insert("token", tokenSell);
}
