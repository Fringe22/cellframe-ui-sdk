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
    m_commandManager->setWeb3UpdateCalback([&](QJsonObject& result, const QVariant& args){ addWeb3Result(result, args); });

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    DapTransactionQueueController::ParamsFromCommand callbacks;
    callbacks.addressCallback       = [](const QStringList &list) -> QString { return QString();};
    callbacks.feeCallback           = [](const QStringList &list) -> QString { return list[4];};
    callbacks.tokenCallback         = [](const QStringList &list) -> QString { return list[5];};
    callbacks.valueCallback         = [](const QStringList &list) -> QString { return list[3];};
    callbacks.walletNameCallback    = [](const QStringList &list) -> QString { return list[2];};
    callbacks.directionCallback     = [](const QStringList &list) -> QString { return "to";};
    callbacks.testExpenses          = []() -> bool { return false;};
    callbacks.feeInfo               = [&](const QStringList &list) -> const NetworkSpace::FeeInfoStruct { return cmdList->getFee(list[1]);};
    controller->addCommandWithoutInfoWallet(this->getName());
    controller->setParamsCommandCallback(this->getName(), callbacks);
}

QVariant DapXchangeOrderPurchaseStack::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();
    if(!params.contains("self") && params.contains(WEB3_KEY))
    {
        QString fee = "50000000000000000";
        auto docFee = cmdList->getFee(params[1]);
        if(!docFee.validatorFeeList["median"].datoshi.isEmpty())
            fee = docFee.validatorFeeList["median"].datoshi;

        params.insert(4, fee);
        return m_commandManager->respondToClient(params);
    }
    return m_commandManager->respondToClient(args);
}

DapXchangeOrderPurchaseStack::~DapXchangeOrderPurchaseStack()
{
    delete m_commandManager;
}
