#include "DapExportLogCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param apSocket Client connection socket with service.
/// @param parent Parent.
DapExportLogCommand::DapExportLogCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

/// Send a response to the client.
/// A log file is saved from the GUI window.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapExportLogCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QFile newFile(params[1]);
    if(newFile.open(QIODevice::ReadOnly | QIODevice::Text))
        newFile.remove();

    bool result = QFile::copy(params[0], params[1]);

    return result;


    QString path = params[0];

#ifdef Q_OS_WIN
    path.remove(0,1);
#endif

    QFile saveDapLog(path);
    qDebug()<<params[0];

    if (!saveDapLog.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qCritical("The file does not write.");
        return false;
    }
    QTextStream saveLog(&saveDapLog);
    saveLog << params[1];

    saveDapLog.close();

    return QVariant();
}
