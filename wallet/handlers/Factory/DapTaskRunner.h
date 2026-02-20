#pragma once

#include <string>
#include <functional>
#include <memory>
#include <DapJsonCpp/DapJsonDocument.h>
#include "DapAbstractCommand.h"

namespace CommandExecution {
    class IExecutionSession;
}

/**
 * @brief Pure C++ task runner for executing DapAbstractCommand instances
 *
 * Commands use executeCommand(DapJsonObject) -> DapJsonValue.
 * The runner handles threading; Qt conversion stays at the caller boundary.
 *
 * IMPORTANT: Call setMainThreadPoster() once at startup before any run() calls.
 * The poster is used to marshal callbacks back to the main thread.
 */
class DapTaskRunner
{
public:
    using ResultCallback = std::function<void(const DapJsonValue&)>;
    using MainThreadPoster = std::function<void(std::function<void()>)>;

    /**
     * @brief Set callback dispatcher for marshaling results to main thread
     * Must be called once at startup from the Qt layer, e.g.:
     *   DapTaskRunner::setMainThreadPoster([](std::function<void()> fn) {
     *       QMetaObject::invokeMethod(qApp, std::move(fn), Qt::QueuedConnection);
     *   });
     */
    static void setMainThreadPoster(MainThreadPoster poster);

    /**
     * @brief Shutdown the thread pool: clear pending tasks, wait for running ones
     *
     * @param timeoutMs Max time to wait for running tasks to complete.
     *        0 = detach threads immediately without waiting.
     */
    static void shutdown(int timeoutMs = 100);

    /**
     * @brief Execute command asynchronously on thread pool
     *
     * @param className Command class name for DapWorkerFactory
     * @param params Command parameters (pure C++)
     * @param opContext Operation context with runtime data
     * @param session Execution session (REQUIRED)
     * @param callback Result callback - called on main thread via poster
     */
    static void run(const std::string& className,
                    const DapJsonObject& params,
                    const OperationContext& opContext,
                    CommandExecution::IExecutionSession* session,
                    ResultCallback callback = nullptr);

private:
    static MainThreadPoster s_poster;
};
