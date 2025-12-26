/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include <QSignalSpy>
#include "CommandRouter.h"
#include "handlers/Dispatcher/AppCommandDispatcher.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Core/ISessionQuota.h"
#include "DataManager/NodeConfig.h"

/**
 * @brief Tests for CommandRouter
 * 
 * Tests:
 * - Initialization and singleton pattern
 * - Routing based on QuotaDecision (AutoApproved vs ApprovalRequired)
 * - Integration with OperationProcessorFactory
 */
class TestCommandRouter : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // Singleton tests
    void testSingletonInstance();
    void testInitialization();
    
    // Routing tests (unit tests, not integration)
    void testRouteCreatesCorrectProcessorForRead();
    void testRouteCreatesCorrectProcessorForWrite();
    void testRouteCreatesCorrectProcessorForWriteNoQueue();
    
private:
    CommandExecution::CommandRequest createTestRequest(const QString& commandName);
    
    bool m_wasInitialized = false;
};
