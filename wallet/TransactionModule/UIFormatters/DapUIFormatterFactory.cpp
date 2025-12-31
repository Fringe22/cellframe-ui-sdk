/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapUIFormatterFactory.h"
#include "DapDefaultUIFormatter.h"
#include <QDebug>

#define LOG_TAG "[DapUIFormatterFactory]"

DapUIFormatterFactory* DapUIFormatterFactory::s_instance = nullptr;

DapUIFormatterFactory* DapUIFormatterFactory::instance()
{
    if (!s_instance) {
        s_instance = new DapUIFormatterFactory();
    }
    return s_instance;
}

DapUIFormatterFactory::DapUIFormatterFactory(QObject* parent)
    : QObject(parent)
    , m_defaultFormatter(new DapDefaultUIFormatter(this))
{
    qInfo() << LOG_TAG << "Created";
}

DapUIFormatterFactory::~DapUIFormatterFactory()
{
    // Clean up cached instances
    qDeleteAll(m_instanceCache);
    m_instanceCache.clear();
    
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

void DapUIFormatterFactory::registerFormatter(const QString& commandName, 
                                               FormatterCreator creator)
{
    if (m_formatterMap.contains(commandName)) {
        qWarning() << LOG_TAG << "Formatter for" << commandName << "already registered";
        return;
    }
    
    m_formatterMap[commandName] = creator;
    qDebug() << LOG_TAG << "Registered formatter for:" << commandName;
}

IUIFormatter* DapUIFormatterFactory::getFormatter(const QString& commandName)
{
    // Check cache first
    if (m_instanceCache.contains(commandName)) {
        return m_instanceCache.value(commandName);
    }
    
    // Check if we have a specific formatter
    auto it = m_formatterMap.find(commandName);
    if (it != m_formatterMap.end()) {
        IUIFormatter* formatter = it.value()();
        if (formatter) {
            m_instanceCache[commandName] = formatter;
            qDebug() << LOG_TAG << "Created formatter for:" << commandName;
            return formatter;
        }
    }
    
    // Fall back to default formatter
    qDebug() << LOG_TAG << "Using default formatter for:" << commandName;
    return m_defaultFormatter.data();
}

QVariantMap DapUIFormatterFactory::format(const QString& commandName,
                                          const OperationContext& ctx)
{
    IUIFormatter* formatter = getFormatter(commandName);
    return formatter->format(ctx);
}

QJsonObject DapUIFormatterFactory::formatForQueueList(const QString& commandName,
                                                       const OperationContext& ctx)
{
    IUIFormatter* formatter = getFormatter(commandName);
    return formatter->formatForQueueList(ctx);
}

bool DapUIFormatterFactory::hasFormatter(const QString& commandName) const
{
    return m_formatterMap.contains(commandName);
}

QStringList DapUIFormatterFactory::registeredCommands() const
{
    return m_formatterMap.keys();
}

