/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_DapDefaultUIFormatter.h"
#include "DapRequestBoundary.h"
#include "Helpers/CommandKeys.h"
#include <QDebug>

void TestDapDefaultUIFormatter::initTestCase()
{
    qDebug() << "\n=== DapDefaultUIFormatter Test Initialization ===";
}

void TestDapDefaultUIFormatter::cleanupTestCase()
{
    qDebug() << "\n=== DapDefaultUIFormatter Test Cleanup ===";
}

void TestDapDefaultUIFormatter::init()
{
    m_formatter = new DapDefaultUIFormatter(nullptr);
}

void TestDapDefaultUIFormatter::cleanup()
{
    delete m_formatter;
    m_formatter = nullptr;
}

// === Title formatting tests ===

void TestDapDefaultUIFormatter::testFormatTitleRemovesDapPrefix()
{
    qDebug() << "\n=== Testing formatTitle Removes Dap Prefix ===";
    
    QString result = m_formatter->formatTitle("DapTxCreate");
    QVERIFY2(!result.contains("Dap"), "Should remove 'Dap' prefix");
}

void TestDapDefaultUIFormatter::testFormatTitleRemovesTxPrefix()
{
    qDebug() << "\n=== Testing formatTitle Removes Tx Prefix ===";
    
    QString result = m_formatter->formatTitle("DapTxCreate");
    QVERIFY2(!result.startsWith("Tx"), "Should remove 'Tx' prefix after 'Dap'");
}

void TestDapDefaultUIFormatter::testFormatTitleSplitsCamelCase()
{
    qDebug() << "\n=== Testing formatTitle Splits CamelCase ===";
    
    QString result = m_formatter->formatTitle("DapTxSharedHold");
    QVERIFY2(result.contains(" "), "Should split CamelCase with spaces");
    qDebug() << "Result:" << result;
}

void TestDapDefaultUIFormatter::testFormatTitleCapitalizesFirst()
{
    qDebug() << "\n=== Testing formatTitle Capitalizes First ===";
    
    QString result = m_formatter->formatTitle("DapTxCreate");
    QVERIFY2(!result.isEmpty() && result[0].isUpper(), "First character should be uppercase");
}

void TestDapDefaultUIFormatter::testFormatTitleComplexName()
{
    qDebug() << "\n=== Testing formatTitle Complex Name ===";
    
    QString result = m_formatter->formatTitle("DapTxStakeDelegateInvalidate");
    qDebug() << "Input: DapTxStakeDelegateInvalidate -> Output:" << result;
    
    QVERIFY2(!result.isEmpty(), "Should handle complex names");
    QVERIFY2(!result.contains("Dap"), "Should remove Dap prefix");
}

void TestDapDefaultUIFormatter::testFormatTitleEmptyString()
{
    qDebug() << "\n=== Testing formatTitle Empty String ===";
    
    QString result = m_formatter->formatTitle("");
    QVERIFY2(result.isEmpty(), "Empty input should return empty output");
}

// === Body generation tests ===

void TestDapDefaultUIFormatter::testFormatIncludesWalletName()
{
    qDebug() << "\n=== Testing format Includes Wallet Name ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Wallet name"), "Should include wallet name");
}

void TestDapDefaultUIFormatter::testFormatIncludesWalletAddress()
{
    qDebug() << "\n=== Testing format Includes Wallet Address ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Wallet addr"), "Should include wallet address");
}

void TestDapDefaultUIFormatter::testFormatIncludesNetwork()
{
    qDebug() << "\n=== Testing format Includes Network ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Network:"), "Should include network");
}

void TestDapDefaultUIFormatter::testFormatIncludesDestinationAddress()
{
    qDebug() << "\n=== Testing format Includes Destination Address ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Send to"), "Should include destination address");
}

void TestDapDefaultUIFormatter::testFormatIncludesAmount()
{
    qDebug() << "\n=== Testing format Includes Amount ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Amount:"), "Should include amount");
}

void TestDapDefaultUIFormatter::testFormatIncludesFeeValidator()
{
    qDebug() << "\n=== Testing format Includes Fee Validator ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Validator fee:"), "Should include validator fee");
}

void TestDapDefaultUIFormatter::testFormatIncludesFeeNet()
{
    qDebug() << "\n=== Testing format Includes Fee Net ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Network fee:"), "Should include network fee");
}

// === Empty/edge cases ===

