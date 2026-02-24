/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "test_DapTxCreateFormatter.h"
#include "Helpers/CommandKeys.h"
#include "DapRequestBoundary.h"
#include "DapCoin.h"
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>

void TestDapTxCreateFormatter::initTestCase()
{
    qDebug() << "\n=== DapTxCreateFormatter Test Initialization ===";
}

void TestDapTxCreateFormatter::cleanupTestCase()
{
    qDebug() << "\n=== DapTxCreateFormatter Test Cleanup ===";
}

void TestDapTxCreateFormatter::init()
{
    m_formatter = new DapTxCreateFormatter(nullptr);
}

void TestDapTxCreateFormatter::cleanup()
{
    delete m_formatter;
    m_formatter = nullptr;
}

// === Basic functionality tests ===

void TestDapTxCreateFormatter::testCommandName()
{
    qDebug() << "\n=== Testing Command Name ===";
    
    QCOMPARE(m_formatter->commandName(), QString("DapTxCreate"));
}

void TestDapTxCreateFormatter::testBasicTransferFormat()
{
    qDebug() << "\n=== Testing Basic Transfer Format ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(!result.isEmpty(), "Result should not be empty");
    
    QString head = result.value("head").toString();
    qDebug() << "Head:" << head;
    
    QVariantList body = result.value("body").toList();
    qDebug() << "Body items count:" << body.size();
}

void TestDapTxCreateFormatter::testResultStructure()
{
    qDebug() << "\n=== Testing Result Structure ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Must have 'head' key");
    QVERIFY2(result.contains("body"), "Must have 'body' key");
    
    QVERIFY2(result.value("head").canConvert<QString>(), "Head must be string");
    QVERIFY2(result.value("body").canConvert<QVariantList>(), "Body must be list");
}

// === Title variation tests ===

void TestDapTxCreateFormatter::testTitleForNormalTransfer()
{
    qDebug() << "\n=== Testing Title For Normal Transfer ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QString head = result.value("head").toString();
    
    QVERIFY2(head.contains("Transfer") || head.contains("tokens") || head.contains("wallet"),
             "Normal transfer should mention transfer/tokens/wallet");
}

void TestDapTxCreateFormatter::testTitleForBurningTokens()
{
    qDebug() << "\n=== Testing Title For Burning Tokens ===";
    
    OperationContext ctx = createBurnContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QString head = result.value("head").toString();
    qDebug() << "Burn head:" << head;
    
    QVERIFY2(head.contains("Burn") || head.contains("burn"),
             QString("Burning should mention burn, got: %1").arg(head).toLocal8Bit());
}

void TestDapTxCreateFormatter::testTitleForBridgeTransaction()
{
    qDebug() << "\n=== Testing Title For Bridge Transaction ===";
    
    OperationContext ctx = createBridgeContext();
    QVariantMap result = m_formatter->format(ctx);
    
    QString head = result.value("head").toString();
    qDebug() << "Bridge head:" << head;
    
    QVERIFY2(head.contains("Bridge") || head.contains("bridge") || head.contains("custom"),
             QString("Bridge tx should mention bridge/custom, got: %1").arg(head).toLocal8Bit());
}

// === Field formatting tests ===

void TestDapTxCreateFormatter::testWalletNameIncluded()
{
    qDebug() << "\n=== Testing Wallet Name Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Wallet name"), "Should include wallet name field");
    
    QString value = getBodyItemValue(body, "Wallet name");
    QCOMPARE(value, QString("TestWallet"));
}

void TestDapTxCreateFormatter::testWalletAddressIncluded()
{
    qDebug() << "\n=== Testing Wallet Address Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Wallet addr"), "Should include wallet address field");
}

void TestDapTxCreateFormatter::testNetworkIncluded()
{
    qDebug() << "\n=== Testing Network Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Find the network field specifically (not "Network fee")
    bool found = false;
    QString value;
    for (const auto& item : body) {
        QString name = item.toMap().value("name").toString();
        if (name == "Network:" || name == tr("Network:")) {
            found = true;
            QVariant info = item.toMap().value("info");
            value = info.toString();
            break;
        }
    }
    
    QVERIFY2(found, "Should include network field");
    QCOMPARE(value, QString("Backbone"));
}

