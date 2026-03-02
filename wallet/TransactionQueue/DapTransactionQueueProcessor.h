#ifndef DAPTRANSACTIONQUEUEPROCESSOR_H
#define DAPTRANSACTIONQUEUEPROCESSOR_H

#include <QJsonObject>
#include <QString>
#include <QMap>
#include <QVariantMap>

class DapTransactionQueueProcessor
{
public:
    static void process(QJsonObject& obj, const QVariantMap &params, const QString& command);

    static void processOrderRemove(QJsonObject& obj, const QVariantMap &params);
    static void processStakeDelegate(QJsonObject& obj, const QVariantMap &params);
    static void processSharedHold(QJsonObject& obj, const QVariantMap &params);
    static void processSharedTake(QJsonObject& obj, const QVariantMap &params);
    static void processSrvDexOrder(QJsonObject& obj, const QVariantMap &params);
    static void processSrvDexPurchase(QJsonObject& obj, const QVariantMap &params);

    static QMap<QString, void (*)(QJsonObject &, const QVariantMap &)> &processors();

};

#endif // DAPTRANSACTIONQUEUEPROCESSOR_H 
