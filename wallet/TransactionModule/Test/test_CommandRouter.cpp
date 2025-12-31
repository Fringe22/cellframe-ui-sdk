/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_CommandRouter.h"
#include "OperationProcessorFactory.h"

#include <QDebug>

using CommandExecution::CommandRequest;
using CommandExecution::CommandDescriptor;
using CommandExecution::CommandType;
using CommandExecution::QuotaDecision;
using CommandExecution::ApprovalRequirement;
using CommandExecution::AppCommandDispatcher;

void TestCommandRouter::initTestCase()
{
    qDebug() << "\n=== CommandRouter Test Initialization ===";
    m_wasInitialized = CommandRouter::instance()->isInitialized();
}

void TestCommandRouter::cleanupTestCase()
{
    qDebug() << "\n=== CommandRouter Test Cleanup ===";
}

void TestCommandRouter::init()
{
    // Setup before each test
}

void TestCommandRouter::cleanup()
{
    // Clean up after each test
}

// === Singleton tests ===

void TestCommandRouter::testSingletonInstance()
{
    qDebug() << "\n=== Testing Singleton Instance ===";
    
    auto router1 = CommandRouter::instance();
    auto router2 = CommandRouter::instance();
    
    QVERIFY2(router1 != nullptr, "Router instance should not be null");
    QVERIFY2(router1 == router2, "Multiple calls should return same instance");
}

void TestCommandRouter::testInitialization()
{
    qDebug() << "\n=== Testing Initialization ===";
    
    auto router = CommandRouter::instance();
    
    // Router should be initialized in real app via DapModulesController
    // In tests, it may or may not be initialized depending on test setup
    if (m_wasInitialized) {
        QVERIFY2(router->isInitialized(), "Router should be initialized");
    } else {
        qDebug() << "Note: Router was not initialized before tests (expected in unit tests)";
    }
}

// === Routing tests (using factory directly) ===

void TestCommandRouter::testRouteCreatesCorrectProcessorForRead()
{
    qDebug() << "\n=== Testing processor creation for Read command ===";
    
    CommandDescriptor descriptor(
        "TestReadCommand",
        CommandType::Read,
        "test"
    );
    
    auto request = createTestRequest("TestReadCommand");
    auto nodeConfig = NodeConfig::local();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should be created");
    QCOMPARE(processor->operationType(), OperationType::Read);
    QCOMPARE(processor->commandName(), QString("TestReadCommand"));
    
    // Read processor should be ready immediately (no enrichment)
    QVERIFY2(processor->isReady(), "Read processor should be ready immediately");
}

void TestCommandRouter::testRouteCreatesCorrectProcessorForWrite()
{
    qDebug() << "\n=== Testing processor creation for Write command ===";
    
    CommandDescriptor descriptor(
        "TestWriteCommand",
        CommandType::Write,
        "test",
        ApprovalRequirement::Optional,
        "",
        {},
        true  // useQueue = true
    );
    
    auto request = createTestRequest("TestWriteCommand");
    auto nodeConfig = NodeConfig::local();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should be created");
    QCOMPARE(processor->operationType(), OperationType::WriteQueued);
    QCOMPARE(processor->commandName(), QString("TestWriteCommand"));
    
    // WriteQueued processor needs enrichment
    QVERIFY2(!processor->isReady(), "Write processor should not be ready before prepare");
}

void TestCommandRouter::testRouteCreatesCorrectProcessorForWriteNoQueue()
{
    qDebug() << "\n=== Testing processor creation for WriteNoQueue command ===";
    
    CommandDescriptor descriptor(
        "TestNoQueueCommand",
        CommandType::Write,
        "test",
        ApprovalRequirement::Optional,
        "",
        {},
        false  // useQueue = false
    );
    
    auto request = createTestRequest("TestNoQueueCommand");
    auto nodeConfig = NodeConfig::local();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should be created");
    QCOMPARE(processor->operationType(), OperationType::WriteNoQueue);
    QCOMPARE(processor->commandName(), QString("TestNoQueueCommand"));
    
    // NoQueue processor should be ready immediately (no enrichment)
    QVERIFY2(processor->isReady(), "NoQueue processor should be ready immediately");
}

// === Helper methods ===

CommandExecution::CommandRequest TestCommandRouter::createTestRequest(const QString& commandName)
{
    return CommandRequest::forUI(
        commandName,
        {{"testParam", "testValue"}},
        [](const QVariant&) {},
        [](int, const QString&) {}
    );
}

QTEST_MAIN(TestCommandRouter)
