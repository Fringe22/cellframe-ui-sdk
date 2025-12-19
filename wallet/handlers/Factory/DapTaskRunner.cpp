#include "DapTaskRunner.h"
#include "Factory/DapWorkerFactory.h"

DapTaskRunner::DapTaskRunner(QObject *parent)
    : QObject(parent)
{}

void DapTaskRunner::start(const QString &className, const QVariant &param, Callback onResult, 
                          QObject *helper, CommandExecution::IExecutionSession* session)
{
    DapAbstractCommand* task = DapWorkerFactory::instance()->createWorker(className, helper);

    if (!task) {
        QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult]() {
            if (onResult) {
                onResult(QVariant("Invalid task name"));
            }
        }, Qt::QueuedConnection);
        deleteLater();
        return;
    }
    
    // Set session context on command
    task->setSession(session);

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
    
    (void)QtConcurrent::run([taskPtr, paramCopy, onResult]() {
        taskPtr->replyToClient(paramCopy);
    });
}