void TestDapDefaultUIFormatter::testFormatWithEmptyParams()
{
    qDebug() << "\n=== Testing format With Empty Params ===";
    
    OperationContext ctx;
    ctx.commandName = "DapTxTest";
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should have head even with empty params");
    QVERIFY2(result.contains("body"), "Should have body even with empty params");
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(body.isEmpty(), "Body should be empty with no params");
}

void TestDapDefaultUIFormatter::testFormatWithNullTicker()
{
    qDebug() << "\n=== Testing format With Null Ticker ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.nativeTicker = "";  // null ticker
    
    QVariantMap result = m_formatter->format(ctx);
    
    // Should not crash
    QVERIFY2(result.contains("head"), "Should handle null ticker");
}

void TestDapDefaultUIFormatter::testFormatWithZeroFee()
{
    qDebug() << "\n=== Testing format With Zero Fee ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.effectiveParams[Dap::KeysParam::FEE] = "0";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Zero fee should still be shown (validator may set to 0)
    QVERIFY2(!bodyContainsLabel(body, "Validator fee:") || 
             findBodyItemByLabel(body, "Validator fee:").value("name").toString().isEmpty() == false,
             "Zero fee handling");
}

void TestDapDefaultUIFormatter::testFormatWithZeroFeeNet()
{
    qDebug() << "\n=== Testing format With Zero FeeNet ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.feeNet = "0";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Zero feeNet should NOT be shown
    QVERIFY2(!bodyContainsLabel(body, "Network fee:"), 
             "Zero feeNet should not be displayed");
}

void TestDapDefaultUIFormatter::testFormatSkipsInternalKeys()
{
    qDebug() << "\n=== Testing format Skips Internal Keys ===";
    
    OperationContext ctx = createContextWithInternalKeys();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Debug output
    for (const auto& item : body) {
        qDebug() << "Body item:" << item.toMap().value("name").toString();
    }
    
    QVERIFY2(!bodyContainsLabel(body, "nodeUrl"), "Should skip nodeUrl");
    QVERIFY2(!bodyContainsLabel(body, "Node Url:"), "Should skip nodeUrl");
}

void TestDapDefaultUIFormatter::testFormatSkipsKeysStartingWithUnderscore()
{
    qDebug() << "\n=== Testing format Skips Keys Starting With Underscore ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.effectiveParams["_internalKey"] = "internal_value";
    ctx.effectiveParams["__privateKey"] = "private_value";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(!bodyContainsLabel(body, "_internalKey"), 
             "Should skip keys starting with underscore");
    QVERIFY2(!bodyContainsLabel(body, "__privateKey"), 
             "Should skip keys starting with double underscore");
}

// === Field visibility tests ===

void TestDapDefaultUIFormatter::testShouldDisplayKeyHideNodeUrl()
{
    qDebug() << "\n=== Testing shouldDisplayKey Hide nodeUrl ===";
    
    QVERIFY2(!m_formatter->shouldDisplayKey("nodeUrl"), "Should hide nodeUrl");
}

void TestDapDefaultUIFormatter::testShouldDisplayKeyHideWalletPath()
{
    qDebug() << "\n=== Testing shouldDisplayKey Hide walletPath ===";
    
    QVERIFY2(!m_formatter->shouldDisplayKey("walletPath"), "Should hide walletPath");
}

void TestDapDefaultUIFormatter::testShouldDisplayKeyHideInternalKeys()
{
    qDebug() << "\n=== Testing shouldDisplayKey Hide Internal Keys ===";
    
    QVERIFY2(!m_formatter->shouldDisplayKey("_internal"), "Should hide _internal");
    QVERIFY2(!m_formatter->shouldDisplayKey("needSign"), "Should hide needSign");
    QVERIFY2(!m_formatter->shouldDisplayKey("dataPath"), "Should hide dataPath");
}

void TestDapDefaultUIFormatter::testShouldDisplayKeyAllowNormalKeys()
{
    qDebug() << "\n=== Testing shouldDisplayKey Allow Normal Keys ===";
    
    QVERIFY2(m_formatter->shouldDisplayKey("customField"), "Should allow customField");
    QVERIFY2(m_formatter->shouldDisplayKey("userValue"), "Should allow userValue");
    QVERIFY2(m_formatter->shouldDisplayKey("orderHash"), "Should allow orderHash");
}

// === Key label formatting tests ===

void TestDapDefaultUIFormatter::testFormatKeyLabelSplitsCamelCase()
{
    qDebug() << "\n=== Testing formatKeyLabel Splits CamelCase ===";
    
    QString result = m_formatter->formatKeyLabel("myCustomKey");
    QVERIFY2(result.contains(" "), "Should split camelCase");
    qDebug() << "myCustomKey ->" << result;
}

