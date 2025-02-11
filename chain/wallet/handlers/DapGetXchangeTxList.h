#ifndef DAPGETXCHANGETXLIST_H
#define DAPGETXCHANGETXLIST_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetXchangeTxList : public DapAbstractCommand
{
public:
    DapGetXchangeTxList(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETXCHANGETXLIST_H
