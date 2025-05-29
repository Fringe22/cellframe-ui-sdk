#pragma once

#include <QByteArray>
#include <QStringList>

class DapCommonMethods
{
public:
    DapCommonMethods() = default;

    static QByteArray convertJsonResult(const QByteArray &data);
    static bool isEqualStringList(const QStringList& list1, const QStringList& list2);
    static QStringList getDifference(const QStringList list1, const QStringList list2);
};

