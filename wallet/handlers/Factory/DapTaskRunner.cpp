#include "DapTaskRunner.h"

DapTaskRunner::DapTaskRunner(QObject *parent)
    : QObject(parent)
{}

void DapTaskRunner::start(const QString &className, const QVariant &param, Callback onResult, QObject *helper)
{
    DapAbstractCommand* task = DapWarkerFactory::instance()->createWorker(className, nullptr);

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
                QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult, reply]() {
                    onResult(reply);
                }, Qt::QueuedConnection);
                this->deleteLater();
            });


    (void)QtConcurrent::run([taskPtr, param, onResult]() {
        taskPtr->replyToClient(param);
    });
}
