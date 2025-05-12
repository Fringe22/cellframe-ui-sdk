#include "DapMigrateWalletsCommand.h"
#include "CellframeNode.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include <QDir>

#define DEBUG qDebug() << "[DapMigrateWalletsCommand] [" << __func__ << "] "
#define DEBUG_L qDebug() << "[DapMigrateWalletsCommand] "
#define WARNING qWarning() << "[DapMigrateWalletsCommand] [" << __func__ << "] "

DapMigrateWalletsCommand::DapMigrateWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapMigrateWalletsCommand::respondToClient(const QVariant &args)
{
    QVariantMap argsMap = args.toMap();
    QString fromPathValue = argsMap[Dap::KeysParam::PATH_WALLETS_FROM].toString();
    QString toPathValue = argsMap[Dap::KeysParam::PATH_WALLETS_TO].toString();

    QString fromPath, toPath;

    if(fromPathValue == Dap::CommonKeys::DEFAULT)
    {
        fromPath = QString::fromStdString(cellframe_node::getCellframeNodeInterface(Dap::NodeMode::LOCAL_MODE.toStdString())->getWalletPath());
    }
    else
    {
        fromPath = fromPathValue;
    }

    toPath = toPathValue;

    auto returnError = [](const QString& error) -> QVariant
    {
        return QJsonDocument({Dap::JsonKeys::ERROR_KEY, error}).toJson();
    };

    if(fromPath.isEmpty())
    {
        QString error = "The path to the source directory is not specified.";
        WARNING << error;
        return returnError(error);
    }
    if(toPath.isEmpty())
    {
        QString error = "The path to the destination directory is not specified.";
        WARNING << error;
        return returnError(error);
    }

    QDir sourceDir(fromPath);
    QDir destinationDir(toPath);

    if (!sourceDir.exists())
    {
        QString error = "The source wallet directory is missing or access rights are missing.: " + fromPath;
        WARNING << error;
        return returnError(error);
    }
    if (!destinationDir.exists())
    {
        QString error = "The source wallet directory is missing or access rights are missing.: " + toPath;
        DEBUG << error;
        if (!destinationDir.mkpath("."))
        {
            error = "Couldn't create a folder: " + toPath;
            WARNING << error;
            return returnError(error);
        }
    }
    auto copyFiles = [&sourceDir, &destinationDir](const QStringList& list)
    {
        for (const QString &fileName : list) {
            QString sourceFilePath = sourceDir.filePath(fileName);
            QString destinationFilePath = destinationDir.filePath(fileName);

            if (!QFile::exists(destinationFilePath)) {
                if (QFile::copy(sourceFilePath, destinationFilePath)) {
                    DEBUG_L << "Copying is successful:" << fileName;
                } else {
                    WARNING << "Couldn't copy the file:" << fileName;
                }
            } else {
                DEBUG_L << "The file already exists in the destination directory:" << fileName;
            }
        }
    };

    copyFiles(sourceDir.entryList(QStringList() << "*.dwallet", QDir::Files));
    copyFiles(sourceDir.entryList(QStringList() << "*.backup", QDir::Files));
    return QJsonDocument({Dap::JsonKeys::RESULT_KEY, "Success"}).toJson();
}

static DapWorkerAutoRegistrar<DapMigrateWalletsCommand> reg("DapMigrateWalletsCommand");
