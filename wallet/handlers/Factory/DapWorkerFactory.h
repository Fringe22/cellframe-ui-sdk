#pragma once

#include <functional>
#include <map>
#include <string>
#include <memory>
#include <cassert>
#include "DapAbstractCommand.h"

#define REGISTER_DAP_COMMAND(ClassName) \
namespace { \
    static DapWorkerAutoRegistrar<ClassName> _auto_registrar_##ClassName(#ClassName); \
}

class DapWorkerFactory
{
public:
    using Creator = std::function<DapAbstractCommand*(const std::string&)>;

    static DapWorkerFactory* instance()
    {
        static std::unique_ptr<DapWorkerFactory> inst(new DapWorkerFactory);
        return inst.get();
    }

    void registerWorker(const std::string& name, Creator creator);
    DapAbstractCommand* createWorker(const std::string& name) const;
    ~DapWorkerFactory() = default;

private:
    std::map<std::string, Creator> m_creators;
    DapWorkerFactory() = default;
};

template<typename T>
class DapWorkerAutoRegistrar
{
public:
    DapWorkerAutoRegistrar(const char* name)
    {
        DapWorkerFactory::instance()->registerWorker(
            name,
            [](const std::string& serviceName) -> DapAbstractCommand*
            {
                return new T(serviceName);
            });
    }
};
