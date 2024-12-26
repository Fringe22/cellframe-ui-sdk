#pragma once
#include <QString>
#include <QMap>
#include <QJsonArray>
#include <QJsonValue>
#include <QJsonObject>

namespace ParseCommand
{
static QMap<QString, QString> parseWalletList(const QJsonArray& list)
{
    QMap<QString, QString> result;
    for(const auto& item: qAsConst(list))
    {
        auto walletObject = item.toObject();

        if(!walletObject.contains("Wallet"))
        {
            continue;
        }
        QString tmpName = walletObject["Wallet"].toString();
        auto tmpList = tmpName.split(".");
        if(tmpList.size() != 2)
        {
            continue;
        }
        if(tmpList[1] != "dwallet")
        {
            continue;
        }
        QString walletName = tmpList[0];
        if(!walletObject.contains("status"))
        {
            qWarning() << "The result is not a list.";
            continue;
        }
        QString status = walletObject["status"].toString();
        if(status == "protected-inactive")
        {
            status = "non-Active";
        }
        else if(status == "protected-active")
        {
            status = "Active";
        }
        else if(status == "unprotected")
        {
            status = "";
        }
        else
        {
            continue;
        }
        result.insert(walletName, status);
    }
    return result;
}
}
