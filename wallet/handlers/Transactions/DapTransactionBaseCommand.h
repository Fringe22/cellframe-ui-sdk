#pragma once

#include <QString>

#include "DapAbstractCommand.h"

class DapTransactionBaseCommand : public DapAbstractCommand
{
public:
    DapTransactionBaseCommand(const QString &asServicename, QObject *parent = nullptr);

    static QString checkParams(QVariantMap& data);

    static void resultObjectUpdate(QJsonObject& resultObject, const QVariantMap& paramsMap);
};

