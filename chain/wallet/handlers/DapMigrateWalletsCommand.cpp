#include "DapMigrateWalletsCommand.h"

DapMigrateWalletsCommand::DapMigrateWalletsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapMigrateWalletsCommand::respondToClient(const QVariant &args)
{
//    QVariantMap argsMap = args.toMap();
//    QString appWalletsPath = argsMap["AppWalletsPath"].toString(); //todo

//    auto localDir = getWalletList(cellframe_node::getCellframeNodeInterface(Dap::NodeMode::LOCAL_MODE.toStdString())->getWalletPath());
//    auto remoteDir = getWalletList(cellframe_node::getCellframeNodeInterface(Dap::NodeMode::REMOTE_MODE.toStdString())->getWalletPath());

}
