#ifndef DAPGETLISTTOKENSCOMMAND_H
#define DAPGETLISTTOKENSCOMMAND_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QByteArray>
#include <QDataStream>
#include <QBuffer>
#include <QTextCodec>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"
#include "node_globals/NodeGlobals.h"

class DapGetListTokensCommand : public DapAbstractCommand
{
public:

    DapGetListTokensCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

    QString deleteZeros(QString);

private:
    QString lastResult;
};

#endif // DAPGETLISTTOKENSCOMMAND_H
