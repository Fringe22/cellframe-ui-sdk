#include "DapTaskRunner.h"
#include "Factory/DapWorkerFactory.h"

DapTaskRunner::DapTaskRunner(QObject *parent)
    : QObject(parent)
{}

void DapTaskRunner::start(const QString &className, const QVariant &param, Callback onResult, 
                          CommandExecution::IExecutionSession* session,
                          const OperationContext& opContext)
{
    // === STRICT REQUIREMENTS: Session and Context MUST be provided ===
    Q_ASSERT_X(session != nullptr, 
               "DapTaskRunner::start", 
               qPrintable(QString("Session is required for command: %1").arg(className)));
    
    Q_ASSERT_X(!opContext.commandName.isEmpty(), 
               "DapTaskRunner::start", 
               qPrintable(QString("opContext.commandName is required for: %1").arg(className)));
    
    Q_ASSERT_X(!opContext.sessionId.isEmpty(), 
               "DapTaskRunner::start", 
               qPrintable(QString("opContext.sessionId is required for: %1").arg(className)));
    
    // Commands that need IManagerProvider access it via CommandRouter::instance()->dataManager()
    DapAbstractCommand* task = DapWorkerFactory::instance()->createWorker(className);

    if(!task)
    {
        qWarning() << "[DapTaskRunner] Failed to create worker:" << className;
        QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult]()
        {
            if(onResult)
            {
                onResult(QVariant("Invalid task name"));
            }
        }, Qt::QueuedConnection);
        deleteLater();
        return;
    }
    
    task->setSession(session);
    task->setOperationContext(opContext);

    QSharedPointer<DapAbstractCommand> taskPtr(task);

    connect(taskPtr.data(), &DapAbstractCommand::dataGetedSignal,
            this, [this, onResult](const QVariant& reply) {
                QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult, reply]()
                {
                    if(onResult)
                    {
                        onResult(reply);
                    }
                }, Qt::QueuedConnection);
                this->deleteLater();
            });

    // Create a deep copy of param to avoid shared data issues in QtConcurrent
    QVariant paramCopy = param;
    
    (void)QtConcurrent::run(threadPool(), [taskPtr, paramCopy]() {
        taskPtr->replyToClient(paramCopy);
    });
}
