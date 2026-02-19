#pragma once

#include <QObject>
#include <QVariant>
#include <QPointer>
#include <QtConcurrent/qtconcurrentrun.h>
#include <QMetaObject>
#include <QSharedPointer>
#include <QtCore/qmetaobject.h>
#include <QThreadPool>
#include <functional>
#include <QDebug>
#include <QCoreApplication>


class DapTaskRunner : public QObject
{
    Q_OBJECT
public:
    /// Dedicated thread pool for node commands (avoids global QThreadPool starvation)
    static QThreadPool* threadPool()
    {
        static QThreadPool pool;
        static bool initialized = false;
        if (!initialized) {
            pool.setMaxThreadCount(16);
            initialized = true;
        }
        return &pool;
    }

    template <typename T>
    static void run(const QString& className, const QVariant& param,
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
        runner->start(className, param, std::move(callback), helper);
    }

    static void run(const QString& className,
                    const QVariant& param,
                    std::function<void(const QVariant&)> callback = nullptr,
                    QObject* helper = nullptr)
    {
        DapTaskRunner* runner = new DapTaskRunner();
        runner->start(className, param, std::move(callback), helper);
    }

private:
    explicit DapTaskRunner(QObject* parent = nullptr);

    using Callback = std::function<void(QVariant)>;

    void start(const QString& className, const QVariant& param,
               Callback onResult,
               QObject* helper);
};
