#pragma once

#include <functional>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QDebug>
#include <QScopedPointer>
#include "handlers/DapAbstractCommand.h"

#define REGISTER_DAP_COMMAND(ClassName, ...) \
namespace { \
    static WorkerAutoRegistrar<ClassName, ##__VA_ARGS__> _auto_registrar_##ClassName; \
}


class DapWorkerFactory: public QObject
{
public:
    using Creator = std::function<DapAbstractCommand*(const QString&, QObject*)>;

    static DapWorkerFactory* instance()
    {
        static QScopedPointer<DapWorkerFactory> instance(new DapWorkerFactory);
        return instance.data();
    }

    void registerWorker(const QString& name, Creator creator);

    DapAbstractCommand* createWorker(const QString& name, QObject* helper = nullptr) const;
    ~DapWorkerFactory() override;
private:
    QMap<QString, Creator> m_creators;
    DapWorkerFactory() = default;
};

template<typename T, typename... ExtraArgs>
class DapWorkerAutoRegistrar
{
public:
    DapWorkerAutoRegistrar(const QString& name) {
        DapWorkerFactory::instance()->registerWorker(name, [&name](const QString& serviceName, QObject* helper) -> DapAbstractCommand*
                                                 {
                                                     return createInstance(serviceName, helper);
                                                 });
    }

private:
    static DapAbstractCommand* createInstance(const QString& serviceName, QObject* helper)
    {
        return unpackAndCreate(serviceName, helper, std::index_sequence_for<ExtraArgs...>{});
    }

    template<std::size_t... I>
    static DapAbstractCommand* unpackAndCreate(const QString& serviceName, QObject* helper, std::index_sequence<I...>)
    {
        return new T(serviceName, helper);
    }
};

