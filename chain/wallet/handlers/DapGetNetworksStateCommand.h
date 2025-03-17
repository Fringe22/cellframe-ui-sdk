#ifndef DAPGETNETWORKSSTATECOMMAND_H
#define DAPGETNETWORKSSTATECOMMAND_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QByteArray>
#include <QDataStream>
#include <QBuffer>
#include <QTextCodec>

#include "DapAbstractCommand.h"
#include "node_globals/NodeGlobals.h"

class DapGetNetworksStateCommand : public DapAbstractCommand
{
public:

    DapGetNetworksStateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    static const QMap<QString, QString> s_stateStrings;

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QString convertState(const QString &state);
};

#endif // DAPGETNETWORKSSTATECOMMAND_H
