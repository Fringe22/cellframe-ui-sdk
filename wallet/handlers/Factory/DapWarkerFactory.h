#pragma once

#include <functional>
#include <unordered_map>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QDebug>
#include <QScopedPointer>
#include "handlers/DapAbstractCommand.h"

class DapWarkerFactory: public QObject
{
public:
    using Creator = std::function<DapAbstractCommand*(const QString&, QObject*, const QVariantList&)>;

    static DapWarkerFactory* instance()
    {
        static QScopedPointer<DapWarkerFactory> instance(new DapWarkerFactory);
        return instance.data();
    }

    void registerWorker(const QString& name, Creator creator);

    DapAbstractCommand* createWorker(const QString& name, QObject* parent = nullptr, const QVariantList& extraArgs = {}) const;
    ~DapWarkerFactory() override;
private:
    std::unordered_map<QString, Creator> m_creators;
    DapWarkerFactory() = default;
};

template<typename T, typename... ExtraArgs>
class DapWorkerAutoRegistrar
{
public:
    DapWorkerAutoRegistrar(const QString& name) {
        DapWarkerFactory::instance()->registerWorker(name, [&name](const QString& serviceName, QObject* parent, const QVariantList& args) -> DapAbstractCommand*
                                                 {
                                                     if (args.size() != sizeof...(ExtraArgs)) {
                                                         qWarning() << "Argument count mismatch for" << name << ": expected" << sizeof...(ExtraArgs) << ", got" << args.size();
                                                         return nullptr;
                                                     }
                                                     return createInstance(serviceName, parent, args);
                                                 });
    }

private:
    static DapAbstractCommand* createInstance(const QString& serviceName, QObject* parent, const QVariantList& args)
    {
        return unpackAndCreate(serviceName, parent, args, std::index_sequence_for<ExtraArgs...>{});
    }

    template<std::size_t... I>
    static DapAbstractCommand* unpackAndCreate(const QString& serviceName, QObject* parent, const QVariantList& args, std::index_sequence<I...>)
    {
        return new T(serviceName, parent, args[I].value<std::decay_t<ExtraArgs>>()...);
    }
};
