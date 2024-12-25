#include "DapXchangeOrderPurchaseStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapXchangeOrderPurchaseStack::DapXchangeOrderPurchaseStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapXchangeOrderPurchase(asServicename, parent, asCliPath)
    , m_commandManager(new DapCommandStackManager(this))
{
    m_commandManager->setCommandCalback([&](const QVariant &args) -> QVariant { return this->respondToClient(args);});
    m_commandManager->setParentCalback([&](const QVariant &args) -> QVariant { return DapXchangeOrderPurchase::respondToClient(args); });
    m_commandManager->setWalletNameCalback([&](const QStringList &list) -> QString { return list[2]; });
    m_commandManager->setNetworkNameCalback([&](const QStringList &list) -> QString { return list[1];});

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTransactionQueueController::ParamsFromCommand callbacks;
    callbacks.addressCallback       = [](const QStringList &list) -> QString { return QString();};
    callbacks.feeCallback           = [](const QStringList &list) -> QString { return list[4];};
    callbacks.tokenCallback         = [](const QStringList &list) -> QString { return list[5];};
    callbacks.valueCallback         = [](const QStringList &list) -> QString { return list[3];};
    callbacks.walletNameCallback    = [](const QStringList &list) -> QString { return list[2];};
    callbacks.directionCallback     = [](const QStringList &list) -> QString { return "to";};
    callbacks.testExpenses          = []() -> bool { return false;};
    callbacks.feeInfo               = [&]() -> const QMap<QString, NetworkSpace::FeeInfoStruct> { return getFee();};
    controller->addCommandWithoutInfoWallet(this->getName());
    controller->setParamsCommandCallback(this->getName(), callbacks);
}

QVariant DapXchangeOrderPurchaseStack::respondToClient(const QVariant &args)
{
    return m_commandManager->respondToClient(addFeeTicker(args, args.toStringList().value(1)));
}

DapXchangeOrderPurchaseStack::~DapXchangeOrderPurchaseStack()
{
    delete m_commandManager;
}
