/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QObject>
#include <QTest>
#include "UIFormatters/DapUIFormatterFactory.h"
#include "UIFormatters/IUIFormatter.h"
#include "Helpers/OperationContext.h"

/**
 * @brief Tests for DapUIFormatterFactory
 * 
 * Tests:
 * - Singleton pattern
 * - Formatter registration and retrieval
 * - Fallback to default formatter
 * - Format method delegation
 */
class TestDapUIFormatterFactory : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // Singleton tests
    void testSingletonInstance();
    void testSingletonReturnsSameInstance();
    
    // Registration tests
    void testHasFormatterReturnsTrue();
    void testHasFormatterReturnsFalse();
    void testRegisteredCommandsList();
    void testDuplicateRegistrationIgnored();
    
    // Formatter retrieval tests
    void testGetFormatterReturnsSpecific();
    void testGetFormatterReturnsCached();
    void testGetFormatterFallsBackToDefault();
    void testGetFormatterNeverReturnsNull();
    
    // Format delegation tests
    void testFormatUsesSpecificFormatter();
    void testFormatUsesDefaultForUnknown();
    void testFormatWithEmptyContext();
    void testFormatWithMinimalContext();
    
private:
    OperationContext createTestContext();
    OperationContext createMinimalContext();
    OperationContext createEmptyContext();
};

