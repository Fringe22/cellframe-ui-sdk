/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "QuotaFactory.h"
#include <QDebug>

#define LOG_TAG "[QuotaFactory]"

namespace CommandExecution {

static QuotaFactory* s_instance = nullptr;

QuotaFactory* QuotaFactory::instance() {
    if (!s_instance) {
        s_instance = new QuotaFactory();
    }
    return s_instance;
}

QuotaFactory::QuotaFactory() {
    registerBuiltinTypes();
}

void QuotaFactory::registerBuiltinTypes() {
    qDebug() << LOG_TAG << "Registering built-in quota types";
    
    // ReadOnlyAutoApproveQuota
    registerQuotaType("ReadOnlyAutoApprove", [](const QJsonObject&) {
        return std::make_shared<ReadOnlyAutoApproveQuota>();
    });
    
    // TrustedMethodsQuota
    registerQuotaType("TrustedMethods", [](const QJsonObject& json) {
        QStringList methods;
        QJsonArray methodsArray = json["methods"].toArray();
        for (const QJsonValue& v : methodsArray) {
            methods.append(v.toString());
        }
        return std::make_shared<TrustedMethodsQuota>(methods);
    });
    
    qDebug() << LOG_TAG << "Registered" << m_creators.size() << "built-in quota types";
}

void QuotaFactory::registerQuotaType(const QString& typeName, QuotaCreator creator) {
    if (m_creators.find(typeName) != m_creators.end()) {
        qWarning() << LOG_TAG << "Quota type already registered:" << typeName;
        return;
    }
    m_creators[typeName] = std::move(creator);
    qDebug() << LOG_TAG << "Registered quota type:" << typeName;
}

bool QuotaFactory::hasQuotaType(const QString& typeName) const {
    return m_creators.find(typeName) != m_creators.end();
}

QStringList QuotaFactory::registeredTypes() const {
    QStringList types;
    for (const auto& pair : m_creators) {
        types.append(pair.first);
    }
    return types;
}

std::shared_ptr<ISessionQuota> QuotaFactory::createFromJson(const QJsonObject& json) const {
    QString type = json["type"].toString();
    
    if (type.isEmpty()) {
        qWarning() << LOG_TAG << "createFromJson: Missing quota type in JSON";
        return nullptr;
    }
    
    auto it = m_creators.find(type);
    if (it == m_creators.end()) {
        qWarning() << LOG_TAG << "Unknown quota type:" << type;
        return nullptr;
    }
    
    try {
        auto quota = it->second(json);
        if (quota) {
            qDebug() << LOG_TAG << "Created quota:" << type;
        }
        return quota;
    } catch (const std::exception& e) {
        qWarning() << LOG_TAG << "Failed to create quota" << type << ":" << e.what();
        return nullptr;
    }
}

QList<std::shared_ptr<ISessionQuota>> QuotaFactory::createFromJsonArray(const QJsonArray& jsonArray) const {
    QList<std::shared_ptr<ISessionQuota>> quotas;
    
    for (const QJsonValue& value : jsonArray) {
        if (!value.isObject()) {
            qWarning() << LOG_TAG << "Invalid quota entry in array (not an object)";
            continue;
        }
        
        auto quota = createFromJson(value.toObject());
        if (quota) {
            quotas.append(quota);
        }
    }
    
    return quotas;
}

} // namespace CommandExecution

