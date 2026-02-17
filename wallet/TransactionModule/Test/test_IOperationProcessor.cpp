/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_IOperationProcessor.h"
#include "ReadOperationProcessor.h"
#include "QueuedWriteProcessor.h"
#include "NoQueueWriteProcessor.h"
#include "OperationProcessorFactory.h"

#include <QDebug>
#include <QSignalSpy>

using CommandExecution::CommandRequest;
using CommandExecution::CommandDescriptor;
using CommandExecution::CommandType;
using CommandExecution::ApprovalRequirement;

void TestIOperationProcessor::initTestCase()
{
    qDebug() << "\n=== IOperationProcessor Test Initialization ===";
}

void TestIOperationProcessor::cleanupTestCase()
{
    qDebug() << "\n=== IOperationProcessor Test Cleanup ===";
}

// === Interface contract tests ===

void TestIOperationProcessor::testOperationTypeEnum()
{
    qDebug() << "\n=== Testing OperationType enum values ===";
    
    // Verify enum values exist and are distinct
    QVERIFY(OperationType::Read != OperationType::WriteQueued);
    QVERIFY(OperationType::Read != OperationType::WriteNoQueue);
    QVERIFY(OperationType::WriteQueued != OperationType::WriteNoQueue);
    
    // Verify static_cast for logging works
    QCOMPARE(static_cast<int>(OperationType::Read), 0);
    QCOMPARE(static_cast<int>(OperationType::WriteQueued), 1);
    QCOMPARE(static_cast<int>(OperationType::WriteNoQueue), 2);
}

void TestIOperationProcessor::testExecutionResultOk()
{
    qDebug() << "\n=== Testing ExecutionResult::ok ===";
    
    QVariant data = QVariantMap{{"result", "success"}};
    ExecutionResult result = ExecutionResult::ok(data);
    
    QVERIFY2(result.success, "Success should be true");
    QCOMPARE(result.errorCode, 0);
    QVERIFY2(result.errorMessage.isEmpty(), "Error message should be empty");
    QCOMPARE(result.data.toMap()["result"].toString(), QString("success"));
}

void TestIOperationProcessor::testExecutionResultError()
{
    qDebug() << "\n=== Testing ExecutionResult::error ===";
    
    ExecutionResult result = ExecutionResult::error(-32001, "User rejected");
    
    QVERIFY2(!result.success, "Success should be false");
    QCOMPARE(result.errorCode, -32001);
    QCOMPARE(result.errorMessage, QString("User rejected"));
    QVERIFY2(!result.data.isValid(), "Data should be invalid for error");
}

// === ReadOperationProcessor tests ===

void TestIOperationProcessor::testReadProcessorCommandName()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::commandName ===";
    
    auto processor = createReadProcessor();
    QCOMPARE(processor->commandName(), QString("TestReadCommand"));
}

void TestIOperationProcessor::testReadProcessorOperationType()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::operationType ===";
    
    auto processor = createReadProcessor();
    QCOMPARE(processor->operationType(), OperationType::Read);
}

void TestIOperationProcessor::testReadProcessorPrepareAlwaysSucceeds()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::prepare always succeeds ===";
    
    auto processor = createReadProcessor();
    
    // Read processor doesn't need DataManager - prepare is always successful
    bool result = processor->prepare(nullptr);
    QVERIFY2(result, "Read processor prepare() should always return true");
}

void TestIOperationProcessor::testReadProcessorIsReadyAlways()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::isReady always true ===";
    
    auto processor = createReadProcessor();
    
    // Read processor is always ready (no enrichment needed)
    QVERIFY2(processor->isReady(), "Read processor should always be ready");
}

void TestIOperationProcessor::testReadProcessorEffectiveParamsEqualsUserParams()
{
    qDebug() << "\n=== Testing ReadOperationProcessor effectiveParams == userParams ===";
    
    auto processor = createReadProcessor();
    
    // No enrichment for Read - params should be identical
    QCOMPARE(processor->effectiveParams(), processor->userParams());
}

void TestIOperationProcessor::testReadProcessorCancel()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::cancel ===";
    
    auto processor = createReadProcessor();
    QSignalSpy spy(processor->asQObject(), SIGNAL(finished()));
    
    processor->cancel("Test cancel");
    
    QCOMPARE(spy.count(), 1);
    QCOMPARE(processor->lastError(), QString("Test cancel"));
}

void TestIOperationProcessor::testReadProcessorAsQObject()
{
    qDebug() << "\n=== Testing ReadOperationProcessor::asQObject ===";
    
    auto processor = createReadProcessor();
    
    QObject* obj = processor->asQObject();
    QVERIFY2(obj != nullptr, "asQObject() should return valid pointer");
}

// === NoQueueWriteProcessor tests ===

void TestIOperationProcessor::testNoQueueProcessorCommandName()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::commandName ===";
    
    auto processor = createNoQueueProcessor();
    QCOMPARE(processor->commandName(), QString("TestNoQueueCommand"));
}

void TestIOperationProcessor::testNoQueueProcessorOperationType()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::operationType ===";
    
    auto processor = createNoQueueProcessor();
    QCOMPARE(processor->operationType(), OperationType::WriteNoQueue);
}

void TestIOperationProcessor::testNoQueueProcessorPrepareAlwaysSucceeds()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::prepare always succeeds ===";
    
    auto processor = createNoQueueProcessor();
    
    // NoQueue processor doesn't need enrichment - prepare is always successful
    bool result = processor->prepare(nullptr);
    QVERIFY2(result, "NoQueue processor prepare() should always return true");
}

void TestIOperationProcessor::testNoQueueProcessorIsReadyAlways()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::isReady always true ===";
    
    auto processor = createNoQueueProcessor();
    
    // NoQueue processor is always ready (no enrichment needed)
    QVERIFY2(processor->isReady(), "NoQueue processor should always be ready");
}

