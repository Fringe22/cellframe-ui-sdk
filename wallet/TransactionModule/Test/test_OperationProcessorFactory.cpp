/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_OperationProcessorFactory.h"
#include "ReadOperationProcessor.h"
#include "QueuedWriteProcessor.h"
#include "NoQueueWriteProcessor.h"

#include <QDebug>

using CommandExecution::CommandType;
using CommandExecution::CommandDescriptor;
using CommandExecution::CommandRequest;
using CommandExecution::ApprovalRequirement;

void TestOperationProcessorFactory::initTestCase()
{
    qDebug() << "\n=== OperationProcessorFactory Test Initialization ===";
}

void TestOperationProcessorFactory::cleanupTestCase()
{
    qDebug() << "\n=== OperationProcessorFactory Test Cleanup ===";
}

// === Type determination tests ===

void TestOperationProcessorFactory::testDetermineTypeRead()
{
    qDebug() << "\n=== Testing determineType for Read command ===";
    
    CommandDescriptor descriptor(
        "DapGetWalletInfo",
        CommandType::Read,
        "wallet"
    );
    
    OperationType type = OperationProcessorFactory::determineType(&descriptor);
    
    QCOMPARE(type, OperationType::Read);
}

void TestOperationProcessorFactory::testDetermineTypeWriteQueued()
{
    qDebug() << "\n=== Testing determineType for WriteQueued command ===";
    
    // Write command with queue (default for Write)
    CommandDescriptor descriptor(
        "DapTxCreate",
        CommandType::Write,
        "transaction",
        ApprovalRequirement::Optional,
        "Create transaction",
        {},   // aliases
        true  // useQueue = true (default)
    );
    
    OperationType type = OperationProcessorFactory::determineType(&descriptor);
    
    QCOMPARE(type, OperationType::WriteQueued);
}

void TestOperationProcessorFactory::testDetermineTypeWriteNoQueue()
{
    qDebug() << "\n=== Testing determineType for WriteNoQueue command ===";
    
    // Write command without queue (e.g., certificate operations)
    CommandDescriptor descriptor(
        "CreateCertificateCommand",
        CommandType::Write,
        "certificate",
        ApprovalRequirement::Optional,
        "Create certificate",
        {},    // aliases
        false  // useQueue = false
    );
    
    OperationType type = OperationProcessorFactory::determineType(&descriptor);
    
    QCOMPARE(type, OperationType::WriteNoQueue);
}

// === Processor creation tests ===

void TestOperationProcessorFactory::testCreateReadProcessor()
{
    qDebug() << "\n=== Testing create for Read command ===";
    
    CommandDescriptor descriptor(
        "DapGetWalletInfo",
        CommandType::Read,
        "wallet"
    );
    
    auto request = createTestRequest("DapGetWalletInfo");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should not be null");
    QCOMPARE(processor->operationType(), OperationType::Read);
    
    // Verify it's actually a ReadOperationProcessor
    auto* readProcessor = dynamic_cast<ReadOperationProcessor*>(processor.get());
    QVERIFY2(readProcessor != nullptr, "Should be ReadOperationProcessor");
}

void TestOperationProcessorFactory::testCreateQueuedWriteProcessor()
{
    qDebug() << "\n=== Testing create for WriteQueued command ===";
    
    CommandDescriptor descriptor(
        "DapTxCreate",
        CommandType::Write,
        "transaction",
        ApprovalRequirement::Optional,
        "Create transaction",
        {},
        true  // useQueue
    );
    
    auto request = createTestRequest("DapTxCreate");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should not be null");
    QCOMPARE(processor->operationType(), OperationType::WriteQueued);
    
    // Verify it's actually a QueuedWriteProcessor
    auto* queuedProcessor = dynamic_cast<QueuedWriteProcessor*>(processor.get());
    QVERIFY2(queuedProcessor != nullptr, "Should be QueuedWriteProcessor");
}

