/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include "UIFormatters/DapDefaultUIFormatter.h"
#include "Helpers/OperationContext.h"

/**
 * @brief Tests for DapDefaultUIFormatter
 * 
 * Tests edge cases and formatting logic:
 * - Empty/minimal contexts
 * - Title formatting from command names
 * - Field visibility rules
 * - Fee handling with zero values
 * - Key label formatting
 */
class TestDapDefaultUIFormatter : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // Title formatting tests
    void testFormatTitleRemovesDapPrefix();
    void testFormatTitleRemovesTxPrefix();
    void testFormatTitleSplitsCamelCase();
    void testFormatTitleCapitalizesFirst();
    void testFormatTitleComplexName();
    void testFormatTitleEmptyString();
    
    // Body generation tests
    void testFormatIncludesWalletName();
    void testFormatIncludesWalletAddress();
    void testFormatIncludesNetwork();
    void testFormatIncludesDestinationAddress();
    void testFormatIncludesAmount();
    void testFormatIncludesFeeValidator();
    void testFormatIncludesFeeNet();
    
    // Empty/edge cases
    void testFormatWithEmptyParams();
    void testFormatWithNullTicker();
    void testFormatWithZeroFee();
    void testFormatWithZeroFeeNet();
    void testFormatSkipsInternalKeys();
    void testFormatSkipsKeysStartingWithUnderscore();
    
    // Field visibility
    void testShouldDisplayKeyHideNodeUrl();
    void testShouldDisplayKeyHideWalletPath();
    void testShouldDisplayKeyHideInternalKeys();
    void testShouldDisplayKeyAllowNormalKeys();
    
    // Key label formatting
    void testFormatKeyLabelSplitsCamelCase();
    void testFormatKeyLabelAddsColon();
    void testFormatKeyLabelCapitalizes();
    
    // Structure validation
    void testResultHasHeadKey();
    void testResultHasBodyKey();
    void testBodyIsArray();
    void testBodyItemsHaveRequiredKeys();
    
private:
    DapDefaultUIFormatter* m_formatter;
    
    OperationContext createFullContext();
    OperationContext createMinimalContext();
    OperationContext createContextWithInternalKeys();
    
    bool bodyContainsLabel(const QVariantList& body, const QString& label);
    QVariantMap findBodyItemByLabel(const QVariantList& body, const QString& label);
};

