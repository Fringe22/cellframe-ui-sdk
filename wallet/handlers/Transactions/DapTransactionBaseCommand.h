#pragma once

#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapTransactionBaseCommand : public DapAbstractCommand
{
public:
    DapTransactionBaseCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    static QString checkParams(QVariantMap& data);
protected:
    void resultObjectUpdate(QJsonObject& resultObject, const QVariantMap& paramsMap);
};

