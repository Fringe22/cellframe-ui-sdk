#include "DapCreateJsonTransactionCommandStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"
#include <QFile>

DapCreateJsonTransactionCommandStack::DapCreateJsonTransactionCommandStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapCreateJsonTransactionCommand(asServicename, parent, asCliPath)
    , m_commandManager(new DapCommandStackManager(this))
{
    m_commandManager->setCommandCalback([&](const QVariant &args) -> QVariant { return this->respondToClient(args);});
    m_commandManager->setParentCalback([&](const QVariant &args) -> QVariant { return DapCreateJsonTransactionCommand::respondToClient(args); });
    m_commandManager->setWalletNameCalback([&](const QStringList &list) -> QString { return list[1]; });
    m_commandManager->setNetworkNameCalback([&](const QStringList &list) -> QString { return list[0];});
    m_commandManager->setWeb3UpdateCalback([&](QJsonObject& result, const QVariant& args){ addWeb3Result(result, args); });

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTransactionQueueController::ParamsFromCommand callbacks;
    callbacks.addressCallback       = [](const QStringList &list) -> QString { return QString();};
    callbacks.feeCallback           = [](const QStringList &list) -> QString { return list[6];};
    callbacks.tokenCallback         = [](const QStringList &list) -> QString { return list[3];};
    callbacks.valueCallback         = [](const QStringList &list) -> QString { return list[4];};
    callbacks.walletNameCallback    = [](const QStringList &list) -> QString { return list[1];};
    callbacks.directionCallback     = [](const QStringList &list) -> QString { return "to";};
    controller->setParamsCommandCallback(this->getName(), callbacks);
}

QVariant DapCreateJsonTransactionCommandStack::respondToClient(const QVariant &args)
{
    // TODO: Did not figure out the operation of the transaction
    return {};

    // QStringList params = args.toStringList();

    // QFile file(params[0]);
    // if (!file.open(QIODevice::ReadOnly))
    // {
    //     qDebug() << "File not opened";
    //     return false;
    // }
    // QByteArray jsonData = file.readAll();
    // file.close();
    // QJsonDocument jsonDocument = QJsonDocument::fromBinaryData(jsonData);
    // if (jsonDocument.isNull())
    // {
    //     qDebug() << "Error when reading a JSON document from a file";
    //     return false;
    // }
    // else if (!jsonDocument.isObject())
    // {
    //     qDebug() << "A JSON document is not an object";
    //     return false;
    // }

    return m_commandManager->respondToClient(args);
}

DapCreateJsonTransactionCommandStack::~DapCreateJsonTransactionCommandStack()
{
    delete m_commandManager;
}
