#ifndef DAPGETXCHANGETOKENPAIR_H
#define DAPGETXCHANGETOKENPAIR_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPair : public DapAbstractCommand
{
public:
    DapGetXchangeTokenPair(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QString lastResult;
};

#endif // DAPGETXCHANGETOKENPAIR_H
