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
    DapTransactionProcessor* createProcessor(DapDataManager* dataManager,
                                           const QStringList& commands,
                                           const QVariantMap& params,
                                           std::function<void(const QVariant&)> callback = nullptr);

    // Create processor instance with class method
    template<typename T>
    DapTransactionProcessor* createProcessor(DapDataManager* dataManager,
                                           const QStringList& commands,
                                           const QVariantMap& params,
                                           T* receiver,
                                           void (T::*method)(const QVariant&))
    {
        auto callback = [receiver, method](const QVariant& result) {
            if (receiver)
                (receiver->*method)(result);
        };
        return createProcessor(dataManager, commands, params, callback);
    }

    // Registration method
    void registerProcessor(const QStringList& commands,
                         std::function<DapTransactionProcessor*()> creator);

private:
    explicit DapTransactionProcessorFactory(QObject* parent = nullptr);
    DapTransactionProcessor* getProcessorByCommands(DapDataManager* dataManager, const QStringList& commands);

    QMap<QStringList, ProcessorCreator> m_processorMap;
};

// Auto-registrar class for processors
template<typename T>
class DapTransactionProcessorAutoRegistrar
{
public:
    DapTransactionProcessorAutoRegistrar(const QStringList& commands)
    {
        DapTransactionProcessorFactory::instance()->registerProcessor(
            commands,
            []() { return new T(); }
        );
    }
};

// Macro for easy processor registration
#define REGISTER_PROCESSOR(ProcessorClass, cmd1, cmd2) \
namespace { \
    static DapTransactionProcessorAutoRegistrar<ProcessorClass> _auto_registrar_##ProcessorClass(QStringList{cmd1, cmd2}); \
} 
