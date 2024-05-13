#include "DapNodeManagmentCommand.h"
#include <QProcess>

#ifdef Q_OS_LINUX

#elif defined Q_OS_WIN
#include <windows.h>
#include <winsvc.h>
#elif defined Q_OS_MACOS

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
#elif defined Q_OS_WIN
    return QString(startStopService(true) ? "" : "Has a problem");
#elif defined Q_OS_MACOS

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
    return QString(startStopService(false) ? "" : "Has a problem");
#elif defined Q_OS_MACOS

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
    return QString(enableServiceAutoStart(false) ? "" : "Has a problem");
#elif defined Q_OS_MACOS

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
    return QString(enableServiceAutoStart(true) ? "" : "Has a problem");
#elif defined Q_OS_MACOS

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

#endif
}

#ifdef Q_OS_WIN
bool DapNodeManagmentCommand::enableServiceAutoStart(bool isEnable)
{
    HKEY hKey;
    QString regPath = "SYSTEM\\CurrentControlSet\\Services\\cellframe-node";
    LONG regOpenResult = RegOpenKeyEx(HKEY_LOCAL_MACHINE, regPath.toStdWString().c_str(), 0, KEY_SET_VALUE, &hKey);

    if (regOpenResult != ERROR_SUCCESS)
    {
        qDebug() << "Failed to open registry key for service cellframe-node";
        return false;
    }

    DWORD startType = isEnable ? 2 : 4; // 2 - Automatic // 4 - Disabled
    LONG regSetValueResult = RegSetValueEx(hKey, L"Start", 0, REG_DWORD, reinterpret_cast<BYTE*>(&startType), sizeof(startType));

    if (regSetValueResult != ERROR_SUCCESS)
    {
        qDebug() << "Failed to set registry value for service cellframe-node";
        RegCloseKey(hKey);
        return false;
    }

    qDebug() << "Auto-start enabled for service cellframe-node";
    RegCloseKey(hKey);
    return true;
}

bool DapNodeManagmentCommand::startStopService(bool start)
{
    SC_HANDLE scm = OpenSCManager(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!scm)
    {
        qDebug() << "Failed to open Service Control Manager";
        return false;
    }

    QString serviceName = "cellframe-node";

    SC_HANDLE service = OpenService(scm, serviceName.toStdWString().c_str(), SERVICE_START | SERVICE_STOP);
    if (!service)
    {
        qDebug() << "Failed to open service" << serviceName;
        CloseServiceHandle(scm);
        return false;
    }

    bool isOK = false;
    if (start)
    {
        if (!StartService(service, 0, nullptr))
        {
            qDebug() << "Failed to start service" << serviceName;
        }
        else
        {
            qDebug() << "Service" << serviceName << "started";
            isOK = true;
        }
    }
    else
    {
        SERVICE_STATUS status;
        if (!ControlService(service, SERVICE_CONTROL_STOP, &status))
        {
            qDebug() << "Failed to stop service" << serviceName;
        }
        else
        {
            qDebug() << "Service" << serviceName << "stopped";
            isOK = true;
        }
    }

    CloseServiceHandle(service);
    CloseServiceHandle(scm);
    return isOK;
}

bool DapNodeManagmentCommand::isServiceRunning()
{
    QString serviceName = "cellframe-node";
    SC_HANDLE scm = OpenSCManager(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!scm)
    {
        qDebug() << "Failed to open service control manager";
        return false;
    }

    SC_HANDLE service = OpenService(scm, reinterpret_cast<const wchar_t*>(serviceName.utf16()), SERVICE_QUERY_STATUS);
    if (!service)
    {
        CloseServiceHandle(scm);
        qDebug() << "Failed to open service" << serviceName;
        return false;
    }

    SERVICE_STATUS status;
    if (!QueryServiceStatus(service, &status))
    {
        CloseServiceHandle(service);
        CloseServiceHandle(scm);
        qDebug() << "Failed to query service status";
        return false;
    }

    CloseServiceHandle(service);
    CloseServiceHandle(scm);

    return status.dwCurrentState == SERVICE_RUNNING;
}
#endif
