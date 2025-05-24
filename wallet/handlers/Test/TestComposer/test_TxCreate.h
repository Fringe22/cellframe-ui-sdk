#pragma once

#include <QTest>
#include <QSignalSpy>
#include "Test/DapBaseTestClass.h"
#include "cellframe-ui-sdk/wallet/Test/DapBaseTestClass.h"

class TestTxCreate : public DapBaseTestClass
{
    Q_OBJECT

private slots:
    void initTestCase();
    void simpleTest();
    void testTxCreateCompose();
};
