#include "DapCreateTxCommand.h"

DapCreateTxCommand::DapCreateTxCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapCreateTxCommand::respondToClient(const QVariant &args)
{
    QVariantMap map = args.toMap();

    if(   map.contains(Dap::KeysParam::TYPE_TX)
       && map.contains(Dap::CommandParamKeys::NODE_MODE_KEY)
       && map.contains(Dap::CommandParamKeys::DATA_KEY))
    {
        return DapTransactionController::getInstance().createTx(map.value(Dap::KeysParam::TYPE_TX),
                                                         map.value(Dap::CommandParamKeys::NODE_MODE_KEY).toString(),
                                                         map.value(Dap::CommandParamKeys::DATA_KEY));
    }
    else
    {
        return QByteArray();
    }
}
