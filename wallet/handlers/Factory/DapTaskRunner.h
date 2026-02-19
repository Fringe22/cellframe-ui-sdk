#pragma once

#include <QObject>
#include <QVariant>
#include <QtConcurrent/qtconcurrentrun.h>
#include <QMetaObject>
#include <QThreadPool>
#include <QCoreApplication>
#include <functional>
#include <memory>
#include "DapAbstractCommand.h"
#include "DapRequestBoundary.h"

namespace CommandExecution {
    class IExecutionSession;
}

/**
 * @brief Task runner for executing DapAbstractCommand instances
 *
 * Commands are pure C++ and use executeCommand(DapJsonObject) -> DapJsonValue.
 * The runner handles Qt threading and QVariant conversion at the boundary.
 *
 * Use runWithContext() - the ONLY entry point for command execution.
 */
class DapTaskRunner : public QObject
{
    Q_OBJECT
public:
    static QThreadPool* threadPool()
    {
        static QThreadPool pool;
        static bool initialized = false;
        if(!initialized)
        {
            pool.setMaxThreadCount(16);
            initialized = true;
        }
        return &pool;
    }

    /**
     * @brief Execute command with full context (REQUIRED)
     *
     * @param className Command class name (e.g. "DapTxCreate")
     * @param param Command parameters (QVariantMap from Qt layer)
     * @param opContext Operation context with runtime data (REQUIRED)
     * @param session Execution session (REQUIRED)
     * @param callback Result callback - receives QVariant for Qt compatibility
     */
    static void runWithContext(const QString& className,
                               const QVariant& param,
                               const OperationContext& opContext,
                               CommandExecution::IExecutionSession* session,
                               std::function<void(const QVariant&)> callback = nullptr)
    {
        DapTaskRunner* runner = new DapTaskRunner();
        runner->start(className, param, std::move(callback), session, opContext);
    }

private:
    explicit DapTaskRunner(QObject* parent = nullptr);

    using Callback = std::function<void(QVariant)>;

    void start(const QString& className, const QVariant& param,
               Callback onResult,
               CommandExecution::IExecutionSession* session,
               const OperationContext& opContext);
};