void TestDapTxCreateFormatter::testDestinationAddressIncluded()
{
    qDebug() << "\n=== Testing Destination Address Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Send") || bodyContainsLabel(body, "to") || bodyContainsLabel(body, "Destination"),
             "Should include destination address field");
}

void TestDapTxCreateFormatter::testAmountIncluded()
{
    qDebug() << "\n=== Testing Amount Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Amount"), "Should include amount field");
}

void TestDapTxCreateFormatter::testTokenIncludedWithAmount()
{
    qDebug() << "\n=== Testing Token Included With Amount ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString additional = getBodyItemAdditional(body, "Amount");
    QCOMPARE(additional, QString("CELL"));
}

// === Fee handling tests ===

void TestDapTxCreateFormatter::testValidatorFeeIncluded()
{
    qDebug() << "\n=== Testing Validator Fee Included ===";
    
    OperationContext ctx = createTransferContext();
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Validator") || bodyContainsLabel(body, "fee"),
             "Should include validator fee field");
}

void TestDapTxCreateFormatter::testNetworkFeeIncluded()
{
    qDebug() << "\n=== Testing Network Fee Included ===";
    
    OperationContext ctx = createTransferContext();
    ctx.feeNet = "1000000000";  // 1 CELL
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QVERIFY2(bodyContainsLabel(body, "Network") && bodyContainsLabel(body, "fee"),
             "Should include network fee field");
}

void TestDapTxCreateFormatter::testFeeUsesNativeTicker()
{
    qDebug() << "\n=== Testing Fee Uses Native Ticker ===";
    
    OperationContext ctx = createTransferContext();
    ctx.nativeTicker = "CELL";
    ctx.feeNet = "1000000000";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString feeAdditional = getBodyItemAdditional(body, "fee");
    QVERIFY2(feeAdditional.contains("CELL") || feeAdditional.isEmpty() == false,
             "Fee should use native ticker");
}

void TestDapTxCreateFormatter::testZeroNetworkFeeNotShown()
{
    qDebug() << "\n=== Testing Zero Network Fee Not Shown ===";
    
    OperationContext ctx = createTransferContext();
    ctx.feeNet = "0";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Count fee entries - validator should be there, network fee should not
    int feeCount = 0;
    for (const auto& item : body) {
        QString name = item.toMap().value("name").toString();
        if (name.toLower().contains("network") && name.toLower().contains("fee")) {
            feeCount++;
        }
    }
    
    QVERIFY2(feeCount == 0, "Zero network fee should not be shown");
}

void TestDapTxCreateFormatter::testMissingFeeNotShown()
{
    qDebug() << "\n=== Testing Missing Fee Not Shown ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.effectiveParams.erase(Dap::KeysParam::FEE);
    ctx.feeNet = "";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    // Just verify no crash and structure is valid
    QVERIFY2(result.contains("head"), "Should handle missing fees");
}

// === Fallback handling tests ===

void TestDapTxCreateFormatter::testFallbackToAddrFromAddrTo()
{
    qDebug() << "\n=== Testing Fallback To ADDR From ADDR_TO ===";
    
    OperationContext ctx = createMinimalContext();
    ctx.effectiveParams.erase(Dap::KeysParam::ADDR_TO);
    ctx.effectiveParams[Dap::KeysParam::ADDR] = "FallbackAddress123";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString destination = getBodyItemValue(body, "Send to");
    
    QCOMPARE(destination, QString("FallbackAddress123"));
}

void TestDapTxCreateFormatter::testFallbackToAddressesArray()
{
    qDebug() << "\n=== Testing Fallback To ADDRESSES_TO Array ===";
    
    OperationContext ctx = createContextWithArrays();
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString destination = getBodyItemValue(body, "Send to");
    
    QCOMPARE(destination, QString("ArrayAddress1"));
}

