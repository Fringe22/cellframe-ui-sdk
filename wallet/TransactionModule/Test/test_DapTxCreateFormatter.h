/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include "UIFormatters/DapTxCreateFormatter.h"
#include "Helpers/OperationContext.h"

/**
 * @brief Tests for DapTxCreateFormatter
 * 
 * Tests specific formatting logic:
 * - Token transfer formatting
 * - Special cases: burning tokens, bridge transactions
 * - Fee display
 * - Multiple addresses/amounts handling
 */
class TestDapTxCreateFormatter : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // Basic functionality
    void testCommandName();
    void testBasicTransferFormat();
    void testResultStructure();
    
    // Title variations
    void testTitleForNormalTransfer();
    void testTitleForBurningTokens();
    void testTitleForBridgeTransaction();
    
    // Field formatting
    void testWalletNameIncluded();
    void testWalletAddressIncluded();
    void testNetworkIncluded();
    void testDestinationAddressIncluded();
    void testAmountIncluded();
    void testTokenIncludedWithAmount();
    
    // Fee handling
    void testValidatorFeeIncluded();
    void testNetworkFeeIncluded();
    void testFeeUsesNativeTicker();
    void testZeroNetworkFeeNotShown();
    void testMissingFeeNotShown();
    
    // Fallback handling
    void testFallbackToAddrFromAddrTo();
    void testFallbackToAddressesArray();
    void testFallbackToAmountList();
    
    // Edge cases
    void testEmptyParams();
    void testPartialParams();
    void testMissingWalletName();
    void testMissingDestination();
    void testMissingAmount();
    void testSpecialCharactersInAddress();
    void testLargeAmount();
    void testSmallAmount();
    
private:
    DapTxCreateFormatter* m_formatter;
    
    OperationContext createTransferContext();
    OperationContext createBurnContext();
    OperationContext createBridgeContext();
    OperationContext createContextWithArrays();
    OperationContext createMinimalContext();
    
    bool bodyContainsLabel(const QVariantList& body, const QString& label);
    QString getBodyItemValue(const QVariantList& body, const QString& label);
    QString getBodyItemAdditional(const QVariantList& body, const QString& label);
};

