#include "DapNodeRestart.h"
#include <dapconfigreader.h>
#include <QSettings>
#include <QFile>

DapNodeRestart::DapNodeRestart(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapNodeRestart::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    // restart node
    cmdList->restartNode();

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("")}}));
    return resultDoc.toJson();
}

