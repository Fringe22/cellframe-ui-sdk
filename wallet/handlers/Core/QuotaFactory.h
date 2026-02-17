/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef QUOTA_FACTORY_H
#define QUOTA_FACTORY_H

#include "ISessionQuota.h"
#include <QString>
#include <QJsonObject>
#include <functional>
#include <memory>
#include <map>

namespace CommandExecution {

/**
 * @brief Factory for creating and deserializing session quotas
 * 
 * QuotaFactory provides:
 * - Registration of quota creators by type name
 * - Deserialization of quotas from JSON
 * - Extensibility for custom quota types
 * 
 * Built-in quota types are auto-registered:
 * - ReadOnlyAutoApprove
 * - TrustedMethods
 * - AmountLimit
 * - TransactionLimit
 * - CategoryRestriction
 * 
 * Usage for custom quotas:
 * @code
 * // Register custom quota type
 * QuotaFactory::instance()->registerQuotaType("MyCustomQuota", 
 *     [](const QJsonObject& json) {
 *         return std::make_shared<MyCustomQuota>(json["param"].toString());
 *     });
 * 
 * // Deserialize from JSON
 * auto quota = QuotaFactory::instance()->createFromJson(json);
 * @endcode
 */
class QuotaFactory {
public:
    using QuotaCreator = std::function<std::shared_ptr<ISessionQuota>(const QJsonObject&)>;
    
    static QuotaFactory* instance();
    
    /**
     * @brief Register a quota type creator
     * 
     * @param typeName Quota type name (must match quotaType() return value)
     * @param creator Function that creates quota from JSON
     */
    void registerQuotaType(const QString& typeName, QuotaCreator creator);
    
    /**
     * @brief Check if quota type is registered
     */
    bool hasQuotaType(const QString& typeName) const;
    
    /**
     * @brief Get all registered quota type names
     */
    QStringList registeredTypes() const;
    
    /**
     * @brief Create quota from JSON configuration
     * 
     * @param json JSON object with "type" field and quota-specific configuration
     * @return Quota instance or nullptr if type unknown or creation failed
     */
    std::shared_ptr<ISessionQuota> createFromJson(const QJsonObject& json) const;
    
    /**
     * @brief Create multiple quotas from JSON array
     * 
     * @param jsonArray Array of quota JSON objects
     * @return List of successfully created quotas
     */
    QList<std::shared_ptr<ISessionQuota>> createFromJsonArray(const QJsonArray& jsonArray) const;
    
private:
    QuotaFactory();
    void registerBuiltinTypes();
    
    std::map<QString, QuotaCreator> m_creators;
};

/**
 * @brief Helper for auto-registration of quota types
 * 
 * Usage:
 * @code
 * // In .cpp file:
 * REGISTER_QUOTA_TYPE(MyCustomQuota)
 * @endcode
 */
template<typename T>
class QuotaTypeRegistrar {
public:
    explicit QuotaTypeRegistrar(const QString& typeName) {
        QuotaFactory::instance()->registerQuotaType(typeName, 
            [](const QJsonObject& json) -> std::shared_ptr<ISessionQuota> {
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

