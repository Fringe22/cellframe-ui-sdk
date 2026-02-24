/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef APP_COMMAND_RUNNER_H
#define APP_COMMAND_RUNNER_H

#include "AppCommandDispatcher.h"
#include <QPointer>
#include <functional>

/**
 * @brief Type-safe static helper for dispatching commands through AppCommandDispatcher
 *
 * Replaces macro-based DapCommandInvocationHelper with proper C++ class.
 * Each method group corresponds to a session type:
 *   - runUI()          -- for user-initiated commands (Q_INVOKABLE, QML)
 *   - runSystem()      -- for background/timer/startup commands
 *   - runWithSession() -- for commands with explicit session (Web3, etc.)
 *
 * Overloads:
 *   - Lambda / std::function callback (nullptr = fire-and-forget)
 *   - Member pointer + receiver (auto QPointer lifetime safety)
 */
class AppCommandRunner
{
public:
    // ==================== UI Session ====================

    /**
     * @brief Dispatch UI command with lambda/std::function callback
     * @param cmd     Command class name (e.g. "DapGetWalletInfoCommand")
     * @param params  QVariantMap with command parameters
     * @param callback Result handler (nullptr for fire-and-forget)
     */
    static void runUI(const QString& cmd, const QVariantMap& params,
                      std::function<void(const QVariant&)> callback = nullptr)
    {
        CommandExecution::AppCommandDispatcher::instance()->dispatch(
            CommandExecution::CommandRequest::forUI(cmd, params, std::move(callback)));
    }

    /**
     * @brief Dispatch UI command with member function callback
     *
     * Automatically wraps receiver in QPointer for safe invocation.
     *
     * @param cmd      Command class name
     * @param params   QVariantMap with command parameters
     * @param receiver QObject-derived receiver (must outlive or be checked)
     * @param method   Member function pointer void(const QVariant&)
     */
    template<typename T>
    static void runUI(const QString& cmd, const QVariantMap& params,
                      T* receiver, void (T::*method)(const QVariant&))
    {
        QPointer<T> self = receiver;
        runUI(cmd, params, [self, method](const QVariant& result)
        {
            if(self) (self->*method)(result);
        });
    }

    // ==================== System Session ====================

    /**
     * @brief Dispatch system command with lambda/std::function callback
     * @param cmd     Command class name
     * @param params  QVariantMap with command parameters
     * @param callback Result handler (nullptr for fire-and-forget)
     */
    static void runSystem(const QString& cmd, const QVariantMap& params,
                          std::function<void(const QVariant&)> callback = nullptr)
    {
        CommandExecution::AppCommandDispatcher::instance()->dispatch(
            CommandExecution::CommandRequest::forSystem(cmd, params, std::move(callback)));
    }

    /**
     * @brief Dispatch system command with member function callback
     */
    template<typename T>
    static void runSystem(const QString& cmd, const QVariantMap& params,
                          T* receiver, void (T::*method)(const QVariant&))
    {
        QPointer<T> self = receiver;
        runSystem(cmd, params, [self, method](const QVariant& result)
        {
            if(self) (self->*method)(result);
        });
    }

    // ==================== Explicit Session ====================

    /**
     * @brief Dispatch command with explicit session and lambda/std::function callback
     * @param cmd      Command class name
     * @param params   QVariantMap with command parameters
     * @param session  IExecutionSession* (MUST NOT be nullptr)
     * @param callback Result handler (nullptr for fire-and-forget)
     */
    static void runWithSession(const QString& cmd, const QVariantMap& params,
                               CommandExecution::IExecutionSession* session,
                               std::function<void(const QVariant&)> callback = nullptr)
    {
        CommandExecution::AppCommandDispatcher::instance()->dispatch(
            CommandExecution::CommandRequest::forSession(cmd, params, session, std::move(callback)));
    }

    /**
     * @brief Dispatch command with explicit session and member function callback
     */
    template<typename T>
    static void runWithSession(const QString& cmd, const QVariantMap& params,
                               CommandExecution::IExecutionSession* session,
                               T* receiver, void (T::*method)(const QVariant&))
    {
        QPointer<T> self = receiver;
        runWithSession(cmd, params, session, [self, method](const QVariant& result)
        {
            if(self) (self->*method)(result);
        });
    }

    // ==================== Raw Dispatch ====================

    /**
     * @brief Dispatch a pre-built CommandRequest directly
     *
     * Use when you need full control over the request (e.g. custom onError,
     * manually configured fields, etc.).
     *
     * @param request Fully configured CommandRequest
     */
    static void dispatch(CommandExecution::CommandRequest& request)
    {
        CommandExecution::AppCommandDispatcher::instance()->dispatch(request);
    }

private:
    AppCommandRunner() = delete;
};

#endif // APP_COMMAND_RUNNER_H
