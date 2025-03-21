#include "DapCommonMethods.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSet>

QByteArray DapCommonMethods::convertJsonResult(const QByteArray &data)
{
    QByteArray resultByteArray;

    QJsonDocument replyDoc = QJsonDocument::fromJson(data);
    QJsonObject replyObj = replyDoc.object();

    if(replyObj["result"].isObject())
    {
        QJsonObject resultObj = replyObj["result"].toObject();
        QJsonDocument result(resultObj);
        resultByteArray = result.toJson();
    }
    else if(replyObj["result"].isArray())
    {
        QJsonArray resultArr = replyObj["result"].toArray();
        QJsonDocument result(resultArr);
        resultByteArray = result.toJson();
    }
    else
    {
        QString resultStr = replyObj["result"].toString();
        resultByteArray = resultStr.toUtf8();
    }

    return resultByteArray;
}

bool DapCommonMethods::isEqualStringList(const QStringList& list1, const QStringList& list2)
{
    QSet<QString> setList1(list1.begin(), list1.end());
    QSet<QString> setList2(list2.begin(), list2.end());
    return setList1 == setList2;
}

QStringList DapCommonMethods::getDifference(const QStringList list1, const QStringList list2)
{
    QSet<QString> setList1(list1.begin(), list1.end());
    QSet<QString> setList2(list2.begin(), list2.end());
    return QStringList(setList1.subtract(setList2).begin(), setList1.subtract(setList2).end());
}
