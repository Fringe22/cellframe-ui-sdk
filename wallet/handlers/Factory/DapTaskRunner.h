#pragma once

#include <QObject>
#include <QVariant>
#include <QPointer>
#include <QtConcurrent/qtconcurrentrun.h>
#include <QMetaObject>
#include <QSharedPointer>
#include <QtCore/qmetaobject.h>
#include <functional>
#include <QDebug>
#include <QCoreApplication>
#include "DapAbstractCommand.h"

// Forward declaration
namespace CommandExecution {
    class IExecutionSession;
}

/**
 * @brief Task runner for executing DapAbstractCommand instances
 * 
 * ALL commands MUST be executed with:
 * - session: IExecutionSession* - identifies who initiated the command (UI, Web3, etc.)
 * - opContext: OperationContext - contains runtime data (nodeUrl, nodeMode, sessionId, etc.)
 * 
 * Use runWithContext() - the ONLY entry point for command execution.
 * Session and opContext are REQUIRED and validated with asserts.
 */
class DapTaskRunner : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Execute command with full context (REQUIRED)
     * 
     * @param className Command class name (e.g. "DapTxCreate")
     * @param param Command parameters (QVariantMap)
     * @param opContext Operation context with runtime data (REQUIRED, validated)
     * @param session Execution session (REQUIRED, validated)
     * @param callback Result callback (lambda or std::function)
     * @param helper Optional helper object
     * 
     * Usage:
     *   // Lambda style
     *   DapTaskRunner::runWithContext(cmd, params, ctx, session, 
     *       [this](const QVariant& r) { handleResult(r); });
     *   
     *   // With QPointer safety for member functions
     *   QPointer<MyClass> self = this;
     *   DapTaskRunner::runWithContext(cmd, params, ctx, session,
     *       [self](const QVariant& r) { if (self) self->onResult(r); });
     */
    static void runWithContext(const QString& className,
                               const QVariant& param,
                               const OperationContext& opContext,
                               CommandExecution::IExecutionSession* session,
                               std::function<void(const QVariant&)> callback = nullptr,
                               QObject* helper = nullptr)
    {
        DapTaskRunner* runner = new DapTaskRunner();
        runner->start(className, param, std::move(callback), helper, session, opContext);
    }

private:
    explicit DapTaskRunner(QObject* parent = nullptr);

    using Callback = std::function<void(QVariant)>;

    void start(const QString& className, const QVariant& param,
               Callback onResult,
               QObject* helper,
               CommandExecution::IExecutionSession* session,
               const OperationContext& opContext);
};
