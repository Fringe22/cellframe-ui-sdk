/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include "OperationProcessorFactory.h"
#include "IOperationProcessor.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "DataManager/NodeConfig.h"

/**
 * @brief Tests for OperationProcessorFactory
 * 
 * Tests:
 * - Processor type determination from descriptor
 * - Creation of correct processor types
 * - Initial processor state
 */
class TestOperationProcessorFactory : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Type determination tests
    void testDetermineTypeRead();
    void testDetermineTypeWriteQueued();
    void testDetermineTypeWriteNoQueue();
    
    // Processor creation tests
    void testCreateReadProcessor();
    void testCreateQueuedWriteProcessor();
    void testCreateNoQueueWriteProcessor();
    
    // Processor properties tests
    void testReadProcessorProperties();
    void testQueuedWriteProcessorProperties();
    void testNoQueueWriteProcessorProperties();
    
private:
    CommandExecution::CommandRequest createTestRequest(const QString& commandName);
    NodeConfig createTestNodeConfig();
};
