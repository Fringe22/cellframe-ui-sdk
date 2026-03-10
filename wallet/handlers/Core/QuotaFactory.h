/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef QUOTA_FACTORY_H
#define QUOTA_FACTORY_H

#include "ISessionQuota.h"
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <functional>
#include <memory>
#include <map>
#include <vector>
#include <string>

namespace CommandExecution {

/**
 * @brief Factory for creating and deserializing session quotas
 */
class QuotaFactory
{
public:
    using QuotaCreator = std::function<std::shared_ptr<ISessionQuota>(const DapJsonObject&)>;

    static QuotaFactory* instance();

    void registerQuotaType(const std::string& typeName, QuotaCreator creator);
    bool hasQuotaType(const std::string& typeName) const;
    std::vector<std::string> registeredTypes() const;

    std::shared_ptr<ISessionQuota> createFromJson(const DapJsonObject& json) const;
    std::vector<std::shared_ptr<ISessionQuota>> createFromJsonArray(const DapJsonArray& jsonArray) const;

private:
    QuotaFactory();
    void registerBuiltinTypes();

    std::map<std::string, QuotaCreator> m_creators;
};

template<typename T>
class QuotaTypeRegistrar
{
public:
    explicit QuotaTypeRegistrar(const std::string& typeName)
    {
        QuotaFactory::instance()->registerQuotaType(typeName,
            [](const DapJsonObject& json) -> std::shared_ptr<ISessionQuota>
            {
                return T::fromJson(json);
            });
    }
};

#define REGISTER_QUOTA_TYPE(ClassName) \
    namespace { \
        static QuotaTypeRegistrar<ClassName> s_##ClassName##_quota_registrar(ClassName().quotaType()); \
    }

} // namespace CommandExecution

#endif // QUOTA_FACTORY_H
