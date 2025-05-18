#include "DapExportLogCommand.h"
#include "handlers/Factory/DapWorkerFactory.h"

DapExportLogCommand::DapExportLogCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapExportLogCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    QFile newFile(params[1]);
    if(newFile.open(QIODevice::ReadOnly | QIODevice::Text))
        newFile.remove();

    bool result = QFile::copy(params[0], params[1]);

    return result;
//    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, result}}));
//    return resultDoc.toJson();
}