void TestDapTxCreateFormatter::testFallbackToAmountList()
{
    qDebug() << "\n=== Testing Fallback To AMOUNT_LIST Array ===";
    
    OperationContext ctx = createContextWithArrays();
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString amount = getBodyItemValue(body, "Amount");
    
    // Check that some amount is present (converted from 1000000000 to coins)
    QVERIFY2(!amount.isEmpty(), "Should extract amount from array");
}

// === Edge case tests ===

void TestDapTxCreateFormatter::testEmptyParams()
{
    qDebug() << "\n=== Testing Empty Params ===";
    
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should have head even with empty params");
    QVERIFY2(result.contains("body"), "Should have body even with empty params");
}

void TestDapTxCreateFormatter::testPartialParams()
{
    qDebug() << "\n=== Testing Partial Params ===";
    
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.effectiveParams[Dap::KeysParam::WALLET_NAME] = "OnlyWallet";
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle partial params");
    
    QVariantList body = result.value("body").toList();
    QVERIFY2(bodyContainsLabel(body, "Wallet"), "Should show available fields");
}

void TestDapTxCreateFormatter::testMissingWalletName()
{
    qDebug() << "\n=== Testing Missing Wallet Name ===";
    
    OperationContext ctx = createTransferContext();
    ctx.effectiveParams.erase(Dap::KeysParam::WALLET_NAME);
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle missing wallet name");
}

void TestDapTxCreateFormatter::testMissingDestination()
{
    qDebug() << "\n=== Testing Missing Destination ===";
    
    OperationContext ctx = createTransferContext();
    ctx.effectiveParams.erase(Dap::KeysParam::ADDR_TO);
    ctx.effectiveParams.erase(Dap::KeysParam::ADDR);
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle missing destination");
}

void TestDapTxCreateFormatter::testMissingAmount()
{
    qDebug() << "\n=== Testing Missing Amount ===";
    
    OperationContext ctx = createTransferContext();
    ctx.effectiveParams.erase(Dap::KeysParam::AMOUNT);
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle missing amount");
}

void TestDapTxCreateFormatter::testSpecialCharactersInAddress()
{
    qDebug() << "\n=== Testing Special Characters In Address ===";
    
    OperationContext ctx = createTransferContext();
    // Real addresses have mixed case and numbers
    ctx.effectiveParams[Dap::KeysParam::ADDR_TO] = 
        "Rj7J7MjNgdr8DX5EDYvNQCXLJqB4XzrZgeqT9Lho7Hz2ppFdcRzmNwjw4gfLT9rYUZVs3Lxx2BUVery9CxEkTHEKa495B1yf89eAFHxp";
    
    QVariantMap result = m_formatter->format(ctx);
    QVariantList body = result.value("body").toList();
    
    QString destination = getBodyItemValue(body, "Send to");
    
    QVERIFY2(destination.startsWith("Rj7J7"), "Should preserve address format");
}

void TestDapTxCreateFormatter::testLargeAmount()
{
    qDebug() << "\n=== Testing Large Amount ===";
    
    OperationContext ctx = createTransferContext();
    // 1 billion CELL in datoshi
    ctx.effectiveParams[Dap::KeysParam::AMOUNT] = "1000000000000000000";
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle large amounts");
}

void TestDapTxCreateFormatter::testSmallAmount()
{
    qDebug() << "\n=== Testing Small Amount ===";
    
    OperationContext ctx = createTransferContext();
    // 0.000000001 CELL in datoshi
    ctx.effectiveParams[Dap::KeysParam::AMOUNT] = "1";
    
    QVariantMap result = m_formatter->format(ctx);
    
    QVERIFY2(result.contains("head"), "Should handle small amounts");
}

// === Helper methods ===

OperationContext TestDapTxCreateFormatter::createTransferContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.queueHash = "transfer_hash";
    ctx.sessionId = "transfer_session";
    ctx.walletAddress = "SenderWalletAddress";
    ctx.nativeTicker = "CELL";
    ctx.feeNet = "1000000000";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "TestWallet";
    params[Dap::KeysParam::WALLET_ADDRESS] = "SenderWalletAddress";
    params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
    params[Dap::KeysParam::ADDR_TO] = "RecipientAddress";
    params[Dap::KeysParam::AMOUNT] = "5000000000";
    params[Dap::KeysParam::TOKEN_NAME] = "CELL";
    params[Dap::KeysParam::FEE] = "500000000";
    
    ctx.effectiveParams = Dap::toParamMap(params);
    
    return ctx;
}

