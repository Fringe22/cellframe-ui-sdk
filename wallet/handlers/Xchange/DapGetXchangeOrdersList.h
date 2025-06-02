#ifndef DAPGETXCHANGEORDERSLIST_H
#define DAPGETXCHANGEORDERSLIST_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetXchangeOrdersList : public DapAbstractCommand
{
public:
    DapGetXchangeOrdersList(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPGETXCHANGEORDERSLIST_H
