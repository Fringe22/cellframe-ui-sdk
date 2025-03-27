#include "DapXchangeOrderCreateStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapXchangeOrderCreateStack::DapXchangeOrderCreateStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapXchangeOrderCreate(asServicename, parent, asCliPath)
    , m_commandManager(new DapCommandStackManager(this))
{
    m_commandManager->setCommandCalback([&](const QVariant &args) -> QVariant { return this->respondToClient(args);});
    m_commandManager->setParentCalback([&](const QVariant &args) -> QVariant { return DapXchangeOrderCreate::respondToClient(args); });

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTransactionQueueController::ParamsFromCommand callbacks;
    callbacks.testExpenses          = []() -> bool { return true;};
    callbacks.feeInfo               = [&](const QString &network) -> const NetworkSpace::FeeInfoStruct { return cmdList->getFee(network);};
    controller->setParamsCommandCallback(this->getName(), callbacks);
}

QVariant DapXchangeOrderCreateStack::respondToClient(const QVariant &args)
{
    return m_commandManager->respondToClient(args);
}

DapXchangeOrderCreateStack::~DapXchangeOrderCreateStack()
{
    delete m_commandManager;
}