OperationContext TestDapTxCreateFormatter::createBurnContext()
{
    OperationContext ctx = createTransferContext();
    ctx.effectiveParams[Dap::KeysParam::ADDR_TO] = "null";  // Burn address
    return ctx;
}

OperationContext TestDapTxCreateFormatter::createBridgeContext()
{
    OperationContext ctx = createTransferContext();
    
    QJsonArray tsdArray;
    tsdArray.append(QJsonObject{{"type", "bridge_data"}});
    ctx.effectiveParams[Dap::KeysParam::TSD_ARRAY] =
        QJsonDocument(tsdArray).toJson(QJsonDocument::Compact).toStdString();
    
    return ctx;
}

OperationContext TestDapTxCreateFormatter::createContextWithArrays()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    ctx.queueHash = "array_hash";
    ctx.sessionId = "array_session";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "ArrayWallet";
    params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
    params[Dap::KeysParam::TOKEN_NAME] = "CELL";
    
    // No ADDR_TO, use ADDRESSES_TO array
    QJsonArray addressesTo;
    addressesTo.append("ArrayAddress1");
    addressesTo.append("ArrayAddress2");
    params[Dap::KeysParam::ADDRESSES_TO] =
        QString::fromUtf8(QJsonDocument(addressesTo).toJson(QJsonDocument::Compact));
    
    // No AMOUNT, use AMOUNT_LIST
    QJsonArray amountList;
    amountList.append("1000000000");
    amountList.append("2000000000");
    params[Dap::KeysParam::AMOUNT_LIST] =
        QString::fromUtf8(QJsonDocument(amountList).toJson(QJsonDocument::Compact));
    
    ctx.effectiveParams = Dap::toParamMap(params);
    
    return ctx;
}

OperationContext TestDapTxCreateFormatter::createMinimalContext()
{
    OperationContext ctx;
    ctx.commandName = "DapTxCreate";
    
    QVariantMap params;
    params[Dap::KeysParam::WALLET_NAME] = "MinimalWallet";
    params[Dap::KeysParam::ADDR_TO] = "MinimalDestination";
    
    ctx.effectiveParams = Dap::toParamMap(params);
    
    return ctx;
}

bool TestDapTxCreateFormatter::bodyContainsLabel(const QVariantList& body, const QString& label)
{
    for (const auto& item : body) {
        QString name = item.toMap().value("name").toString();
        if (name.contains(label, Qt::CaseInsensitive)) {
            return true;
        }
    }
    return false;
}

QString TestDapTxCreateFormatter::getBodyItemValue(const QVariantList& body, const QString& label)
{
    for (const auto& item : body) {
        QVariantMap itemMap = item.toMap();
        QString name = itemMap.value("name").toString();
        if (name.contains(label, Qt::CaseInsensitive)) {
            // Value is in "info" field - can be string or array
            QVariant info = itemMap.value("info");
            // Check if it's actually a list (not just convertible from string)
            if (info.metaType().id() == QMetaType::QVariantList ||
                info.metaType().id() == QMetaType::QStringList) {
                QVariantList infoList = info.toList();
                if (!infoList.isEmpty()) {
                    return infoList.first().toString();
                }
            }
            // Most common case - info is a simple string
            return info.toString();
        }
    }
    return QString();
}

QString TestDapTxCreateFormatter::getBodyItemAdditional(const QVariantList& body, const QString& label)
{
    for (const auto& item : body) {
        QVariantMap itemMap = item.toMap();
        QString name = itemMap.value("name").toString();
        if (name.contains(label, Qt::CaseInsensitive)) {
            // Field is called "additionalInfo" in IUIFormatter::makeBodyItem
            return itemMap.value("additionalInfo").toString();
        }
    }
    return QString();
}

QTEST_MAIN(TestDapTxCreateFormatter)