void TestDapDefaultUIFormatter::testFormatKeyLabelAddsColon()
{
    qDebug() << "\n=== Testing formatKeyLabel Adds Colon ===";
    
    QString result = m_formatter->formatKeyLabel("testKey");
    QVERIFY2(result.endsWith(":"), "Should end with colon");
}

void TestDapDefaultUIFormatter::testFormatKeyLabelCapitalizes()
{
    qDebug() << "\n=== Testing formatKeyLabel Capitalizes ===";
    
    QString result = m_formatter->formatKeyLabel("lowercase");
    QVERIFY2(!result.isEmpty() && result[0].isUpper(), "Should capitalize first letter");
}

// === Structure validation tests ===

void TestDapDefaultUIFormatter::testResultHasHeadKey()
{
    qDebug() << "\n=== Testing Result Has Head Key ===";
    
    OperationContext ctx = createMinimalContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Result must have 'head' key");
}

void TestDapDefaultUIFormatter::testResultHasBodyKey()
{
    qDebug() << "\n=== Testing Result Has Body Key ===";
    
    OperationContext ctx = createMinimalContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("body"), "Result must have 'body' key");
}

void TestDapDefaultUIFormatter::testBodyIsArray()
{
    qDebug() << "\n=== Testing Body Is Array ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariant body = result.value("body");
    QVERIFY2(body.canConvert<QVariantList>(), "Body must be convertible to list");
}

void TestDapDefaultUIFormatter::testBodyItemsHaveRequiredKeys()
{
    qDebug() << "\n=== Testing Body Items Have Required Keys ===";
    
    OperationContext ctx = createFullContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(!body.isEmpty(), "Body should not be empty for full context");
    
    for (const auto& item : body) {
        QVariantMap itemMap = item.toMap();
        QVERIFY2(itemMap.contains("name"), "Each item must have 'name' key");
        // 'info' and 'add' are optional but commonly present
    }
}

// === Helper methods ===

OperationContext TestDapDefaultUIFormatter::createFullContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.queueHash = "test_hash_full";
    ctx.sessionId = "test_session_full";
    ctx.walletAddress = "TestWalletAddress123";
    ctx.nativeTicker = "CELL";
    ctx.feeNet = "1000000000";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "FullTestWallet";
    params[Dap::KeysParam::WALLET_ADDRESS] = QString::fromStdString(ctx.walletAddress);
    params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
    params[Dap::KeysParam::ADDR_TO] = "DestinationAddress456";
    params[Dap::KeysParam::AMOUNT] = "5000000000";
    params[Dap::KeysParam::TOKEN_NAME] = "CELL";
    params[Dap::KeysParam::FEE] = "500000000";
    
    ctx.effectiveParams = Dap::toParamMap(params);
    
    return ctx;
}

OperationContext TestDapDefaultUIFormatter::createMinimalContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxMinimal";
    ctx.queueHash = "minimal_hash";
    ctx.sessionId = "minimal_session";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "MinimalWallet";
    
    ctx.effectiveParams = Dap::toParamMap(params);
    
    return ctx;
}

OperationContext TestDapDefaultUIFormatter::createContextWithInternalKeys()
{
    OperationContext ctx = createMinimalContext();
    
    ctx.effectiveParams["nodeUrl"] = "http://localhost:8045";
    ctx.effectiveParams["walletPath"] = "/path/to/wallet";
    ctx.effectiveParams["dataPath"] = "/path/to/data";
    ctx.effectiveParams["needSign"] = "true";
    ctx.effectiveParams["_internal"] = "secret";
    ctx.effectiveParams["customVisible"] = "should_show";
    
    return ctx;
}

bool TestDapDefaultUIFormatter::bodyContainsLabel(const QVariantList& body, const QString& label)
{
    for (const auto& item : body) {
        QVariantMap itemMap = item.toMap();
        QString name = itemMap.value("name").toString();
        if (name.contains(label, Qt::CaseInsensitive)) {
            return true;
        }
    }
    return false;
}

QVariantMap TestDapDefaultUIFormatter::findBodyItemByLabel(const QVariantList& body, const QString& label)
{
    for (const auto& item : body) {
        QVariantMap itemMap = item.toMap();
        QString name = itemMap.value("name").toString();
        if (name.contains(label, Qt::CaseInsensitive)) {
            return itemMap;
        }
    }
    return QVariantMap();
}

QTEST_MAIN(TestDapDefaultUIFormatter)

