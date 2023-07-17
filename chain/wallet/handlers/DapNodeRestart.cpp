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
    qDebug() << "DapNodeRestart";

    auto command = QString("%1 exit").arg(m_sCliPath);
    qInfo() << "command:" << command;
    QString result = requestToNode(command);
    qInfo() << "result:" << result.simplified();

    return "";
}
