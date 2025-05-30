#pragma once
#include <QString>
#include <QDebug>
#include <QProcess>
#include <QObject>
#include <QMap>
#include <QJsonValue>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDateTime>
#include <QPair>

#include <QIODevice>
#include <QLocalSocket>
#include <QTcpSocket>
#include <QVariant>
#include "CommandKeys.h"
#include "../handlers/CommandType.h"

namespace Dap
{
    struct JsonCommandsRespond
    {
        QJsonValue result;
        QJsonValue error;
    };
}

class DapRequestBase:public QObject
{
    Q_OBJECT
public:
    DapRequestBase(QObject *parent=nullptr);

    virtual QVariant requestToNode(const QVariantMap& a_parmas) = 0;

    static Dap::JsonCommandsRespond getJsonResult(const QVariant& resultVar, const QString &command);

    static QString getError(const QJsonValue &json);
 
    static bool testJsonBlock(bool expression, const QString& message, const QString& commentForLog);

protected:
    QVariant requestToNodeJSON(QString cmd, const QString &nodeUrl);
    QVariant requestToNodeCLI(QString cmd, const QString &nodeUrl);

    QVariant getError(const QString& message);
};

