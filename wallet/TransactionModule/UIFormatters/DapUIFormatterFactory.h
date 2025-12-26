/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QString>
#include <QMap>
#include <QScopedPointer>
#include <functional>
#include "IUIFormatter.h"

class DapDefaultUIFormatter;

/**
 * @brief Factory for creating UI formatters
 * 
 * Manages registration and retrieval of command-specific formatters.
 * Falls back to DapDefaultUIFormatter for commands without specific formatters.
 * 
 * Usage:
 * @code
 * // Format operation data
 * QVariantMap uiData = DapUIFormatterFactory::instance()->format("DapTxCreate", ctx);
 * @endcode
 */
class DapUIFormatterFactory : public QObject
{
    Q_OBJECT
    
public:
    using FormatterCreator = std::function<IUIFormatter*()>;
    
    /**
     * @brief Get singleton instance
     */
    static DapUIFormatterFactory* instance();
    
    /**
     * @brief Get formatter for command
     * @param commandName Command name (e.g., "DapTxCreate")
     * @return Formatter instance (never null - returns default if not found)
     * 
     * Note: Caller does NOT own the returned pointer.
     * Formatters are managed by the factory.
     */
    IUIFormatter* getFormatter(const QString& commandName);
    
    /**
     * @brief Format operation data for confirmation dialog
     * 
     * Convenience method that gets formatter and calls format()
     * 
     * @param commandName Command name
     * @param ctx Operation context (contains effectiveParams and service data)
     * @return Formatted UI data for approval popup
     */
    QVariantMap format(const QString& commandName, const OperationContext& ctx);
    
    /**
     * @brief Format operation data for queue list display
     * 
     * Convenience method that gets formatter and calls formatForQueueList()
     * 
     * @param commandName Command name  
     * @param ctx Operation context
     * @return QJsonObject with fields for queue list display
     */
    QJsonObject formatForQueueList(const QString& commandName, const OperationContext& ctx);
    
    /**
     * @brief Register a formatter for a command
     * @param commandName Command name to register for
     * @param creator Factory function to create formatter instance
     */
    void registerFormatter(const QString& commandName, FormatterCreator creator);
    
    /**
     * @brief Check if a specific formatter exists for command
     */
    bool hasFormatter(const QString& commandName) const;
    
    /**
     * @brief Get list of registered command names
     */
    QStringList registeredCommands() const;
    
private:
    explicit DapUIFormatterFactory(QObject* parent = nullptr);
    ~DapUIFormatterFactory() override;
    
    static DapUIFormatterFactory* s_instance;
    
    QMap<QString, FormatterCreator> m_formatterMap;
    QMap<QString, IUIFormatter*> m_instanceCache;  // Cache created instances
    
    QScopedPointer<DapDefaultUIFormatter> m_defaultFormatter;
};

/**
 * @brief Auto-registrar for formatters
 * 
 * Usage in formatter .cpp file:
 * @code
 * REGISTER_FORMATTER(DapTxCreateFormatter, "DapTxCreate")
 * @endcode
 */
template<typename T>
class DapUIFormatterAutoRegistrar
{
public:
    explicit DapUIFormatterAutoRegistrar(const QString& commandName)
    {
        DapUIFormatterFactory::instance()->registerFormatter(
            commandName,
            []() -> IUIFormatter* { return new T(); }
        );
    }
};

/**
 * @brief Macro for easy formatter registration
 * 
 * Place in .cpp file after includes:
 * REGISTER_FORMATTER(DapTxCreateFormatter, "DapTxCreate")
 */
#define REGISTER_FORMATTER(FormatterClass, commandName) \
    namespace { \
        static DapUIFormatterAutoRegistrar<FormatterClass> \
            _auto_registrar_##FormatterClass(QString(commandName)); \
    }
