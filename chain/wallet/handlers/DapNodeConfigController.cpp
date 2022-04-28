#include "DapNodeConfigController.h"
#include <dapconfigreader.h>
#include <QSettings>
#include <QFile>

DapNodeConfigController::DapNodeConfigController(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapNodeConfigController::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    qDebug() << "DapNodeConfigController" << arg1 << arg2;
    DapConfigReader reader;
    if (arg1.toString() == "AddNewValue")
    {
        QString config_path = reader.getConfigPath() + "/cellframe-node.cfg";

        QFile configFile(config_path);
        if (!configFile.open(QIODevice::ReadWrite | QIODevice::Text))
        {
            qDebug() << "Config file not open";
        }
        else
        {
            QString data = configFile.readAll();
            int pos = data.indexOf("auto_online");
            QString newData;

            if (data[pos + 12] == 't')
            {
                data = data.remove(pos, 16);
                newData = "auto_online=false";
            }
            else
            {
                data = data.remove(pos, 17);
                newData = "auto_online=true";
            }

            data.insert(pos, newData);
            configFile.resize(0);

            configFile.write(data.toLatin1());

            configFile.close();

            QProcess process;
            auto command = QString("%1 exit").arg(m_sCliPath);
            qInfo() << "command:" << command;
            process.start(command);
            process.waitForFinished(-1);
            QString result = QString::fromLatin1(process.readAll());
            qInfo() << "result:" << result;

//            system(qPrintable(m_sCliPath + " exit"));
        }

        return "";
    }

    return "Invalid Parameters";
}