void TestOperationProcessorFactory::testCreateNoQueueWriteProcessor()
{
    qDebug() << "\n=== Testing create for WriteNoQueue command ===";
    
    CommandDescriptor descriptor(
        "CreateCertificateCommand",
        CommandType::Write,
        "certificate",
        ApprovalRequirement::Optional,
        "Create certificate",
        {},
        false  // useQueue = false
    );
    
    auto request = createTestRequest("CreateCertificateCommand");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QVERIFY2(processor != nullptr, "Processor should not be null");
    QCOMPARE(processor->operationType(), OperationType::WriteNoQueue);
    
    // Verify it's actually a NoQueueWriteProcessor
    auto* noQueueProcessor = dynamic_cast<NoQueueWriteProcessor*>(processor.get());
    QVERIFY2(noQueueProcessor != nullptr, "Should be NoQueueWriteProcessor");
}

// === Processor properties tests ===

void TestOperationProcessorFactory::testReadProcessorProperties()
{
    qDebug() << "\n=== Testing ReadOperationProcessor properties ===";
    
    CommandDescriptor descriptor(
        "DapGetWalletInfo",
        CommandType::Read,
        "wallet",
        ApprovalRequirement::None,
        "Get wallet info"
    );
    
    auto request = createTestRequest("DapGetWalletInfo");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QCOMPARE(processor->commandName(), QString("DapGetWalletInfo"));
    QCOMPARE(processor->operationType(), OperationType::Read);
    QVERIFY2(processor->isReady(), "Read processor should be ready immediately");
    QVERIFY2(processor->session() != nullptr, "Session should be set");
    
    // Read processor doesn't need enrichment - effectiveParams == userParams
    QCOMPARE(processor->effectiveParams(), processor->userParams());
}

void TestOperationProcessorFactory::testQueuedWriteProcessorProperties()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor properties ===";
    
    CommandDescriptor descriptor(
        "DapTxCreate",
        CommandType::Write,
        "transaction",
        ApprovalRequirement::Optional,
        "Transfer tokens"
    );
    
    auto request = createTestRequest("DapTxCreate");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QCOMPARE(processor->commandName(), QString("DapTxCreate"));
    QCOMPARE(processor->operationType(), OperationType::WriteQueued);
    QVERIFY2(!processor->isReady(), "QueuedWrite processor needs prepare() first");
    QVERIFY2(processor->session() != nullptr, "Session should be set");
    
    // Check operation context has basic data
    const auto& ctx = processor->operationContext();
    QCOMPARE(ctx.commandName, QString("DapTxCreate"));
    QVERIFY2(!ctx.sessionId.isEmpty(), "Session ID should be set");
}

void TestOperationProcessorFactory::testNoQueueWriteProcessorProperties()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor properties ===";
    
    CommandDescriptor descriptor(
        "CreateCertificateCommand",
        CommandType::Write,
        "certificate",
        ApprovalRequirement::Optional,
        "Create certificate",
        {},
        false
    );
    
    auto request = createTestRequest("CreateCertificateCommand");
    auto nodeConfig = createTestNodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, &descriptor, nodeConfig);
    
    QCOMPARE(processor->commandName(), QString("CreateCertificateCommand"));
    QCOMPARE(processor->operationType(), OperationType::WriteNoQueue);
    QVERIFY2(processor->isReady(), "NoQueue processor should be ready immediately");
    QVERIFY2(processor->session() != nullptr, "Session should be set");
    
    // NoQueue processor doesn't need enrichment - effectiveParams == userParams
    QCOMPARE(processor->effectiveParams(), processor->userParams());
}

// === Helper methods ===

CommandExecution::CommandRequest TestOperationProcessorFactory::createTestRequest(const QString& commandName)
{
    auto request = CommandRequest::forUI(
        commandName,
        {{"testParam", "testValue"}},
        [](const QVariant&) {},  // onSuccess
        [](int, const QString&) {}  // onError
    );
    return request;
}

NodeConfig TestOperationProcessorFactory::createTestNodeConfig()
{
    return NodeConfig::local();
}

QTEST_MAIN(TestOperationProcessorFactory)
