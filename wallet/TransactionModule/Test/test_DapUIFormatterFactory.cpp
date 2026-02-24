/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_DapUIFormatterFactory.h"
#include "UIFormatters/DapDefaultUIFormatter.h"
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"
#include <QDebug>

void TestDapUIFormatterFactory::initTestCase()
{
    qDebug() << "\n=== DapUIFormatterFactory Test Initialization ===";
}

void TestDapUIFormatterFactory::cleanupTestCase()
{
    qDebug() << "\n=== DapUIFormatterFactory Test Cleanup ===";
}

// === Singleton tests ===

void TestDapUIFormatterFactory::testSingletonInstance()
{
    qDebug() << "\n=== Testing Singleton Instance ===";
    
    auto factory = DapUIFormatterFactory::instance();
    QVERIFY2(factory != nullptr, "Factory instance should not be null");
}

void TestDapUIFormatterFactory::testSingletonReturnsSameInstance()
{
    qDebug() << "\n=== Testing Singleton Returns Same Instance ===";
    
    auto factory1 = DapUIFormatterFactory::instance();
    auto factory2 = DapUIFormatterFactory::instance();
    
    QVERIFY2(factory1 == factory2, "Multiple calls should return same instance");
}

// === Registration tests ===

void TestDapUIFormatterFactory::testHasFormatterReturnsTrue()
{
    qDebug() << "\n=== Testing hasFormatter Returns True ===";
    
    auto factory = DapUIFormatterFactory::instance();
    
    // DapTxCreate should be registered via REGISTER_FORMATTER macro
    QVERIFY2(factory->hasFormatter("DapTxCreate"), 
             "DapTxCreate formatter should be registered");
}

void TestDapUIFormatterFactory::testHasFormatterReturnsFalse()
{
    qDebug() << "\n=== Testing hasFormatter Returns False ===";
    
    auto factory = DapUIFormatterFactory::instance();
    
    QVERIFY2(!factory->hasFormatter("NonExistentCommand"), 
             "Non-existent command should return false");
    QVERIFY2(!factory->hasFormatter(""), 
             "Empty command name should return false");
}

void TestDapUIFormatterFactory::testRegisteredCommandsList()
{
    qDebug() << "\n=== Testing Registered Commands List ===";
    
    auto factory = DapUIFormatterFactory::instance();
    QStringList commands = factory->registeredCommands();
    
    qDebug() << "Registered commands:" << commands;
    
    QVERIFY2(!commands.isEmpty(), "Should have registered commands");
    QVERIFY2(commands.contains("DapTxCreate"), "Should contain DapTxCreate");
    QVERIFY2(commands.contains("DapTxCond"), "Should contain DapTxCond");
}

void TestDapUIFormatterFactory::testDuplicateRegistrationIgnored()
{
    qDebug() << "\n=== Testing Duplicate Registration Ignored ===";
    
    auto factory = DapUIFormatterFactory::instance();
    int countBefore = factory->registeredCommands().size();
    
    // Try to register duplicate
    factory->registerFormatter("DapTxCreate", []() -> IUIFormatter* {
        return nullptr;
    });
    
    int countAfter = factory->registeredCommands().size();
    
    QVERIFY2(countBefore == countAfter, 
             "Duplicate registration should not change count");
}

// === Formatter retrieval tests ===

void TestDapUIFormatterFactory::testGetFormatterReturnsSpecific()
{
    qDebug() << "\n=== Testing getFormatter Returns Specific ===";
    
    auto factory = DapUIFormatterFactory::instance();
    IUIFormatter* formatter = factory->getFormatter("DapTxCreate");
    
    QVERIFY2(formatter != nullptr, "Formatter should not be null");
    QCOMPARE(formatter->commandName(), QString("DapTxCreate"));
}

void TestDapUIFormatterFactory::testGetFormatterReturnsCached()
{
    qDebug() << "\n=== Testing getFormatter Returns Cached ===";
    
    auto factory = DapUIFormatterFactory::instance();
    
    IUIFormatter* formatter1 = factory->getFormatter("DapTxCreate");
    IUIFormatter* formatter2 = factory->getFormatter("DapTxCreate");
    
    QVERIFY2(formatter1 == formatter2, 
             "Multiple calls should return same cached instance");
}

void TestDapUIFormatterFactory::testGetFormatterFallsBackToDefault()
{
    qDebug() << "\n=== Testing getFormatter Falls Back to Default ===";
    
    auto factory = DapUIFormatterFactory::instance();
    
    IUIFormatter* formatter = factory->getFormatter("UnknownCommand");
    
    QVERIFY2(formatter != nullptr, "Should return default formatter, not null");
    
    // Default formatter returns "Default" as commandName
    QCOMPARE(formatter->commandName(), QString("Default"));
}

void TestDapUIFormatterFactory::testGetFormatterNeverReturnsNull()
{
    qDebug() << "\n=== Testing getFormatter Never Returns Null ===";
    
    auto factory = DapUIFormatterFactory::instance();
    
    QStringList testNames = {
        "", "Unknown", "DapTxCreate", "RandomGarbage", "!@#$%"
    };
    
    for (const QString& name : testNames) {
        IUIFormatter* formatter = factory->getFormatter(name);
        QVERIFY2(formatter != nullptr, 
                 QString("getFormatter should never return null for: %1").arg(name).toLocal8Bit());
    }
}

// === Format delegation tests ===

void TestDapUIFormatterFactory::testFormatUsesSpecificFormatter()
{
    qDebug() << "\n=== Testing format Uses Specific Formatter ===";
    
    auto factory = DapUIFormatterFactory::instance();
    OperationContext ctx = createTestContext();
    ctx.commandName = "DapTxCreate";
    
    QVariantMap result = factory->format("DapTxCreate", ctx);
    
    QVERIFY2(result.contains("head"), "Result should contain 'head' key");
    QVERIFY2(result.contains("body"), "Result should contain 'body' key");
    
    QString head = result.value("head").toString();
    // DapTxCreateFormatter uses "Transfer of tokens to another wallet"
    QVERIFY2(head.contains("Transfer") || head.contains("tokens"), 
             "Head should be from specific formatter");
}

void TestDapUIFormatterFactory::testFormatUsesDefaultForUnknown()
{
    qDebug() << "\n=== Testing format Uses Default for Unknown ===";
    
    auto factory = DapUIFormatterFactory::instance();
    OperationContext ctx = createTestContext();
    ctx.commandName = "DapUnknownCommand";
    
    QVariantMap result = factory->format("DapUnknownCommand", ctx);
    
    QVERIFY2(result.contains("head"), "Result should contain 'head' key");
    QVERIFY2(result.contains("body"), "Result should contain 'body' key");
    
    // Default formatter formats command name
    QString head = result.value("head").toString();
    QVERIFY2(!head.isEmpty(), "Head should not be empty");
}

void TestDapUIFormatterFactory::testFormatWithEmptyContext()
{
    qDebug() << "\n=== Testing format With Empty Context ===";
    
    auto factory = DapUIFormatterFactory::instance();
    OperationContext ctx = createEmptyContext();
    
    QVariantMap result = factory->format("DapTxCreate", ctx);
    
    QVERIFY2(result.contains("head"), "Result should contain 'head' even with empty context");
    QVERIFY2(result.contains("body"), "Result should contain 'body' even with empty context");
}

void TestDapUIFormatterFactory::testFormatWithMinimalContext()
{
    qDebug() << "\n=== Testing format With Minimal Context ===";
    
    auto factory = DapUIFormatterFactory::instance();
    OperationContext ctx = createMinimalContext();
    
    QVariantMap result = factory->format("DapTxCreate", ctx);
    
    QVERIFY2(result.contains("head"), "Result should contain 'head'");
    QVERIFY2(result.contains("body"), "Result should contain 'body'");
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(!body.isEmpty(), "Body should have items for wallet info");
}

// === Helper methods ===

OperationContext TestDapUIFormatterFactory::createTestContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.queueHash = "test_hash_123";
    ctx.sessionId = "test_session";
    ctx.walletAddress = "Rj7J7MjNgdr8DX5ECX48jn6Qyxp6od9eC2FCQxULfF6LQSYWViVvX8FGjRtUGNSgjQUqR5xze2RUkhML39edDSzKqdAwMoNkAkeub7hk";
    ctx.nativeTicker = "CELL";
    ctx.feeNet = "1000000000";  // 1 CELL in datoshi
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "TestWallet";
    params[Dap::KeysParam::WALLET_ADDRESS] = QString::fromStdString(ctx.walletAddress);
    params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
    params[Dap::KeysParam::ADDR_TO] = "Recipient_Address_Here";
    params[Dap::KeysParam::AMOUNT] = "5000000000";  // 5 CELL
    params[Dap::KeysParam::TOKEN_NAME] = "CELL";
    params[Dap::KeysParam::FEE] = "500000000";  // 0.5 CELL
    
    ctx.effectiveParams = Dap::toParamMap(params);

    return ctx;
}

OperationContext TestDapUIFormatterFactory::createMinimalContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.queueHash = "minimal_hash";
    ctx.sessionId = "minimal_session";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "MinimalWallet";

    ctx.effectiveParams = Dap::toParamMap(params);

    return ctx;
}

OperationContext TestDapUIFormatterFactory::createEmptyContext()
{
    return OperationContext();
}

QTEST_MAIN(TestDapUIFormatterFactory)

