#include "DapTaskRunner.h"
#include "handlers/Factory/DapWorkerFactory.h"

DapTaskRunner::DapTaskRunner(QObject *parent)
    : QObject(parent)
{}

void DapTaskRunner::start(const QString &className, const QVariant &param, Callback onResult, QObject *helper)
{
    DapAbstractCommand* task = DapWorkerFactory::instance()->createWorker(className, helper);

    if (!task) {
        QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult]() {
            onResult(QVariant("Invalid task name"));
        }, Qt::QueuedConnection);
        deleteLater();
        return;
    }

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


    (void)QtConcurrent::run([taskPtr, param, onResult]() {
        taskPtr->replyToClient(param);
    });
}
