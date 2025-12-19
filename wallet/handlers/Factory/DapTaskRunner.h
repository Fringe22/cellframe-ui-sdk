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

// Forward declaration
namespace CommandExecution {
    class IExecutionSession;
}

class DapTaskRunner : public QObject
{
    Q_OBJECT
public:
    // Run without session (uses default UI session)
    template <typename T>
    static void run(const QString& className, const QVariant& param,
                    T* receiver, void (T::*method)(const QVariant&),
                    QObject* helper = nullptr)
    {
        runWithSession(className, param, nullptr, receiver, method, helper);
    }

    static void run(const QString& className,
                    const QVariant& param,
                    std::function<void(const QVariant&)> callback = nullptr,
                    QObject* helper = nullptr)
    {
        runWithSession(className, param, nullptr, std::move(callback), helper);
    }
    
    // Run with explicit session context
    template <typename T>
    static void runWithSession(const QString& className, const QVariant& param,
                               CommandExecution::IExecutionSession* session,
                               T* receiver, void (T::*method)(const QVariant&),
                               QObject* helper = nullptr)
    {
        QPointer<T> safeReceiver(receiver);

        auto callback = [safeReceiver, method](const QVariant& result)
        {
            if (safeReceiver)
            {
                (safeReceiver->*method)(result);
            }
            else
            {
                qDebug() << "Receiver was already deleted before callback.";
            }
        };

        DapTaskRunner* runner = new DapTaskRunner();
        runner->start(className, param, std::move(callback), helper, session);
    }

    static void runWithSession(const QString& className,
                               const QVariant& param,
                               CommandExecution::IExecutionSession* session,
                               std::function<void(const QVariant&)> callback = nullptr,
                               QObject* helper = nullptr)
    {
        DapTaskRunner* runner = new DapTaskRunner();
        runner->start(className, param, std::move(callback), helper, session);
    }

private:
    explicit DapTaskRunner(QObject* parent = nullptr);

    using Callback = std::function<void(QVariant)>;

    void start(const QString& className, const QVariant& param,
               Callback onResult,
               QObject* helper,
               CommandExecution::IExecutionSession* session = nullptr);
};
