#include "DapTaskRunner.h"
#include "Factory/DapWorkerFactory.h"

DapTaskRunner::DapTaskRunner(QObject *parent)
    : QObject(parent)
{}

void DapTaskRunner::start(const QString &className, const QVariant &param, Callback onResult,
                          CommandExecution::IExecutionSession* session,
                          const OperationContext& opContext)
{
    Q_ASSERT_X(session != nullptr,
               "DapTaskRunner::start",
               qPrintable(QString("Session is required for command: %1").arg(className)));

    Q_ASSERT_X(!opContext.commandName.empty(),
               "DapTaskRunner::start",
               qPrintable(QString("opContext.commandName is required for: %1").arg(className)));

    Q_ASSERT_X(!opContext.sessionId.empty(),
               "DapTaskRunner::start",
               qPrintable(QString("opContext.sessionId is required for: %1").arg(className)));

    std::string cmdName = className.toStdString();
    DapAbstractCommand* task = DapWorkerFactory::instance()->createWorker(cmdName);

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

    std::shared_ptr<DapAbstractCommand> taskPtr(task);

    DapJsonObject jsonParams = Dap::toJsonObject(param.toMap());

    (void)QtConcurrent::run(threadPool(), [taskPtr, jsonParams, onResult, this]()
    {
        QVariant qResult;
        try
        {
            DapJsonValue result = taskPtr->executeCommand(jsonParams);
            qResult = Dap::toQVariant(result);
            qDebug() << "[DapTaskRunner] Command completed:"
                     << QString::fromStdString(taskPtr->name())
                     << "resultType:" << qResult.typeName()
                     << "size:" << qResult.toByteArray().size();
        }
        catch(const std::exception& e)
        {
            qCritical() << "[DapTaskRunner] Exception in executeCommand:" << e.what()
                        << "command:" << QString::fromStdString(taskPtr->name());
            QJsonObject err;
            err["error"] = QString("Exception: %1").arg(e.what());
            qResult = QVariant(QJsonDocument(err).toJson(QJsonDocument::Compact));
        }
        catch(...)
        {
            qCritical() << "[DapTaskRunner] Unknown exception in executeCommand,"
                        << "command:" << QString::fromStdString(taskPtr->name());
            QJsonObject err;
            err["error"] = QString("Unknown exception");
            qResult = QVariant(QJsonDocument(err).toJson(QJsonDocument::Compact));
        }

        QMetaObject::invokeMethod(QCoreApplication::instance(), [onResult, qResult, this]()
        {
            if(onResult)
            {
                onResult(qResult);
            }
            this->deleteLater();
        }, Qt::QueuedConnection);
    });
}
