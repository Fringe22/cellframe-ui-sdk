#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QMap>
#include <QPointer>
#include <QScopedPointer>
#include "DapTransactionProcessor.h"

class DapDataManager;

class DapTransactionProcessorFactory : public QObject
{
    Q_OBJECT
public:
    using ProcessorCreator = std::function<DapTransactionProcessor*()>;

    static DapTransactionProcessorFactory* instance()
    {
        static QScopedPointer<DapTransactionProcessorFactory> instance(new DapTransactionProcessorFactory(nullptr));
        return instance.data();
    }

    // Create processor instance with callback
    DapTransactionProcessor* createProcessor(const QString &command, const QVariantMap& params,
                                             std::function<void(const QVariant&)> callback = nullptr, bool isNoQueue = false);

    // Create processor instance with class method
    template<typename T>
    DapTransactionProcessor* createProcessor(const QString& command,
                                           const QVariantMap& params,
                                           T* receiver,
                                           void (T::*method)(const QVariant&), bool isNoQueue = false)
    {
        auto callback = [receiver, method](const QVariant& result) {
            if (receiver)
                (receiver->*method)(result);
        };
        return createProcessor(command, params, callback, isNoQueue);
    }

    // Registration method
    void registerProcessor(const QString &command,
                           std::function<DapTransactionProcessor*()> creator);

private:
    explicit DapTransactionProcessorFactory(QObject* parent = nullptr);
    DapTransactionProcessor* getProcessorByCommand(const QString &command);

    QMap<QString, ProcessorCreator> m_processorMap;
};

// Auto-registrar class for processors
template<typename T>
class DapTransactionProcessorAutoRegistrar
{
public:
    DapTransactionProcessorAutoRegistrar(const QString& commands)
    {
        DapTransactionProcessorFactory::instance()->registerProcessor(
            commands,
            []() { return new T(); }
        );
    }
};

// Macro for easy processor registration
#define REGISTER_PROCESSOR(ProcessorClass, cmd) \
namespace { \
    static DapTransactionProcessorAutoRegistrar<ProcessorClass> _auto_registrar_##ProcessorClass(QString(cmd)); \
} 