void TestIOperationProcessor::testNoQueueProcessorEffectiveParamsEqualsUserParams()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor effectiveParams == userParams ===";
    
    auto processor = createNoQueueProcessor();
    
    // No enrichment for NoQueue - params should be identical
    QCOMPARE(processor->effectiveParams(), processor->userParams());
}

void TestIOperationProcessor::testNoQueueProcessorCancel()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::cancel ===";
    
    auto processor = createNoQueueProcessor();
    QSignalSpy spy(processor->asQObject(), SIGNAL(finished()));
    
    processor->cancel("Test cancel");
    
    QCOMPARE(spy.count(), 1);
    QCOMPARE(processor->lastError(), QString("Test cancel"));
}

void TestIOperationProcessor::testNoQueueProcessorAsQObject()
{
    qDebug() << "\n=== Testing NoQueueWriteProcessor::asQObject ===";
    
    auto processor = createNoQueueProcessor();
    
    QObject* obj = processor->asQObject();
    QVERIFY2(obj != nullptr, "asQObject() should return valid pointer");
}

// === QueuedWriteProcessor tests ===

void TestIOperationProcessor::testQueuedProcessorCommandName()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor::commandName ===";
    
    auto processor = createQueuedProcessor();
    QCOMPARE(processor->commandName(), QString("TestQueuedCommand"));
}

void TestIOperationProcessor::testQueuedProcessorOperationType()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor::operationType ===";
    
    auto processor = createQueuedProcessor();
    QCOMPARE(processor->operationType(), OperationType::WriteQueued);
}

void TestIOperationProcessor::testQueuedProcessorIsReadyAfterPrepare()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor::isReady after prepare ===";
    
    auto processor = createQueuedProcessor();
    
    // Before prepare - not ready
    QVERIFY2(!processor->isReady(), "Queued processor should not be ready before prepare");
    
    // Note: prepare() will fail without proper DataManager setup
    // This test just verifies the initial state
}

void TestIOperationProcessor::testQueuedProcessorCancel()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor::cancel ===";
    
    auto processor = createQueuedProcessor();
    QSignalSpy spy(processor->asQObject(), SIGNAL(finished()));
    
    processor->cancel("Test cancel");
    
    QCOMPARE(spy.count(), 1);
    QCOMPARE(processor->lastError(), QString("Test cancel"));
}

void TestIOperationProcessor::testQueuedProcessorAsQObject()
{
    qDebug() << "\n=== Testing QueuedWriteProcessor::asQObject ===";
    
    auto processor = createQueuedProcessor();
    
    QObject* obj = processor->asQObject();
    QVERIFY2(obj != nullptr, "asQObject() should return valid pointer");
}

// === Common behavior tests ===

void TestIOperationProcessor::testAllProcessorsHaveFinishedSignal()
{
    qDebug() << "\n=== Testing all processors have finished() signal ===";
    
    auto readProcessor = createReadProcessor();
    auto noQueueProcessor = createNoQueueProcessor();
    auto queuedProcessor = createQueuedProcessor();
    
    // All processors should have finished() signal via asQObject()
    const QMetaObject* readMeta = readProcessor->asQObject()->metaObject();
    const QMetaObject* noQueueMeta = noQueueProcessor->asQObject()->metaObject();
    const QMetaObject* queuedMeta = queuedProcessor->asQObject()->metaObject();
    
    QVERIFY2(readMeta->indexOfSignal("finished()") != -1, 
             "ReadOperationProcessor should have finished() signal");
    QVERIFY2(noQueueMeta->indexOfSignal("finished()") != -1,
             "NoQueueWriteProcessor should have finished() signal");
    QVERIFY2(queuedMeta->indexOfSignal("finished()") != -1,
             "QueuedWriteProcessor should have finished() signal");
}

// === Helper methods ===

std::unique_ptr<IOperationProcessor> TestIOperationProcessor::createReadProcessor()
{
    static CommandDescriptor descriptor(
        "TestReadCommand",
        CommandType::Read,
        "test"
    );
    
    auto request = createTestRequest("TestReadCommand");
    auto nodeConfig = createTestNodeConfig();
    
    return OperationProcessorFactory::create(request, &descriptor, nodeConfig);
}

std::unique_ptr<IOperationProcessor> TestIOperationProcessor::createNoQueueProcessor()
{
    static CommandDescriptor descriptor(
        "TestNoQueueCommand",
        CommandType::Write,
        "test",
        ApprovalRequirement::Optional,
        "",
        {},
        false  // useQueue = false
    );
    
    auto request = createTestRequest("TestNoQueueCommand");
    auto nodeConfig = createTestNodeConfig();
    
    return OperationProcessorFactory::create(request, &descriptor, nodeConfig);
}

std::unique_ptr<IOperationProcessor> TestIOperationProcessor::createQueuedProcessor()
{
    static CommandDescriptor descriptor(
        "TestQueuedCommand",
        CommandType::Write,
        "test",
        ApprovalRequirement::Optional,
        "",
        {},
        true  // useQueue = true
    );
    
    auto request = createTestRequest("TestQueuedCommand");
    auto nodeConfig = createTestNodeConfig();
    
    return OperationProcessorFactory::create(request, &descriptor, nodeConfig);
}

CommandExecution::CommandRequest TestIOperationProcessor::createTestRequest(const QString& commandName)
{
    return CommandRequest::forUI(
        commandName,
        {{"param1", "value1"}},
        [](const QVariant&) {},
        [](int, const QString&) {}
    );
}

NodeConfig TestIOperationProcessor::createTestNodeConfig()
{
    return NodeConfig::local();
}

QTEST_MAIN(TestIOperationProcessor)
