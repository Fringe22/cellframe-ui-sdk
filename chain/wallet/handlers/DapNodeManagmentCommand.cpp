#include "DapNodeManagmentCommand.h"
#include <QProcess>

DapNodeManagmentCommand::DapNodeManagmentCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapNodeManagmentCommand::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();
    QJsonObject resultObject;
    QString result, error;
    if(params.isEmpty())
    {
        resultObject.insert(ERROR_KEY, "No parametrs.");
    }
    QString firstParam = params[0];
    if(firstParam == "stop")
    {
        QString resultMessage = stopNode();
        if(resultMessage.isEmpty())
        {
            qInfo() << "The user stopped the node.";
            resultObject.insert(RESULT_KEY, "Node stopped");
        }
        else
        {
            qWarning() << "[DapNodeManagmentCommand] " << resultMessage;
            resultObject.insert(ERROR_KEY, "Has a problem");
        }
    }
    else if(firstParam == "start")
    {
        QString resultMessage = startNode();
        if(resultMessage.isEmpty())
        {
            qInfo() << "The user launched the node.";
            resultObject.insert(RESULT_KEY, "Node started");
        }
        else
        {
            qWarning() << "[DapNodeManagmentCommand] " << resultMessage;
            resultObject.insert(ERROR_KEY, "Has a problem");
        }
    }
    else if(firstParam == "toEnable")
    {
        QString resultMessage = toEnable();
        if(resultMessage.isEmpty())
        {
            qInfo() << "Autorun enabled.";
            resultObject.insert(RESULT_KEY, "Auto start enable");
        }
        else
        {
            qWarning() << "[DapNodeManagmentCommand] " << resultMessage;
            resultObject.insert(ERROR_KEY, "Has a problem");
        }
    }
    else if(firstParam == "toDesable")
    {
        QString resultMessage = toDesable();
        if(resultMessage.isEmpty())
        {
            qInfo() << "Autorun desabled.";
            resultObject.insert(RESULT_KEY, "Auto start desable");
        }
        else
        {
            qWarning() << "[DapNodeManagmentCommand] " << resultMessage;
            resultObject.insert(ERROR_KEY, "Has a problem");
        }
    }
    else if(firstParam == "isServise")
    {
        QString resultMessage = getStatus();
        resultObject.insert("activeNode", resultMessage);
    }
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}

QString DapNodeManagmentCommand::startNode()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "start" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif Q_OS_WIN

#elif Q_OS_MACOS

#endif
}

QString DapNodeManagmentCommand::stopNode()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "stop" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif Q_OS_WIN

#elif Q_OS_MACOS

#endif
}

QString DapNodeManagmentCommand::toEnable()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "enable" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif Q_OS_WIN

#elif Q_OS_MACOS

#endif
}

QString DapNodeManagmentCommand::toDesable()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "disable" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif Q_OS_WIN

#elif Q_OS_MACOS

#endif
}

QString DapNodeManagmentCommand::getStatus()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "status" << "cellframe-node");
    process.waitForFinished(3000);
    QString message = process.readAll();
    if(message.contains("active "))
    {
        return "true";
    }
    return "false";
#elif Q_OS_WIN

#elif Q_OS_MACOS

#endif
}
