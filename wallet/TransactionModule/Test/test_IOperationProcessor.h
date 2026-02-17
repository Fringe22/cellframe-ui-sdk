/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include "IOperationProcessor.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "DataManager/NodeConfig.h"

// Forward declarations
class ReadOperationProcessor;
class NoQueueWriteProcessor;
class QueuedWriteProcessor;

/**
 * @brief Tests for IOperationProcessor interface and implementations
 * 
 * Tests:
 * - Interface contract compliance
 * - Lifecycle: prepare -> execute/cancel
 * - Callback behavior
 * - Context management
 */
class TestIOperationProcessor : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Interface contract tests
    void testOperationTypeEnum();
    void testExecutionResultOk();
    void testExecutionResultError();
    
    // ReadOperationProcessor tests
    void testReadProcessorCommandName();
    void testReadProcessorOperationType();
    void testReadProcessorPrepareAlwaysSucceeds();
    void testReadProcessorIsReadyAlways();
    void testReadProcessorEffectiveParamsEqualsUserParams();
    void testReadProcessorCancel();
    void testReadProcessorAsQObject();
    
    // NoQueueWriteProcessor tests
    void testNoQueueProcessorCommandName();
    void testNoQueueProcessorOperationType();
    void testNoQueueProcessorPrepareAlwaysSucceeds();
    void testNoQueueProcessorIsReadyAlways();
    void testNoQueueProcessorEffectiveParamsEqualsUserParams();
    void testNoQueueProcessorCancel();
    void testNoQueueProcessorAsQObject();
    
    // QueuedWriteProcessor tests
    void testQueuedProcessorCommandName();
    void testQueuedProcessorOperationType();
    void testQueuedProcessorIsReadyAfterPrepare();
    void testQueuedProcessorCancel();
    void testQueuedProcessorAsQObject();
    
    // Common behavior tests
    void testAllProcessorsHaveFinishedSignal();
    
private:
    std::unique_ptr<IOperationProcessor> createReadProcessor();
    std::unique_ptr<IOperationProcessor> createNoQueueProcessor();
    std::unique_ptr<IOperationProcessor> createQueuedProcessor();
    
    CommandExecution::CommandRequest createTestRequest(const QString& commandName);
    NodeConfig createTestNodeConfig();
};
