#include "DapStakeLockTakeCommandStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapStakeLockTakeCommandStack::DapStakeLockTakeCommandStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapStakeLockTakeCommand(asServicename, parent, asCliPath)
    , m_commandManager(new DapCommandStackManager(this))
{
    m_commandManager->setCommandCalback([&](const QVariant &args) -> QVariant { return this->respondToClient(args);});
    m_commandManager->setParentCalback([&](const QVariant &args) -> QVariant { return DapStakeLockTakeCommand::respondToClient(args); });
    m_commandManager->setWeb3UpdateCalback([&](QJsonObject& result, const QVariant& args){ addWeb3Result(result, args); });

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTransactionQueueController::ParamsFromCommand callbacks;
    callbacks.testExpenses          = []() -> bool { return false;};
    callbacks.feeInfo               = [&](const QString &network) -> const NetworkSpace::FeeInfoStruct { return cmdList->getFee(network);};
    controller->setParamsCommandCallback(this->getName(), callbacks);
    controller->addCommandWithoutInfoWallet(this->getName());
}

QVariant DapStakeLockTakeCommandStack::respondToClient(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    if(!paramsMap.contains(Dap::KeysParam::FEE))
    {
        QString fee = "50000000000000000";
        QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
        auto docFee = cmdList->getFee(net);
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;
        paramsMap.insert(Dap::KeysParam::FEE, fee);
        return m_commandManager->respondToClient(paramsMap);
    }
    return m_commandManager->respondToClient(args);
}

DapStakeLockTakeCommandStack::~DapStakeLockTakeCommandStack()
{
    delete m_commandManager;
}
