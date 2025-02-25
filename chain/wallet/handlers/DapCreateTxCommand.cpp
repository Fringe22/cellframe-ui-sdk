#include "DapCreateTxCommand.h"

DapCreateTxCommand::DapCreateTxCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
    , m_txController(new DapTransactionController())
{
}

DapCreateTxCommand::~DapCreateTxCommand()
{
    delete m_txController;
}

QVariant DapCreateTxCommand::respondToClient(const QVariant &args)
{
    QVariantMap map = args.toMap();

    if(   map.contains(Dap::KeysParam::TYPE_TX)
       && map.contains(Dap::KeysParam::NODE_MODE_KEY)
       && map.contains(Dap::CommandParamKeys::DATA_KEY))
    {

        QVariant resultData =  m_txController->createTx(map.value(Dap::KeysParam::TYPE_TX),
                                                         map.value(Dap::KeysParam::NODE_MODE_KEY).toString(),
                                                         map.value(Dap::CommandParamKeys::DATA_KEY));

        QVariantMap resultMap;
        resultMap.insert(Dap::KeysParam::TYPE_TX, map.value(Dap::KeysParam::TYPE_TX));
        resultMap.insert(Dap::CommandParamKeys::DATA_KEY, resultData);

        return resultMap;
    }
    else
    {
        return QVariantMap();
    }
}

QJsonObject DapCreateTxCommand::createJsonObject(const QVariantMap& params)
{

}
