/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IOperationProcessor.h"
#include "handlers/DapAbstractCommand.h"  // For OperationContext
#include <QObject>
#include <QVariantMap>
#include <QPointer>

class DapDataManager;
class IUIFormatter;

/**
 * @brief Singleton manager for user approval of operations
 * 
 * Handles the UI approval flow for both read and write operations.
 * Sends operation data to QML popup and receives user's decision.
 * 
 * Flow:
 * 1. setOperation() receives an IOperationProcessor
 * 2. sendDataToUI() formats and emits sendOperationData signal
 * 3. QML shows approval popup
 * 4. User approves/rejects
 * 5. userOperationApproved() handles the decision
 * 6. Processor executes or returns error
 */
class DapOperationUIManager : public QObject
{
    Q_OBJECT
public:
    static DapOperationUIManager* instance();
    ~DapOperationUIManager();

    /**
     * @brief Set operation for user approval
     * @param processor Operation processor implementing IOperationProcessor
     * 
     * If another operation is pending, returns false and doesn't accept new one.
     */
    bool setOperation(IOperationProcessor* processor);
    
    /**
     * @brief Check if waiting for user approval
     */
    bool isWaitingOperation() const { return m_processor != nullptr; }
    
    /**
     * @brief Set data manager for wallet/fee info
     */
    void setDataManager(DapDataManager* dataManager);
    
    /**
     * @brief Format operation data using UIFormatter system
     * 
     * Uses DapUIFormatterFactory to get appropriate formatter for the command
     * and generates UI markup from the operation context.
     * 
     * @param commandName Command name (e.g., "DapTxCreate")
     * @param ctx Operation context (contains effectiveParams and service data)
     * @return Formatted UI data with head/body
     */
    static QVariantMap formatWithFormatter(const QString& commandName,
                                           const OperationContext& ctx);

public slots:
    /**
     * @brief Handle user's approval decision
     * @param approved true if user approved, false if rejected
     */
    void userOperationApproved(bool approved);

signals:
    /**
     * @brief Signal to QML with operation data for popup
     * @param data Formatted operation info including:
     *   - operationType: "read" or "write"
     *   - commandName: command being executed
     *   - session: session info (source, displayName)
     *   - head/body: formatted display data from processor
     */
    void sendOperationData(const QVariantMap& data);

private slots:
    void operationFinished();

private:
    explicit DapOperationUIManager(QObject* parent = nullptr);
    void sendDataToUI();
    void clearOperation();

    static DapOperationUIManager* m_instance;
    
    IOperationProcessor* m_processor = nullptr;
    QPointer<QObject> m_processorQObject;  ///< QObject* for signal connections
    QPointer<DapDataManager> m_dataManager = nullptr;
};

