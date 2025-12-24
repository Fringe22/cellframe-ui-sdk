#ifndef DAPTRANSACTIONQUEUEPROCESSOR_H
#define DAPTRANSACTIONQUEUEPROCESSOR_H

#include <QJsonObject>
#include <QString>
#include <QMap>
#include <QVariantMap>
#include "DapAbstractCommand.h"

class DapTransactionQueueProcessor
{
public:
    // New API: uses OperationContext for full access to context data
    static void process(QJsonObject& obj, const OperationContext& ctx);

    // Specific processors that work with context
    static void processOrderRemove(QJsonObject& obj, const OperationContext& ctx);
    static void processStakeDelegate(QJsonObject& obj, const OperationContext& ctx);
    static void processSharedHold(QJsonObject& obj, const OperationContext& ctx);
    static void processSharedTake(QJsonObject& obj, const OperationContext& ctx);

    static QMap<QString, void (*)(QJsonObject &, const OperationContext&)> &processors();

};

#endif // DAPTRANSACTIONQUEUEPROCESSOR_H 
