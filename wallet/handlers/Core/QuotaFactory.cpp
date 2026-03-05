/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "QuotaFactory.h"
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "[QuotaFactory]"

namespace CommandExecution {

static QuotaFactory* s_instance = nullptr;

QuotaFactory* QuotaFactory::instance()
{
    if(!s_instance)
    {
        s_instance = new QuotaFactory();
    }
    return s_instance;
}

QuotaFactory::QuotaFactory()
{
    registerBuiltinTypes();
}

void QuotaFactory::registerBuiltinTypes()
{
    dapDebug() << LOG_TAG << "Registering built-in quota types";

    registerQuotaType("ReadOnlyAutoApprove", [](const DapJsonObject&)
    {
        return std::make_shared<ReadOnlyAutoApproveQuota>();
    });

    registerQuotaType("TrustedMethods", [](const DapJsonObject& json)
    {
        std::vector<std::string> methods;
        if(json.contains("methods"))
        {
            DapJsonArray methodsArray = json.value("methods").toArray();
            for(int i = 0; i < methodsArray.size(); ++i)
            {
                methods.push_back(methodsArray.at(i).toString());
            }
        }
        return std::make_shared<TrustedMethodsQuota>(methods);
    });

    dapDebug() << LOG_TAG << "Registered" << m_creators.size() << "built-in quota types";
}

void QuotaFactory::registerQuotaType(const std::string& typeName, QuotaCreator creator)
{
    if(m_creators.find(typeName) != m_creators.end())
    {
        dapWarning() << LOG_TAG << "Quota type already registered:" << typeName;
        return;
    }
    m_creators[typeName] = std::move(creator);
    dapDebug() << LOG_TAG << "Registered quota type:" << typeName;
}

bool QuotaFactory::hasQuotaType(const std::string& typeName) const
{
    return m_creators.find(typeName) != m_creators.end();
}

std::vector<std::string> QuotaFactory::registeredTypes() const
{
    std::vector<std::string> types;
    for(const auto& pair : m_creators)
    {
        types.push_back(pair.first);
    }
    return types;
}

std::shared_ptr<ISessionQuota> QuotaFactory::createFromJson(const DapJsonObject& json) const
{
    std::string type = json.value("type").toString();

    if(type.empty())
    {
        dapWarning() << LOG_TAG << "createFromJson: Missing quota type in JSON";
        return nullptr;
    }

    auto it = m_creators.find(type);
    if(it == m_creators.end())
    {
        dapWarning() << LOG_TAG << "Unknown quota type:" << type;
        return nullptr;
    }

    try
    {
        auto quota = it->second(json);
        if(quota)
        {
            dapDebug() << LOG_TAG << "Created quota:" << type;
        }
        return quota;
    }
    catch(const std::exception& e)
    {
        dapWarning() << LOG_TAG << "Failed to create quota" << type << ":" << e.what();
        return nullptr;
    }
}

std::vector<std::shared_ptr<ISessionQuota>> QuotaFactory::createFromJsonArray(const DapJsonArray& jsonArray) const
{
    std::vector<std::shared_ptr<ISessionQuota>> quotas;

    for(int i = 0; i < jsonArray.size(); ++i)
    {
        DapJsonValue value = jsonArray.at(i);
        if(!value.isObject())
        {
            dapWarning() << LOG_TAG << "Invalid quota entry in array (not an object)";
            continue;
        }

        auto quota = createFromJson(value.toObject());
        if(quota)
        {
            quotas.push_back(quota);
        }
    }

    return quotas;
}

} // namespace CommandExecution
