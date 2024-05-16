#include "DapNodeManagmentCommand.h"
#include <QProcess>

#ifdef Q_OS_LINUX

#elif defined Q_OS_WIN

#elif defined Q_OS_MACOS
#include "dap_common.h"
#endif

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
            emit isStartNodeChanged(false);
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
            emit isStartNodeChanged(true);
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
#elif defined Q_OS_WIN

    QProcess::startDetached("schtasks.exe", QStringList({"/run", "/TN", DAP_BRAND_BASE_LO "-node"}));
    return "";

#elif defined Q_OS_MACOS
    QString name = getUserName();
    QString address = QString("/Users/%1/Library/LaunchAgents/com.demlabs.cellframe-node.plist").arg(name);
    QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", "load", address}));
    QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", "start", "com.demlabs.cellframe-node"}));
    return "";
#endif
}

QString DapNodeManagmentCommand::stopNode()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "stop" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif defined Q_OS_WIN

    QProcess::startDetached("schtasks.exe", QStringList({"/end", "/TN", DAP_BRAND_BASE_LO "-node"}));
    return "";

#elif defined Q_OS_MACOS
    QString name = getUserName();
    QString address = QString("/Users/%1/Library/LaunchAgents/com.demlabs.cellframe-node.plist").arg(name);
    QProcess::startDetached("launchctl", QStringList({"stop", "com.demlabs.cellframe-node"}));
    QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", "unload", address}));

    return "";
#endif
}

QString DapNodeManagmentCommand::toEnable()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "enable" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif defined Q_OS_WIN

    QProcess::startDetached("schtasks.exe", QStringList({"/change", "/TN", DAP_BRAND_BASE_LO "-node", "/enable"}));
    return "";

#elif defined Q_OS_MACOS
    QString name = getUserName();
    QString address = QString("/Users/%1/Library/LaunchAgents/com.demlabs.cellframe-node.plist").arg(name);
    QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", "load", "-w", address}));
    return "";
#endif
}

QString DapNodeManagmentCommand::toDesable()
{
#ifdef Q_OS_LINUX
    QProcess process;
    process.start("systemctl", QStringList() << "disable" << "cellframe-node");
    process.waitForFinished(3000);
    return process.readAll();
#elif defined Q_OS_WIN

    QProcess::startDetached("schtasks.exe", QStringList({"/change", "/TN", DAP_BRAND_BASE_LO "-node", "/disable"}));
    return "";

#elif defined Q_OS_MACOS
    QString name = getUserName();
    QString address = QString("/Users/%1/Library/LaunchAgents/com.demlabs.cellframe-node.plist").arg(name);
    QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", "unload", "-w", address}));
    return "";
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
#elif defined Q_OS_WIN
    if(isServiceRunning())
    {
        return "true";
    }
    return "false";
#elif defined Q_OS_MACOS
    return "true";
#endif
}

#ifdef Q_OS_WIN

bool DapNodeManagmentCommand::isServiceRunning()
{
    QProcess process;
    process.start("tasklist");
    process.waitForFinished(3000);
    QString message = process.readAll();
    if(message.contains("cellframe-node"))
    {
        return true;
    }
    return false;
}
#elif defined (Q_OS_MAC)
    QString DapNodeManagmentCommand::getUserName()
    {
        char* userName = NULL;
        exec_with_ret(&userName, "whoami|tr -d '\n'");
        if(!userName)
        {
            qWarning() << "Fatal Error: Can`t obtain username";
            return QString();
        }
        return QString(userName);
    }

    void DapNodeManagmentCommand::startNode(bool isStart)
    {
        QString name = getUserName();
        QString address = QString("/Users/%1/Library/LaunchAgents/com.demlabs.cellframe-node.plist").arg(name);
        QProcess::startDetached("sudo", QStringList({"-u", name, "launchctl", isStart ? "load":"unload", "-w", address}));
        QProcess::startDetached("launchctl", QStringList({isStart ? "strat" : "stop", "com.demlabs.cellframe-node"}));
    }
#endif
